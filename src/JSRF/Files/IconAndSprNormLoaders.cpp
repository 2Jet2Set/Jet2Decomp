/* JSRF Decompilation: JSRF/Files/IconAndSprNormLoaders.cpp
The character icons of FileManager (D:\Media\Disp\charicon\charNN.dat; eFILETYPE 13 is the icon of one
character, 16 those of the current players) and the SprNorm sprite files (eFILETYPE 10).
*/

#include <string.h>
#include "IconAndSprNormLoaders.hpp"
#include "../Core/CTextureSlots.hpp"
#include "Language.hpp"
#include "../SharedTables.hpp"


// The steps of readCharIcon, in iconReadState; it starts with READ. A section of the file takes three:
// START goes on to OPEN, which makes the table that FILL fills.
enum eREADCHARICONPROGRESS {
	eREADCHARICONPROGRESS_STARTTEXTURES,
	eREADCHARICONPROGRESS_OPENTEXTURES,
	eREADCHARICONPROGRESS_FILLTEXTURES,
	eREADCHARICONPROGRESS_STARTPARTTEXTURES,
	eREADCHARICONPROGRESS_OPENPARTTEXTURES,
	eREADCHARICONPROGRESS_FILLPARTTEXTURES,
	eREADCHARICONPROGRESS_STARTMODELS,
	eREADCHARICONPROGRESS_OPENMODELS,
	eREADCHARICONPROGRESS_FILLMODELS,
	eREADCHARICONPROGRESS_ADDTOLINKEDLIST,
	eREADCHARICONPROGRESS_READ,
	eREADCHARICONPROGRESS_WAIT,
	eREADCHARICONPROGRESS_DONE
};

// Address: 0x00033B40
// Status: matching
// Init of the character icon of one character: queues the read of the icon with this id.
BOOL FileManager::initCharIcon(UINT id) {
	this->iconReadState = eREADCHARICONPROGRESS_READ;
	this->iconReadPending = TRUE;
	this->iconId = id;
	return TRUE;
}

// Address: 0x00033B70
// Status: matching
// Check of the character icon files: whether the icon with this id is loaded.
BOOL FileManager::checkCharIcon(UINT id) {
	CharIconRecord * icon = this->icons;
	while (icon != NULL) {
		if (icon->id == id) {
			return TRUE;
		}
		icon = icon->next;
	}
	return FALSE;
}

// Address: 0x00033BA0
// Status: matching
// Getter of the character icon of one character: the model z (0 to 2) of the icon.
void * FileManager::getCharIcon(UINT id, UINT y, UINT z) {
	CharIconRecord * icon = this->icons;
	while (icon != NULL) {
		if (icon->id == id && z < 3) {
			return icon->models[z];
		}
		icon = icon->next;
	}
	return NULL;
}

// The steps of readCurrentCharIcon, in iconReadState
enum eREADCURRENTCHARICONPROGRESS {
	eREADCURRENTCHARICONPROGRESS_STARTTEXTURES,
	eREADCURRENTCHARICONPROGRESS_OPENTEXTURES,
	eREADCURRENTCHARICONPROGRESS_FILLTEXTURES,
	eREADCURRENTCHARICONPROGRESS_STARTPARTTEXTURES,
	eREADCURRENTCHARICONPROGRESS_OPENPARTTEXTURES,
	eREADCURRENTCHARICONPROGRESS_FILLPARTTEXTURES,
	eREADCURRENTCHARICONPROGRESS_STARTMODELS,
	eREADCURRENTCHARICONPROGRESS_OPENMODELS,
	eREADCURRENTCHARICONPROGRESS_FILLMODELS,
	eREADCURRENTCHARICONPROGRESS_ADDTOLINKEDLIST,
	eREADCURRENTCHARICONPROGRESS_READNEXT,                // the next icon that is not loaded
	eREADCURRENTCHARICONPROGRESS_WAIT              = 0xC,
	eREADCURRENTCHARICONPROGRESS_DONE
};

// Address: 0x00033BD0
// Status: matching
// Init of the character icons of the current players: starts with the first player.
BOOL FileManager::initCurrentCharIcon(UINT id) {
	this->iconReadState = eREADCURRENTCHARICONPROGRESS_READNEXT;
	this->iconReadPending = TRUE;
	this->iconId = 0;
	return TRUE;
}

// Address: 0x00033C00
// Status: matching
// Check of the character icons of the current players: whether the read is over.
BOOL FileManager::checkCurrentCharIcon(UINT id) {
	return this->iconReadPending == 0;
}

// Address: 0x00033C10
// Status: matching
// Getter of the character icons of the current players: the model z (0 to 2) of the icon
// of the portrait with this id.
CModel * FileManager::getCurrentCharIcon(UINT id, UINT y, UINT z) {
	UINT icon_id = g_charIconIds[id];
	CharIconRecord * icon = this->icons;
	while (icon != NULL) {
		if (icon->id == icon_id && z < 3) {
			return icon->models[z];
		}
		icon = icon->next;
	}
	return NULL;
}

// Address: 0x00033C50
// Status: matching
// Reads the icon of a character (D:\Media\Disp\charicon\charNN.dat), one step a call: two textures, the part
// textures of three models, then the models. A step that opens a section falls through to the one that reads
// it.
BOOL FileManager::readCharIcon() {
	char path[256];
	FileSection * section;
	FileSectionEntry * entry;
	switch (this->iconReadState) {
	case eREADCHARICONPROGRESS_STARTTEXTURES:
		this->iconReadState = eREADCHARICONPROGRESS_OPENTEXTURES;
	case eREADCHARICONPROGRESS_OPENTEXTURES:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCHARICONPROGRESS_FILLTEXTURES;
	case eREADCHARICONPROGRESS_FILLTEXTURES:
		for (UINT j = 0; j < 2; j++) {
			if (entry->size != 0) {
				this->pendingIcon->textureKeys[j] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				this->pendingIcon->textureKeys[j] = 0;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCHARICONPROGRESS_STARTPARTTEXTURES;
		break;
	case eREADCHARICONPROGRESS_STARTPARTTEXTURES:
		this->iconReadState = eREADCHARICONPROGRESS_OPENPARTTEXTURES;
	case eREADCHARICONPROGRESS_OPENPARTTEXTURES:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCHARICONPROGRESS_FILLPARTTEXTURES;
	case eREADCHARICONPROGRESS_FILLPARTTEXTURES:
		for (UINT j = 0; j < 3; j++) {
			// a defect: four times the size that is copied
			if (entry->size != 0) {
				this->pendingIcon->partTextures[j] = new UINT[entry->size];
				memcpy(this->pendingIcon->partTextures[j], (void *)entry->offset, entry->size);
			} else {
				this->pendingIcon->partTextures[j] = NULL;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCHARICONPROGRESS_STARTMODELS;
		break;
	case eREADCHARICONPROGRESS_STARTMODELS:
		this->iconReadState = eREADCHARICONPROGRESS_OPENMODELS;
	case eREADCHARICONPROGRESS_OPENMODELS:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCHARICONPROGRESS_FILLMODELS;
	case eREADCHARICONPROGRESS_FILLMODELS:
		for (UINT j = 0; j < 3; j++) {
			if (entry->size != 0) {
				ModelNode * node = (ModelNode *)(entry->offset + 16);
				RelocateModel((FileSection *)entry->offset, node);
				this->pendingIcon->models[j] = new CModel;
				this->pendingIcon->models[j]->Create(g_pMGameGLInterface, g_drawFactory, node);
				this->pendingIcon->models[j]->partTextures = this->pendingIcon->partTextures[j];
				SET_MODEL_FLAG(this->pendingIcon->models[j], eMODELFLAG_LIT, FALSE);
			} else {
				this->pendingIcon->models[j] = NULL;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCHARICONPROGRESS_ADDTOLINKEDLIST;
		break;
	case eREADCHARICONPROGRESS_ADDTOLINKEDLIST:
		this->pendingIcon->ptrToNextOfPrev = this->ptrToNextOfLastIcon;
		*this->ptrToNextOfLastIcon = this->pendingIcon;
		this->ptrToNextOfLastIcon = &this->pendingIcon->next;
		this->pendingIcon = NULL;
		VirtualFree(this->iconFileBuf, 0, MEM_RELEASE);
		this->iconFileBuf = NULL;
		this->iconReadState = eREADCHARICONPROGRESS_DONE;
		break;
	case eREADCHARICONPROGRESS_READ: {
		CharIconRecord * icon = this->icons;
		while (icon != NULL) {
			if (icon->id == this->iconId) {
				this->iconReadState = eREADCHARICONPROGRESS_DONE;
				return FALSE;
			}
			icon = icon->next;
		}
		this->pendingIcon = new CharIconRecord;
		memset(this->pendingIcon, 0, sizeof(CharIconRecord));
		this->pendingIcon->id = this->iconId;
		this->pendingIcon->current = FALSE;
		wsprintf(path, "D:\\Media\\Disp\\charicon\\char%02d.dat", this->pendingIcon->id);
		if (this->BeginReadFromPath(path, (void **)&this->iconFileBuf)) {
			this->iconReadState = eREADCHARICONPROGRESS_WAIT;
		}
		break;
	}
	case eREADCHARICONPROGRESS_WAIT:
		if (this->FinishRead()) {
			RelocateSection(this->iconFileBuf);
			this->iconNextSection = &(this->iconFileBuf)->first;
			this->iconReadState = eREADCHARICONPROGRESS_STARTTEXTURES;
		}
		break;
	case eREADCHARICONPROGRESS_DONE:
		this->iconReadPending = FALSE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00034070
// Status: matching
// Frees the icon being read and then the icon with this id, unless it is held for the current players.
void FileManager::freeCharIcon(UINT id) {
	ReleaseSpeakerWindow(id);
	if (this->pendingIcon != NULL) {
		for (UINT j = 0; j < 3; j++) {
			if (this->pendingIcon->models[j] != NULL) {
				delete this->pendingIcon->models[j];
			}
		}
		for (UINT j = 0; j < 3; j++) {
			if (this->pendingIcon->partTextures[j] != NULL) {
				delete[] this->pendingIcon->partTextures[j];
			}
		}
		for (UINT j = 0; j < 2; j++) {
			g_textureSlots.ReleaseTexture(this->pendingIcon->textureKeys[j]);
		}
		delete this->pendingIcon;
		this->pendingIcon = NULL;
		SAFE_FREE(this->iconFileBuf);
	}
	CharIconRecord * icon;
	for (icon = this->icons; icon != NULL; icon = icon->next) {
		if (icon->id == id) break;
	}
	if (icon != NULL) {
		if (icon->current == 0) {
			for (UINT j = 0; j < 3; j++) {
				if (icon->models[j] != NULL) {
					delete icon->models[j];
				}
			}
			for (UINT j = 0; j < 3; j++) {
				if (icon->partTextures[j] != NULL) {
					delete[] icon->partTextures[j];
				}
			}
			for (UINT j = 0; j < 2; j++) {
				g_textureSlots.ReleaseTexture(icon->textureKeys[j]);
			}
			*icon->ptrToNextOfPrev = icon->next;
			if (icon->next != NULL) {
				icon->next->ptrToNextOfPrev = icon->ptrToNextOfPrev;
			} else {
				this->ptrToNextOfLastIcon = icon->ptrToNextOfPrev;
			}
			delete icon;
		}
	}
}

// Address: 0x00034200
// Status: matching
// Reads the icons of the current players, each in the steps of readCharIcon.
BOOL FileManager::readCurrentCharIcon() {
	char path[256];
	FileSection * section;
	FileSectionEntry * entry;
	switch (this->iconReadState) {
	case eREADCURRENTCHARICONPROGRESS_STARTTEXTURES:
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_OPENTEXTURES;
	case eREADCURRENTCHARICONPROGRESS_OPENTEXTURES:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_FILLTEXTURES;
	case eREADCURRENTCHARICONPROGRESS_FILLTEXTURES:
		for (UINT j = 0; j < 2; j++) {
			if (entry->size != 0) {
				this->pendingIcon->textureKeys[j] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				this->pendingIcon->textureKeys[j] = 0;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_STARTPARTTEXTURES;
		break;
	case eREADCURRENTCHARICONPROGRESS_STARTPARTTEXTURES:
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_OPENPARTTEXTURES;
	case eREADCURRENTCHARICONPROGRESS_OPENPARTTEXTURES:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_FILLPARTTEXTURES;
	case eREADCURRENTCHARICONPROGRESS_FILLPARTTEXTURES:
		for (UINT j = 0; j < 3; j++) {
			if (entry->size != 0) {
				this->pendingIcon->partTextures[j] = new UINT[entry->size];
				memcpy(this->pendingIcon->partTextures[j], (void *)entry->offset, entry->size);
			} else {
				this->pendingIcon->partTextures[j] = NULL;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_STARTMODELS;
		break;
	case eREADCURRENTCHARICONPROGRESS_STARTMODELS:
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_OPENMODELS;
	case eREADCURRENTCHARICONPROGRESS_OPENMODELS:
		entry = this->iconNextSection;
		this->iconSection = (FileSection *)entry->offset;
		this->iconNextSection = (FileSectionEntry *)entry->next;
		RelocateSection(this->iconSection);
		section = this->iconSection;
		entry = &section->first;
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_FILLMODELS;
	case eREADCURRENTCHARICONPROGRESS_FILLMODELS:
		for (UINT j = 0; j < 3; j++) {
			if (entry->size != 0) {
				ModelNode * node = (ModelNode *)(entry->offset + 16);
				RelocateModel((FileSection *)entry->offset, node);
				this->pendingIcon->models[j] = new CModel;
				this->pendingIcon->models[j]->Create(g_pMGameGLInterface, g_drawFactory, node);
				this->pendingIcon->models[j]->partTextures = this->pendingIcon->partTextures[j];
				SET_MODEL_FLAG(this->pendingIcon->models[j], eMODELFLAG_LIT, FALSE);
			} else {
				this->pendingIcon->models[j] = NULL;
			}
			entry = (FileSectionEntry *)entry->next;
		}
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_ADDTOLINKEDLIST;
		break;
	case eREADCURRENTCHARICONPROGRESS_ADDTOLINKEDLIST:
		this->pendingIcon->ptrToNextOfPrev = this->ptrToNextOfLastIcon;
		*this->ptrToNextOfLastIcon = this->pendingIcon;
		this->ptrToNextOfLastIcon = &this->pendingIcon->next;
		this->pendingIcon = NULL;
		VirtualFree(this->iconFileBuf, 0, MEM_RELEASE);
		this->iconFileBuf = NULL;
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_READNEXT;
		break;
	case eREADCURRENTCHARICONPROGRESS_WAIT:
		if (this->FinishRead()) {
			RelocateSection(this->iconFileBuf);
			this->iconNextSection = &(this->iconFileBuf)->first;
			this->iconReadState = eREADCURRENTCHARICONPROGRESS_STARTTEXTURES;
		}
		break;
	case eREADCURRENTCHARICONPROGRESS_READNEXT:
		while (this->iconId < 0x20) {
			UINT charId = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + this->iconId));
			if (charId != 0xFFFFFFFF) {
				UINT icon = g_charIconIds[g_charPortraitIds[charId]];
				if (!this->checkCharIcon(icon)) {
					this->pendingIcon = new CharIconRecord;
					memset(this->pendingIcon, 0, sizeof(CharIconRecord));
					this->pendingIcon->id = icon;
					this->pendingIcon->current = TRUE;
					wsprintf(path, "D:\\Media\\Disp\\charicon\\char%02d.dat", this->pendingIcon->id);
					if (this->BeginReadFromPath(path, (void **)&this->iconFileBuf)) {
						this->iconReadState = eREADCURRENTCHARICONPROGRESS_WAIT;
					}
					break;
				}
			}
			this->iconId++;
		}
		if (this->iconId < 0x20) {
			// a defect: also after a refused read, which leaves no buffer to relocate
			this->iconReadState = eREADCURRENTCHARICONPROGRESS_WAIT;
			break;
		}
		this->iconReadState = eREADCURRENTCHARICONPROGRESS_DONE;
	case eREADCURRENTCHARICONPROGRESS_DONE:
		this->iconReadPending = FALSE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00034680
// Status: matching
// Frees the icon being read, then every icon held for the current players.
void FileManager::freeCurrentCharIcon(UINT id) {
	ReleaseSpeakerWindow(g_charIconIds[id]);
	if (this->pendingIcon != NULL) {
		for (UINT j = 0; j < 3; j++) {
			if (this->pendingIcon->models[j] != NULL) {
				delete this->pendingIcon->models[j];
			}
		}
		for (UINT j = 0; j < 3; j++) {
			if (this->pendingIcon->partTextures[j] != NULL) {
				delete[] this->pendingIcon->partTextures[j];
			}
		}
		for (UINT j = 0; j < 2; j++) {
			g_textureSlots.ReleaseTexture(this->pendingIcon->textureKeys[j]);
		}
		delete this->pendingIcon;
		this->pendingIcon = NULL;
		SAFE_FREE(this->iconFileBuf);
	}
	CharIconRecord * icon = this->icons;
	while (icon != NULL) {
		CharIconRecord * next = icon->next;
		if (icon->current) {
			for (UINT j = 0; j < 3; j++) {
				if (icon->models[j] != NULL) {
					delete icon->models[j];
				}
			}
			for (UINT j = 0; j < 3; j++) {
				if (icon->partTextures[j] != NULL) {
					delete[] icon->partTextures[j];
				}
			}
			for (UINT j = 0; j < 2; j++) {
				g_textureSlots.ReleaseTexture(icon->textureKeys[j]);
			}
			*icon->ptrToNextOfPrev = icon->next;
			if (icon->next != NULL) {
				icon->next->ptrToNextOfPrev = icon->ptrToNextOfPrev;
			} else {
				this->ptrToNextOfLastIcon = icon->ptrToNextOfPrev;
			}
			delete icon;
		}
		icon = next;
	}
}

// Address: 0x00034810
// Status: matching
// Init of the SprNorm files: starts the read.
BOOL FileManager::initSprNorm(UINT id) {
	this->sprNormReadState = 0;
	this->sprNormReadPending = TRUE;
	return TRUE;
}

// Address: 0x00034830
// Status: matching
// Whether the SprNorm files are loaded.
BOOL FileManager::checkSprNorm(UINT id) {
	if (this->sprNormLoaded != NULL) {
		if (id == 0) {   // a test without effect, as in checkFont
			return TRUE;
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00034850
// Status: matching
// Getter of the SprNorm files: y selects the table, z the entry: the texture handles
// (0), the models (1) or the motions (2).
void * FileManager::getSprNorm(UINT id, UINT y, UINT z) {
	SprNormFiles * files = this->sprNormLoaded;
	if (files != NULL) {
		switch (y) {
		case eSPRNORMDATA_TEXTURE:
			return (void *)files->textures[z];
		case eSPRNORMDATA_MODEL:
			return files->models[z];
		case eSPRNORMDATA_MOTION:
			return files->motions[z];
		}
	}
	return NULL;
}

// Address: 0x000348A0
// Status: matching
// Quality: stand-in (a dead test of the state with a goto into its block)
// The original sets the zero that state 20 stores in that state; without the dead test it is set at the head of the
// switch, for all states.
// Reads the SprNorm files, those of the language or the plain ones, in steps like the character icons. The .bin has the
// part textures, one entry per sprite, and the motions; the .dat the textures and the models. The models of the .dat's
// second section take their part textures from the .bin, and flags, a texture and the draw mode by their index, which is
// the game's sprite number. States 5, 8 and 14 set the entry ahead of the section, which the original's registers show.
BOOL FileManager::readSprNorm() {
	char binPath[256];
	char datPath[256];
	FileSection * section;
	FileSectionEntry * entry;
	switch (this->sprNormReadState) {
	case 0:
		if (this->sprNormLoaded != NULL) {
			this->sprNormReadState = 20;
		} else {
			this->sprNormPending = (SprNormFiles *)operator new(sizeof(SprNormFiles));
			memset(this->sprNormPending, 0, sizeof(SprNormFiles));
			this->sprNormReadState = 1;
		}
		break;
	case 1:
		switch (g_Language.Get()) {
		case eLANGUAGE_EN:
			strcpy(binPath, "D:\\Media\\Disp\\SprNorm1.bin");
			break;
		case eLANGUAGE_FR:
			strcpy(binPath, "D:\\Media\\Disp\\SprNorm2.bin");
			break;
		case eLANGUAGE_DE:
			strcpy(binPath, "D:\\Media\\Disp\\SprNorm3.bin");
			break;
		case eLANGUAGE_ES:
			strcpy(binPath, "D:\\Media\\Disp\\SprNorm4.bin");
			break;
		default:
			strcpy(binPath, "D:\\Media\\Disp\\SprNorm.bin");
		}
		if (this->BeginReadFromPath(binPath, (void **)&this->sprNormFileBuf)) {
			this->sprNormReadState = 2;
		}
		break;
	case 2:
		if (this->FinishRead()) {
			RelocateSection(this->sprNormFileBuf);
			this->sprNormNextSection = &(this->sprNormFileBuf)->first;
			this->sprNormReadState = 4;
		}
		break;
	case 4:
		this->sprNormReadState = 5;
	case 5:
		this->sprNormSection = (FileSection *)this->sprNormNextSection->offset;
		this->sprNormNextSection = (FileSectionEntry *)this->sprNormNextSection->next;
		RelocateSection(this->sprNormSection);
		entry = &this->sprNormSection->first;
		section = this->sprNormSection;
		this->sprNormPending->partTextures = (UINT **)operator new(section->count << 2);
		this->sprNormReadState = 6;
	case 6:
		for (UINT j = 0; j < section->count; j++) {
			if (entry->size != 0) {
				this->sprNormPending->partTextures[j] = (UINT *)entry->offset;
			} else {
				this->sprNormPending->partTextures[j] = NULL;
			}
			this->sprNormPending->partTexturesCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->sprNormReadState = 7;
		break;
	case 7:
		this->sprNormReadState = 8;
	case 8:
		this->sprNormSection = (FileSection *)this->sprNormNextSection->offset;
		this->sprNormNextSection = (FileSectionEntry *)this->sprNormNextSection->next;
		RelocateSection(this->sprNormSection);
		entry = &this->sprNormSection->first;
		section = this->sprNormSection;
		this->sprNormPending->motions = (Motion **)operator new(section->count << 2);
		this->sprNormReadState = 9;
	case 9:
		for (UINT j = 0; j < section->count; j++) {
			if (entry->size != 0) {
				this->sprNormPending->motions[j] = (Motion *)entry->offset;
				RelocateMotion(this->sprNormPending->motions[j]);
			} else {
				this->sprNormPending->motions[j] = NULL;
			}
			this->sprNormPending->motionCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->sprNormReadState = 3;
		break;
	case 3:
		this->sprNormPending->file = this->sprNormFileBuf;
		this->sprNormFileBuf = NULL;
		this->sprNormReadState = 10;
	case 10:
		switch (g_Language.Get()) {
		case eLANGUAGE_EN:
			strcpy(datPath, "D:\\Media\\Disp\\SprNorm1.dat");
			break;
		case eLANGUAGE_FR:
			strcpy(datPath, "D:\\Media\\Disp\\SprNorm2.dat");
			break;
		case eLANGUAGE_DE:
			strcpy(datPath, "D:\\Media\\Disp\\SprNorm3.dat");
			break;
		case eLANGUAGE_ES:
			strcpy(datPath, "D:\\Media\\Disp\\SprNorm4.dat");
			break;
		default:
			strcpy(datPath, "D:\\Media\\Disp\\SprNorm.dat");
		}
		if (this->BeginReadFromPath(datPath, (void **)&this->sprNormFileBuf)) {
			this->sprNormReadState = 11;
		}
		break;
	case 0xB:
		if (this->FinishRead()) {
			RelocateSection(this->sprNormFileBuf);
			this->sprNormNextSection = &(this->sprNormFileBuf)->first;
			this->sprNormReadState = 13;
		}
		break;
	case 0xD:
		this->sprNormReadState = 14;
	case 0xE:
		this->sprNormSection = (FileSection *)this->sprNormNextSection->offset;
		this->sprNormNextSection = (FileSectionEntry *)this->sprNormNextSection->next;
		RelocateSection(this->sprNormSection);
		entry = &this->sprNormSection->first;
		section = this->sprNormSection;
		this->sprNormPending->textures = (DWORD *)operator new(section->count << 2);
		this->sprNormReadState = 15;
	case 0xF:
		for (UINT j = 0; j < section->count; j++) {
			if (entry->size != 0) {
				this->sprNormPending->textures[j] = g_textureSlots.ParseTexture((void *)entry->offset);
			}
			this->sprNormPending->textureCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->sprNormReadState = 16;
		break;
	case 0x10:
		this->sprNormReadState = 17;
	case 0x11:
		this->sprNormSection = (FileSection *)this->sprNormNextSection->offset;
		this->sprNormNextSection = (FileSectionEntry *)this->sprNormNextSection->next;
		RelocateSection(this->sprNormSection);
		section = this->sprNormSection;
		entry = &section->first;
		this->sprNormPending->models = (CModel **)operator new(section->count << 2);
		this->sprNormReadState = 18;
	case 0x12: {
		UINT total = 0;
		FileSectionEntry * sized = entry;
		for (UINT n = section->count; n > 0; n--) {
			if (sized->size != 0) {
				FileSection * model = (FileSection *)sized->offset;
				total += model->count;
			}
			sized = (FileSectionEntry *)sized->next;
		}
		g_drawFactory->CreateEntryList(total, 0, (CBufferEntryList **)&this->sprNormPending->entryList);
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				ModelNode * nodes = (ModelNode *)(entry->offset + 16);
				RelocateModel((FileSection *)entry->offset, nodes);
				this->sprNormPending->models[i] = new CModel;
				switch (i) {
				case 5: case 6: case 7: case 8: case 9: case 11:
				case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35:
				case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43:
				case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51:
				case 52: case 53: case 54: case 55: case 56:
				case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65:
				case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73:
				case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82:
				case 83: case 84: case 85: case 86: case 87: case 88: case 89: case 90:
				case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98:
				case 99: case 100: case 101: case 102: case 103: case 104:
				case 108: case 109: case 110: case 111: case 112: case 113: case 114: case 115:
				case 116: case 117: case 118: case 119: case 120: case 121: case 122:
				case 124: case 125: case 126: case 127: case 128:
				case 148: case 149: case 151: case 152: case 153: case 154: case 155:
				case 158:
				case 161: case 162: case 163: case 164: case 165: case 166:
				case 244: case 245: case 246: case 247: case 248: case 249:
				case 251: case 252: case 253: case 259:
					SET_MODEL_FLAG(this->sprNormPending->models[i], eMODELFLAG_PLAINSHADERS, TRUE);
				}
				switch (i) {
				case 58: case 144: case 150: case 251: case 252: case 253: case 259:
					SET_MODEL_FLAG(this->sprNormPending->models[i], eMODELFLAG_SKINNED, TRUE);
					this->sprNormPending->models[i]->shaderIndex = 3;
				}
				this->sprNormPending->models[i]->CreateShared(g_pMGameGLInterface, (CBufferEntryList *)this->sprNormPending->entryList, nodes);
				this->sprNormPending->models[i]->partTextures = this->sprNormPending->partTextures[i];
				switch (i) {
				case 0: case 2: case 3: case 4: case 238: case 240:
					this->sprNormPending->models[i]->stage1Key = this->sprNormPending->textures[1];
					this->sprNormPending->models[i]->drawMode = eMODELDRAW_BYMATERIAL;
					break;
				case 58: case 251: case 252: case 253: case 259:
					this->sprNormPending->models[i]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
				}
				SET_MODEL_FLAG(this->sprNormPending->models[i], eMODELFLAG_CULLED, FALSE);
				SET_MODEL_FLAG(this->sprNormPending->models[i], eMODELFLAG_LIT, FALSE);
			} else {
				this->sprNormPending->models[i] = NULL;
			}
			this->sprNormPending->modelCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->sprNormReadState = 19;
		break;
	}
	case 19:
		this->sprNormLoaded = this->sprNormPending;
		this->sprNormPending = NULL;
		this->sprNormReadState = 20;
		virtualFree(this->sprNormFileBuf);
		this->sprNormFileBuf = NULL;
		goto done;
	case 20:
		if ((WORD)this->sprNormReadState != 0) {
			this->sprNormReadPending = FALSE;
			return TRUE;
		}
	done:
		this->sprNormReadPending = FALSE;
		return TRUE;
	}
	return FALSE;
}

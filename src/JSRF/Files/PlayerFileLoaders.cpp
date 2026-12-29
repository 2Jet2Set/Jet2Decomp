/* JSRF Decompilation: JSRF/Files/PlayerFileLoaders.cpp
Object 0x00031450-0x0003317F: the loaders for the player files of
FileManager: the current players (eFILETYPE_CURRENT_PLAYER: the players of the
four slots, one after another) and one player (eFILETYPE_PLAYER). A player is
loaded from its .bin and .dat (D:\Media\Player\<name>) and shares the
animations of its size class (D:\Media\Player\<size>.bin) with the other players
of that class; it counts the users of the common sounds and of its own.
*/

#include <string.h>
#include "PlayerFileLoaders.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern UINT g_PlayerSharedAnimsMap[24];             // SharedAnimsId of each player
extern char * animationsNames[6];          // file names of the shared animations
extern char * g_pczPlayerFileNameMap[24];
extern UINT g_PlayerSoundFileMap[24];  // the sound effect file of each player

// Address: 0x00031450
// Status: matching
// Initializer of the current players: starts with the first slot.
BOOL FileManager::initCurrentPlayer(UINT id) {
	this->currentPlayerIndex = 0;
	this->currentPlayersReading = 1;
	this->pendingSharedAnims = NULL;
	this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_NEXTSLOT;
	return TRUE;
}

// Address: 0x00031480
// Status: matching
BOOL FileManager::checkCurrentPlayer(UINT id) {
	return this->currentPlayersReading == 0;
}

// Address: 0x00031490
// Status: matching
// Initializer of a player: when the player is loaded already, marks it as in use
// (returns FALSE: nothing to read); else starts the read of a new one.
BOOL FileManager::initPlayer(UINT id) {
	LoadedCharacter * node = this->characters;
	while (node != NULL) {
		if (node->charId == id) {
			node->requested = 1;
			return FALSE;
		}
		node = node->next;
	}
	this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_CHECKSHAREDANIMS;
	this->characterId = id;
	LoadedCharacter * ch = (LoadedCharacter *)operator new(sizeof(LoadedCharacter));
	this->pendingCharacter = ch;
	memset(ch, 0, sizeof(LoadedCharacter));
	this->pendingCharacter->requested = 1;
	return TRUE;
}

// Address: 0x00031500
// Status: matching
BOOL FileManager::checkPlayer(UINT id) {
	LoadedCharacter * node = this->characters;
	while (node != NULL) {
		if (node->charId == id) {
			return TRUE;
		}
		node = node->next;
	}
	return FALSE;
}

// Address: 0x00031530
// Status: matching
LoadedSharedAnims * FileManager::GetLoadedSharedAnims(UINT id) {
	LoadedSharedAnims * node = this->sharedAnims;
	while (node != NULL) {
		if (node->id == id) {
			return node;
		}
		node = node->next;
	}
	return NULL;
}

// Address: 0x00031560
// Status: matching
// Relocates the animations file (D:\Media\Player\<size>.bin) of a size class: four
// sections, each a table of entries (the offsets in the entries become
// pointers): the first and the fourth hold one block (kept at 0x530 and 0x534
// of the record), the second the motions (relocated with RelocateMotion),
// the third the camera motions (relocated with RelocateCameraMotion).
// The two blocks are stored in the record and read back into their locals: with `stats` and `tables` set first and
// then stored, VC7 swaps the file and the section index between eax and ecx.
void FileManager::ParseSharedAnims(void * buf, LoadedSharedAnims * anims) {
	FileSection * file = (FileSection *)buf;
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		switch (i) {
		case 0:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				if (section->first.size != 0) {
					anims->stats = (PlayerStatsBlock *)((BYTE *)section + section->first.offset);
					PlayerStatsBlock * stats = anims->stats;
					if (stats->colliderParts != 0) {
						stats->colliderParts += (UINT)stats;
					}
				}
			}
			break;
		case 1:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (UINT j = 0; j < section->count; j++) {
					if (j >= 0x149) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset;
						RelocateMotion(data);
						anims->motions[j] = data;
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 2:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (UINT j = 0; j < section->count; j++) {
					if (j >= 4) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset + 8;
						RelocateCameraMotion(data);
						anims->cameraMotions[j] = data;
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 3:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				if (section->first.size != 0) {
					anims->tables = (PlayerTables *)((BYTE *)section + section->first.offset);
					PlayerTables * tables = anims->tables;
					if (tables->count != 0) {
						for (UINT k = 0; k < tables->count; k++) {
							if (tables->entries[k].offset != 0) {
								tables->entries[k].offset += (UINT)tables;
							}
						}
					}
				}
			}
		}
		entry = (FileSectionEntry *)((BYTE *)file + entry->next);
	}
}

// Address: 0x00031750
// Status: matching
// Relocates the .bin of a player (D:\Media\Player\<name>.bin): the same four
// sections as the animations file, kept at 0x640, 0x11C, 0x648 and 0x644 of the
// record; the first and the fourth sections are laid out as in the animations
// file. Written the way of ParseSharedAnims: the blocks are stored in the record and read back.
void FileManager::ParsePlayerBin(void * buf, LoadedCharacter * character) {
	FileSection * file = (FileSection *)buf;
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		switch (i) {
		case 0:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				if (section->first.size != 0) {
					character->binStats = (PlayerStatsBlock *)((BYTE *)section + section->first.offset);
					PlayerStatsBlock * stats = (PlayerStatsBlock *)character->binStats;
					if (stats->colliderParts != 0) {
						stats->colliderParts += (UINT)stats;
					}
				}
			}
			break;
		case 1:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (UINT j = 0; j < section->count; j++) {
					if (j >= 0x149) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset;
						RelocateMotion(data);
						character->binMotions[j] = data;
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 2:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				FileSectionEntry * e = &section->first;
				for (UINT j = 0; j < section->count; j++) {
					if (j >= 4) {
						break;
					}
					if (e->size != 0) {
						void * data = (BYTE *)section + e->offset + 8;
						RelocateCameraMotion(data);
						character->binCameraMotions[j] = data;
					}
					e = (FileSectionEntry *)((BYTE *)section + e->next);
				}
			}
			break;
		case 3:
			if (entry->size != 0) {
				FileSection * section = (FileSection *)((BYTE *)file + entry->offset);
				if (section->first.size != 0) {
					character->binTables = (PlayerTables *)((BYTE *)section + section->first.offset);
					PlayerTables * tables = (PlayerTables *)character->binTables;
					if (tables->count != 0) {
						for (UINT k = 0; k < tables->count; k++) {
							if (tables->entries[k].offset != 0) {
								tables->entries[k].offset += (UINT)tables;
							}
						}
					}
				}
			}
		}
		entry = (FileSectionEntry *)((BYTE *)file + entry->next);
	}
}

// Address: 0x00031950
// Status: matching
// Quality: stand-in (the model's flags read through a volatile cast, to keep the read ahead of the test of j; single members indexed as arrays; a copy of this)
// Builds the player from its .dat (D:\Media\Player\<name>.dat): ten sections.
// Even sections copy their entries (0: 13 blocks at 0x50, 2: 0xB8, 4: 0xC0,
// 6: ten at 0xC8) and the odd ones build a model from each entry over the copy
// of the section before it (1: 13 models, drawn with a second texture, 3: 0xBC,
// 5: 0xC4, a skinned model, 7: ten more models at 0xF0 over the copies at 0xC8);
// 8 and 9 register the textures (all of 8, the first of 9).
// One function-scope entry counter j for all cases gives the original's stack slots; the
// single-model sections (3, 5) are indexed like arrays, `(&character->gizaModel)[j]`, which
// gives the strength-reduced pointer (esi, with [esi - 4] for the copy).
// The texture keys of cases 8 and 9 take their argument in a local (data), which puts it
// in eax as in the original (the rule of 0x6A3C0); this also fixed the loop bottom.
// The model local of case 1 (taken after the ~8 clear) moves the ~8 store and the reload
// of the model ahead of the j != 0 branch, as in the original.
// Case 1 reads the flags of the model before the j != 0 test and clears bit 2 in a
// register (mov ecx, [eax + 0x24]; je; and ecx, ~4; mov [eax + 0x24], ecx). VC7 sinks
// every plain form of that read into the branch (a flags local, assigned once or twice,
// at function scope, a mask local, switch/goto/while forms of the test), so the read is
// volatile; it also gives the ~8 clear ecx.
// Case 7 reads the pending player through self, a copy of this: through this, VC7
// forms the copy address as (pending + iv) + offset instead of the original's
// (pending + offset) + iv.
void FileManager::ParsePlayerDat(void * charDatBuf, LoadedCharacter * character) {
	FileManager * self = this;
	FileSection * root = (FileSection *)charDatBuf;
	FileSectionEntry * entry = &root->first;
	UINT i = 0;
	UINT j;
	if (root->count > 0) {
		do {
			switch (i) {
			case 0:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					void ** out;
					if (section->count > 0) {
						out = character->partTextures;
						do {
							if (j >= 13) {
								break;
							}
							if (e->size != 0) {
								*out = operator new(e->size);
								memcpy(*out, (BYTE *)section + e->offset, e->size);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
							out++;
						} while (j < section->count);
					}
				}
				break;
			case 1:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					if (section->count > 0) {
						do {
							if (j >= 13) {
								break;
							}
							if (e->size != 0) {
								FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
								void * data = &sub->first;
								RelocateModel(sub, data);
								character->models[j] = new CLayeredModel;
								character->models[j]->flags &= ~2;
								character->models[j]->flags |= 2;
								character->models[j]->flags &= ~8;
								CModel * model = character->models[j];
								DWORD flags = *(volatile DWORD *)&model->flags;
								if (j != 0) {
									model->flags = flags & ~4;
									character->models[j]->flags |= 4;
								}
								character->models[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)data);
								character->models[j]->partTextures = (UINT *)character->partTextures[j];
								character->models[j]->stage1Key = TextureKeyForKind(0);
								character->models[j]->stage23Key = 0x102;
								character->models[j]->drawMode = 5;
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
						} while (j < section->count);
					}
				}
				break;
			case 2:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					void ** out;
					if (section->count > 0) {
						out = &character->gizaPartTextures;
						do {
							if (j >= 1) {
								break;
							}
							if (e->size != 0) {
								*out = operator new(e->size);
								memcpy(*out, (BYTE *)section + e->offset, e->size);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
							out++;
						} while (j < section->count);
					}
				}
				break;
			case 3:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					if (section->count > 0) {
						do {
							if (j >= 1) {
								break;
							}
							if (e->size != 0) {
								FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
								void * data = &sub->first;
								RelocateModel(sub, data);
								(&character->gizaModel)[j] = new CGizaModel;
								(&character->gizaModel)[j]->flags &= ~4;
								(&character->gizaModel)[j]->flags |= 4;
								(&character->gizaModel)[j]->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)data);
								(&character->gizaModel)[j]->partTextures = (UINT *)(&character->gizaPartTextures)[j];
								(&character->gizaModel)[j]->stage1Key = TextureKeyForKind(0);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
						} while (j < section->count);
					}
				}
				break;
			case 4:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					void ** out;
					if (section->count > 0) {
						out = &character->shadowPartTextures;
						do {
							if (j >= 1) {
								break;
							}
							if (e->size != 0) {
								*out = operator new(e->size);
								memcpy(*out, (BYTE *)section + e->offset, e->size);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
							out++;
						} while (j < section->count);
					}
				}
				break;
			case 5:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					if (section->count > 0) {
						do {
							if (j >= 1) {
								break;
							}
							if (e->size != 0) {
								FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
								void * data = &sub->first;
								RelocateModel(sub, data);
								(&character->shadowModel)[j] = new CShadowModel;
								(&character->shadowModel)[j]->flags &= ~2;
								(&character->shadowModel)[j]->flags |= 2;
								(&character->shadowModel)[j]->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)data);
								(&character->shadowModel)[j]->partTextures = (UINT *)(&character->shadowPartTextures)[j];
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
						} while (j < section->count);
					}
				}
				break;
			case 6:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					void ** out;
					if (section->count > 0) {
						out = character->clothPartTextures;
						do {
							if (j >= 10) {
								break;
							}
							if (e->size != 0) {
								*out = operator new(e->size);
								memcpy(*out, (BYTE *)section + e->offset, e->size);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
							out++;
						} while (j < section->count);
					}
				}
				break;
			case 7:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					if (section->count > 0) {
						do {
							if (j >= 10) {
								break;
							}
							if (e->size != 0) {
								FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
								void * data = &sub->first;
								RelocateModel(sub, data);
								character->clothModels[j] = new CLayeredModel;
								character->clothModels[j]->flags &= ~2;
								character->clothModels[j]->flags |= 2;
								character->clothModels[j]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)data);
								character->clothModels[j]->partTextures = (UINT *)self->pendingCharacter->clothPartTextures[j];
								character->clothModels[j]->stage1Key = TextureKeyForKind(0);
								character->clothModels[j]->stage23Key = 0x102;
								character->clothModels[j]->drawMode = 5;
								character->clothModels[j]->flags &= ~8;
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
						} while (j < section->count);
					}
				}
				break;
			case 8:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					if (section->count > 0) {
						do {
							if (e->size != 0) {
								void * data = (BYTE *)section + e->offset;
								character->textureKeys[character->textureCount++] = g_textureSlots.ParseTexture(data);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
						} while (j < section->count);
					}
				}
				break;
			case 9:
				if (entry->size != 0) {
					FileSection * section = (FileSection *)((BYTE *)root + entry->offset);
					FileSectionEntry * e = &section->first;
					j = 0;
					DWORD * out;
					if (section->count > 0) {
						out = &character->textureKey;
						do {
							if (j >= 1) {
								break;
							}
							if (e->size != 0) {
								void * data = (BYTE *)section + e->offset;
								*out = g_textureSlots.ParseTexture(data);
							}
							e = (FileSectionEntry *)((BYTE *)section + e->next);
							j++;
							out++;
						} while (j < section->count);
					}
				}
			}
			entry = (FileSectionEntry *)((BYTE *)root + entry->next);
			i++;
		} while (i < root->count);
	}
}

// Address: 0x000320A0
// Status: matching
// Reader of the current players: for each of the four slots (the characters in the
// globals eGLOBAL_CHARID_P1 on) that is not loaded yet, reads the animations of the
// size class unless another player holds them, the .bin and the .dat, and the sound
// effect files unless loaded, one step per call (the state is
// nextCurrentCharReadSwitch; eREADCURRENTPLAYERPROGRESS_NEXTSLOT picks the next slot).
BOOL FileManager::readCurrentPlayer() {
	char pathBuf[260];
	switch (this->nextCurrentCharReadSwitch) {
	case eREADCURRENTPLAYERPROGRESS_CHECKSHAREDANIMS: {
		LoadedSharedAnims * anims = this->GetLoadedSharedAnims(g_PlayerSharedAnimsMap[this->characterId]);
		if (anims != NULL) {
			anims->refCount++;
			this->pendingCharacter->hasAnims = 1;
			this->pendingCharacter->animsId = g_PlayerSharedAnimsMap[this->characterId];
			this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READBIN;
			return FALSE;
		}
		LoadedSharedAnims * fresh = (LoadedSharedAnims *)operator new(sizeof(LoadedSharedAnims));
		this->pendingSharedAnims = fresh;
		memset(fresh, 0, sizeof(LoadedSharedAnims));
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READSHAREDANIMS;
	}
	case eREADCURRENTPLAYERPROGRESS_READSHAREDANIMS:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.bin", animationsNames[g_PlayerSharedAnimsMap[this->characterId]]);
		if (!this->BeginReadFromPath(pathBuf, &this->pendingSharedAnims->buf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_PARSESHAREDANIMS;
	case eREADCURRENTPLAYERPROGRESS_PARSESHAREDANIMS:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParseSharedAnims(this->pendingSharedAnims->buf, this->pendingSharedAnims);
		this->pendingSharedAnims->refCount = 1;
		this->pendingCharacter->hasAnims = 1;
		this->pendingCharacter->animsId = g_PlayerSharedAnimsMap[this->characterId];
		this->pendingSharedAnims->ptrToNextOfPrev = this->ptrToNextOfLastSharedAnims;
		*this->ptrToNextOfLastSharedAnims = this->pendingSharedAnims;
		this->ptrToNextOfLastSharedAnims = &this->pendingSharedAnims->next;
		this->pendingSharedAnims->id = g_PlayerSharedAnimsMap[this->characterId];
		this->pendingSharedAnims = NULL;
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READBIN;
	case eREADCURRENTPLAYERPROGRESS_READBIN:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.bin", g_pczPlayerFileNameMap[this->characterId]);
		if (!this->BeginReadFromPath(pathBuf, &this->pendingCharacter->binBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_PARSEBIN;
	case eREADCURRENTPLAYERPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePlayerBin(this->pendingCharacter->binBuf, this->pendingCharacter);
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READDAT;
	case eREADCURRENTPLAYERPROGRESS_READDAT:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.dat", g_pczPlayerFileNameMap[this->characterId]);
		if (!this->BeginReadFromPath(pathBuf, &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_PARSEDAT;
	case eREADCURRENTPLAYERPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePlayerDat(this->currentPlayerTempFileBuf, this->pendingCharacter);
		virtualFree(this->currentPlayerTempFileBuf);
		this->currentPlayerTempFileBuf = NULL;
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READPCMN;
	case eREADCURRENTPLAYERPROGRESS_READPCMN:
		if (this->commonSoundUsers > 0) {
			this->commonSoundUsers++;
			this->pendingCharacter->hasCommonSounds = 1;
			this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READPV;
			return FALSE;
		}
		if (!this->BeginReadFromPath(makeSoundEffectFilepath(10), &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_PARSEPCMN;
	case eREADCURRENTPLAYERPROGRESS_PARSEPCMN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		AddWavInfo(10, this->currentPlayerTempFileBuf);
		virtualFree(this->currentPlayerTempFileBuf);
		this->currentPlayerTempFileBuf = NULL;
		this->commonSoundUsers++;
		this->pendingCharacter->hasCommonSounds = 1;
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_READPV;
	case eREADCURRENTPLAYERPROGRESS_READPV: {
		UINT charId = this->characterId;
		if (this->playerSoundUsers[charId] > 0) {
			this->playerSoundUsers[charId]++;
			this->pendingCharacter->hasPlayerSounds = 1;
			this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_ADDTOLINKEDLIST;
			return FALSE;
		}
		if (!this->BeginReadFromPath(makeSoundEffectFilepath(g_PlayerSoundFileMap[charId]), &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_PARSEPV;
	}
	case eREADCURRENTPLAYERPROGRESS_PARSEPV:
		if (!this->FinishRead()) {
			return FALSE;
		}
		AddWavInfo(g_PlayerSoundFileMap[this->characterId], this->currentPlayerTempFileBuf);
		virtualFree(this->currentPlayerTempFileBuf);
		this->currentPlayerTempFileBuf = NULL;
		this->playerSoundUsers[this->characterId]++;
		this->pendingCharacter->hasPlayerSounds = 1;
		this->pendingCharacter->pvFileId = g_PlayerSoundFileMap[this->characterId];
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_ADDTOLINKEDLIST;
	case eREADCURRENTPLAYERPROGRESS_ADDTOLINKEDLIST:
		this->pendingCharacter->ptrToNextOfPrev = this->ptrToNextOfLastCharacter;
		*this->ptrToNextOfLastCharacter = this->pendingCharacter;
		this->ptrToNextOfLastCharacter = &this->pendingCharacter->next;
		this->pendingCharacter->charId = this->characterId;
		this->pendingCharacter = NULL;
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_NEXTSLOT;
		this->currentPlayerIndex++;
	case eREADCURRENTPLAYERPROGRESS_NEXTSLOT:
		while (this->currentPlayerIndex < 4) {
			UINT charId = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + this->currentPlayerIndex));
			if (charId != 0xFFFFFFFF) {
				LoadedCharacter * loaded = this->characters;
				while (loaded != NULL) {
					if (loaded->charId == charId) {
						break;
					}
					loaded = loaded->next;
				}
				if (loaded == NULL) {
					this->characterId = charId;
					LoadedCharacter * fresh = (LoadedCharacter *)operator new(sizeof(LoadedCharacter));
					this->pendingCharacter = fresh;
					memset(fresh, 0, sizeof(LoadedCharacter));
					this->pendingCharacter->current = 1;
					break;
				}
				loaded->current = 1;
			}
			this->currentPlayerIndex++;
		}
		if (this->currentPlayerIndex < 4) {
			this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_CHECKSHAREDANIMS;
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADCURRENTPLAYERPROGRESS_FINISHED;
	case eREADCURRENTPLAYERPROGRESS_FINISHED:
		this->currentPlayersReading = 0;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00032610
// Status: matching
// Getter of the current players (eFILETYPE_PLAYER has its own, 0x33180): finds the
// loaded player (by the id, else by the low byte of the ids, which carry a flag in
// bit 8) and its shared animations, and returns what the kind y asks for, taking
// the animations' block where the player has none.
void * FileManager::getCurrentPlayer(UINT id, UINT y, UINT z) {
	LoadedCharacter * ch = this->characters;
	while (ch != NULL) {
		if (ch->charId == id) {
			goto found;
		}
		ch = ch->next;
	}
	ch = this->characters;
	while (ch != NULL) {
		if ((ch->charId & 0xFF) == id) {
			break;
		}
		ch = ch->next;
	}
	if (ch == NULL) {
		return NULL;
	}
found:
	LoadedSharedAnims * anims = this->sharedAnims;
	while (anims != NULL) {
		if (anims->id == ch->animsId) {
			goto haveAnims;
		}
		anims = anims->next;
	}
	anims = NULL;
haveAnims:
	switch (y) {
	case 0:
		return ch->models[z];
	case 1:
		return ch->shadowModel;
	case 2:
		return ch->gizaModel;
	case 3:
		return ch->clothModels[z];
	case 4:
		if (ch->binMotions[z] != NULL) {
			return ch->binMotions[z];
		}
		if (anims != NULL) {
			return anims->motions[z];
		}
		break;
	case 5:
		return (void *)(&ch->textureKey)[z];
	case 6:
		if (ch->binStats != NULL) {
			return ch->binStats;
		}
		if (anims != NULL) {
			return anims->stats;
		}
		break;
	case 7:
		if (ch->binTables != NULL) {
			return ch->binTables;
		}
		if (anims != NULL) {
			return anims->tables;
		}
		break;
	case 8:
		if (ch->binCameraMotions[z] != NULL) {
			return ch->binCameraMotions[z];
		}
		if (anims != NULL) {
			return anims->cameraMotions[z];
		}
		break;
	case 9:
		return (void *)10;
	case 10:
		return (void *)ch->pvFileId;
	}
	return NULL;
}

// Address: 0x00032790
// Status: matching
// Free function of the player files: drops the reads in progress (the animations and the
// player being read, with the references and sound effect users they took), and the
// players of the slots that nobody asked for with the initializer of a player. Both
// halves release a player the same way: the reference on the shared animations (freed
// with the last one), the .bin, the texture keys, the copies and models of the .dat,
// and the users of the sound effect files.
// The id is not used; the function ends with ret 4 like the other free functions of the
// table (0x31360). The loops over the player being read are for loops sharing one
// counter i: the texture-key loop then reloads the player at the top of every iteration,
// and the shared counter gives the [esi + edx - 0x34] operand order of the copy loops.
void FileManager::freeCurrentPlayer(UINT id) {
	if (this->pendingSharedAnims != NULL) {
		void * buf = this->pendingSharedAnims->buf;
		if (buf != NULL) {
			VirtualFree(buf, 0, MEM_RELEASE);
		}
		operator delete(this->pendingSharedAnims);
		this->pendingSharedAnims = NULL;
	}
	if (this->pendingCharacter != NULL) {
		LoadedCharacter * pending = this->pendingCharacter;
		if (pending->hasAnims != 0) {
			LoadedSharedAnims * anims = this->sharedAnims;
			if (anims != NULL) {
				do {
					if (anims->id == pending->animsId) {
						anims->refCount--;
						if (anims->refCount <= 0) {
							VirtualFree(anims->buf, 0, MEM_RELEASE);
							*anims->ptrToNextOfPrev = anims->next;
							if (anims->next != NULL) {
								anims->next->ptrToNextOfPrev = anims->ptrToNextOfPrev;
							} else {
								this->ptrToNextOfLastSharedAnims = anims->ptrToNextOfPrev;
							}
							operator delete(anims);
						}
						break;
					}
					anims = anims->next;
				} while (anims != NULL);
			}
		}
		if (this->pendingCharacter->binBuf != NULL) {
			VirtualFree(this->pendingCharacter->binBuf, 0, MEM_RELEASE);
		}
		if (this->pendingCharacter->textureKey != 0) {
			g_textureSlots.ReleaseTexture(this->pendingCharacter->textureKey);
		}
		for (UINT i = 0; i < this->pendingCharacter->textureCount; i++) {
			if (this->pendingCharacter->textureKeys[i] != 0) {
				g_textureSlots.ReleaseTexture(this->pendingCharacter->textureKeys[i]);
			}
		}
		for (i = 0; i < 13; i++) {
			if (this->pendingCharacter->partTextures[i] != NULL) {
				operator delete(this->pendingCharacter->partTextures[i]);
			}
			if (this->pendingCharacter->models[i] != NULL) {
				delete this->pendingCharacter->models[i];
			}
		}
		if (this->pendingCharacter->gizaPartTextures != NULL) {
			operator delete(this->pendingCharacter->gizaPartTextures);
		}
		if (this->pendingCharacter->gizaModel != NULL) {
			delete this->pendingCharacter->gizaModel;
		}
		if (this->pendingCharacter->shadowPartTextures != NULL) {
			operator delete(this->pendingCharacter->shadowPartTextures);
		}
		if (this->pendingCharacter->shadowModel != NULL) {
			delete this->pendingCharacter->shadowModel;
		}
		for (i = 0; i < 10; i++) {
			if (this->pendingCharacter->clothPartTextures[i] != NULL) {
				operator delete(this->pendingCharacter->clothPartTextures[i]);
			}
			if (this->pendingCharacter->clothModels[i] != NULL) {
				delete this->pendingCharacter->clothModels[i];
			}
		}
		if (this->pendingCharacter->hasCommonSounds != 0) {
			this->commonSoundUsers--;
			if (this->commonSoundUsers == 0) {
				ReleaseWavInfo(eSFXFILE_P_CMN);
			}
		}
		if (this->pendingCharacter->hasPlayerSounds != 0) {
			UINT charId = this->pendingCharacter->charId;
			UINT * users = &this->playerSoundUsers[charId];
			*users = *users - 1;
			if (this->playerSoundUsers[this->pendingCharacter->charId] == 0) {
				ReleaseWavInfo(this->pendingCharacter->pvFileId);
			}
		}
		operator delete(this->pendingCharacter);
		this->pendingCharacter = NULL;
		this->currentPlayersReading = 0;
	}
	if (this->currentPlayerTempFileBuf != NULL) {
		VirtualFree(this->currentPlayerTempFileBuf, 0, MEM_RELEASE);
		this->currentPlayerTempFileBuf = NULL;
	}
	LoadedCharacter * ptr = this->characters;
	while (ptr != NULL) {
		LoadedCharacter * next = ptr->next;
		if (ptr->current != 0) {
			if (ptr->requested != 0) {
				ptr->current = 0;
			} else {
			if (ptr->hasAnims != 0) {
				LoadedSharedAnims * anims = this->sharedAnims;
				if (anims != NULL) {
					do {
						if (anims->id == ptr->animsId) {
							anims->refCount--;
							if (anims->refCount <= 0) {
								VirtualFree(anims->buf, 0, MEM_RELEASE);
								*anims->ptrToNextOfPrev = anims->next;
								if (anims->next != NULL) {
									anims->next->ptrToNextOfPrev = anims->ptrToNextOfPrev;
								} else {
									this->ptrToNextOfLastSharedAnims = anims->ptrToNextOfPrev;
								}
								operator delete(anims);
							}
							break;
						}
						anims = anims->next;
					} while (anims != NULL);
				}
			}
			if (ptr->binBuf != NULL) {
				VirtualFree(ptr->binBuf, 0, MEM_RELEASE);
			}
			if (ptr->textureKey != 0) {
				g_textureSlots.ReleaseTexture(ptr->textureKey);
			}
			UINT n = 0;
			if (ptr->textureCount > 0) {
				do {
					if (ptr->textureKeys[n] != 0) {
						g_textureSlots.ReleaseTexture(ptr->textureKeys[n]);
					}
					n++;
				} while (n < ptr->textureCount);
			}
			for (UINT k = 0; k < 13; k++) {
				if (ptr->partTextures[k] != NULL) {
					operator delete(ptr->partTextures[k]);
				}
				if (ptr->models[k] != NULL) {
					delete ptr->models[k];
				}
			}
			if (ptr->gizaPartTextures != NULL) {
				operator delete(ptr->gizaPartTextures);
			}
			if (ptr->gizaModel != NULL) {
				delete ptr->gizaModel;
			}
			if (ptr->shadowPartTextures != NULL) {
				operator delete(ptr->shadowPartTextures);
			}
			if (ptr->shadowModel != NULL) {
				delete ptr->shadowModel;
			}
			for (UINT k = 0; k < 10; k++) {
				if (ptr->clothPartTextures[k] != NULL) {
					operator delete(ptr->clothPartTextures[k]);
				}
				if (ptr->clothModels[k] != NULL) {
					delete ptr->clothModels[k];
				}
			}
			if (ptr->hasCommonSounds != 0) {
				this->commonSoundUsers--;
				if (this->commonSoundUsers == 0) {
					ReleaseWavInfo(eSFXFILE_P_CMN);
				}
			}
			if (ptr->hasPlayerSounds != 0) {
				this->playerSoundUsers[ptr->charId]--;
				if (this->playerSoundUsers[ptr->charId] == 0) {
					ReleaseWavInfo(ptr->pvFileId);
				}
			}
				*ptr->ptrToNextOfPrev = ptr->next;
				if (ptr->next != NULL) {
					ptr->next->ptrToNextOfPrev = ptr->ptrToNextOfPrev;
				} else {
					this->ptrToNextOfLastCharacter = ptr->ptrToNextOfPrev;
				}
				operator delete(ptr);
			}
		}
		ptr = next;
	}
}

// Address: 0x00032C70
// Status: matching
// Reader of one player (eFILETYPE_PLAYER): the same steps as readCurrentPlayer for the
// player the initializer queued. A character id with bit 8 set (a player that has no
// shared animations) skips the animations; the tables are indexed by the low byte.
BOOL FileManager::readPlayer() {
	char pathBuf[260];
	switch (this->nextCurrentCharReadSwitch) {
	case eREADPLAYERPROGRESS_CHECKSHAREDANIMS: {
		if ((this->characterId & 0x100) != 0) {
			this->pendingCharacter->hasAnims = 0;
			this->pendingCharacter->animsId = ~0U;
			this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READBIN;
			return FALSE;
		}
		LoadedSharedAnims * anims = this->GetLoadedSharedAnims(g_PlayerSharedAnimsMap[this->characterId & 0xFF]);
		if (anims != NULL) {
			anims->refCount++;
			this->pendingCharacter->hasAnims = 1;
			this->pendingCharacter->animsId = g_PlayerSharedAnimsMap[this->characterId & 0xFF];
			this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READBIN;
			return FALSE;
		}
		LoadedSharedAnims * fresh = (LoadedSharedAnims *)operator new(sizeof(LoadedSharedAnims));
		this->pendingSharedAnims = fresh;
		memset(fresh, 0, sizeof(LoadedSharedAnims));
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READSHAREDANIMS;
	}
	case eREADPLAYERPROGRESS_READSHAREDANIMS:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.bin", animationsNames[g_PlayerSharedAnimsMap[this->characterId & 0xFF]]);
		if (!this->BeginReadFromPath(pathBuf, &this->pendingSharedAnims->buf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_PARSESHAREDANIMS;
	case eREADPLAYERPROGRESS_PARSESHAREDANIMS:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParseSharedAnims(this->pendingSharedAnims->buf, this->pendingSharedAnims);
		this->pendingSharedAnims->refCount = 1;
		this->pendingCharacter->hasAnims = 1;
		this->pendingCharacter->animsId = g_PlayerSharedAnimsMap[this->characterId & 0xFF];
		this->pendingSharedAnims->ptrToNextOfPrev = this->ptrToNextOfLastSharedAnims;
		*this->ptrToNextOfLastSharedAnims = this->pendingSharedAnims;
		this->ptrToNextOfLastSharedAnims = &this->pendingSharedAnims->next;
		this->pendingSharedAnims->id = g_PlayerSharedAnimsMap[this->characterId & 0xFF];
		this->pendingSharedAnims = NULL;
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READBIN;
	case eREADPLAYERPROGRESS_READBIN:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.bin", g_pczPlayerFileNameMap[this->characterId & 0xFF]);
		if (!this->BeginReadFromPath(pathBuf, &this->pendingCharacter->binBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_PARSEBIN;
	case eREADPLAYERPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePlayerBin(this->pendingCharacter->binBuf, this->pendingCharacter);
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READDAT;
	case eREADPLAYERPROGRESS_READDAT:
		wsprintf(pathBuf, "D:\\Media\\Player\\%s.dat", g_pczPlayerFileNameMap[this->characterId & 0xFF]);
		if (!this->BeginReadFromPath(pathBuf, &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_PARSEDAT;
	case eREADPLAYERPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePlayerDat(this->currentPlayerTempFileBuf, this->pendingCharacter);
		VirtualFree(this->currentPlayerTempFileBuf, 0, MEM_RELEASE);
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READPCMN;
	case eREADPLAYERPROGRESS_READPCMN:
		if (this->commonSoundUsers > 0) {
			this->commonSoundUsers++;
			this->pendingCharacter->hasCommonSounds = 1;
			this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READPV;
			return FALSE;
		}
		if (!this->BeginReadFromPath(makeSoundEffectFilepath(10), &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_PARSEPCMN;
	case eREADPLAYERPROGRESS_PARSEPCMN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		AddWavInfo(10, this->currentPlayerTempFileBuf);
		virtualFree(this->currentPlayerTempFileBuf);
		this->commonSoundUsers++;
		this->currentPlayerTempFileBuf = NULL;
		this->pendingCharacter->hasCommonSounds = 1;
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_READPV;
	case eREADPLAYERPROGRESS_READPV: {
		UINT charId = this->characterId & 0xFF;
		if (this->playerSoundUsers[charId] > 0) {
			this->playerSoundUsers[charId]++;
			this->pendingCharacter->hasPlayerSounds = 1;
			this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_ADDTOLINKEDLIST;
			return FALSE;
		}
		if (!this->BeginReadFromPath(makeSoundEffectFilepath(g_PlayerSoundFileMap[charId]), &this->currentPlayerTempFileBuf)) {
			return FALSE;
		}
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_PARSEPV;
	}
	case eREADPLAYERPROGRESS_PARSEPV: {
		if (!this->FinishRead()) {
			return FALSE;
		}
		AddWavInfo(g_PlayerSoundFileMap[this->characterId & 0xFF], this->currentPlayerTempFileBuf);
		virtualFree(this->currentPlayerTempFileBuf);
		UINT charId = this->characterId & 0xFF;
		this->currentPlayerTempFileBuf = NULL;
		UINT * users = &this->playerSoundUsers[charId];
		*users = *users + 1;
		this->pendingCharacter->hasPlayerSounds = 1;
		this->pendingCharacter->pvFileId = g_PlayerSoundFileMap[this->characterId & 0xFF];
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_ADDTOLINKEDLIST;
	}
	case eREADPLAYERPROGRESS_ADDTOLINKEDLIST:
		this->pendingCharacter->ptrToNextOfPrev = this->ptrToNextOfLastCharacter;
		*this->ptrToNextOfLastCharacter = this->pendingCharacter;
		this->ptrToNextOfLastCharacter = &this->pendingCharacter->next;
		this->pendingCharacter->charId = this->characterId;
		this->pendingCharacter = NULL;
		this->nextCurrentCharReadSwitch = eREADPLAYERPROGRESS_DONE;
	case eREADPLAYERPROGRESS_DONE:
		return TRUE;
	}
	return FALSE;
}

// Address: 0x001EE5F8
char * g_pczPlayerFileNameMap[24] = {
	"Beat",
	"Corn",
	"Gum",
	"Combo",
	"Bis",
	"Soda",
	"Yoyo",
	"YoyoB",
	"Galam",
	"Sugar",
	"Cube",
	"LShocker",
	"PJam",
	"NTank",
	"Immortal",
	"HellMets",
	"Rapid99",
	"Pots",
	"Gouji",
	"TypeA",
	"Clutch",
	"Jazz",
	"TypeB",
	"ZeroBeat"
};

// Address: 0x001EE658
UINT g_PlayerSharedAnimsMap[24] = { 1, 0, 3, 2, 3, 2, 0, 0, 1, 3, 3, 3, 2, 1, 1, 1, 3, 5, 4, 1, 1, 3, 2, 1 };

// Address: 0x001EE6B8
UINT g_PlayerSoundFileMap[24] = { 0xb, 0xd, 0xc, 0xe, 0x11, 0x14, 0x13, 0x13, 0x10, 0xf, 0x12, 0x1b, 0x17, 0x1a, 0x19, 0x1c, 0x18, 0x1f, 0x20, 0x1e, 0x15, 0x16, 0x21, 0x1d };

// Address: 0x001EE718
char * animationsNames[6] = {
	"SSizeCom",
	"NSizeCom",
	"LSizeCom",
	"FSizeCom",
	"GSizeCom",
	"PSizeCom"
};

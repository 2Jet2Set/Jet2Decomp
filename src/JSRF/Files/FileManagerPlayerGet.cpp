/* JSRF Decompilation: JSRF/Files/FileManagerPlayerGet.cpp
The files of one player (eFILETYPE_PLAYER): get and free. Init, check and read are in PlayerFileLoaders.cpp.
*/

#include "FileManagerPlayerGet.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x00033180
// Status: matching
// What the kind y asks for of a player who is not current, as getCurrentPlayer does for the current ones.
void * FileManager::getPlayer(UINT id, UINT y, UINT z) {
	LoadedCharacter * ch = this->characters;
	while (ch != NULL) {
		if (ch->charId == id && ch->current == 0) {
			goto found;
		}
		ch = ch->next;
	}
	ch = this->characters;
	while (ch != NULL) {
		if ((ch->charId & 0xFF) == id && ch->current == 0) {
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
	case ePLAYERDATA_MODEL:
		return ch->models[z];
	case ePLAYERDATA_SHADOWMODEL:
		return ch->shadowModels[0];
	case ePLAYERDATA_GIZAMODEL:
		return ch->gizaModels[0];
	case ePLAYERDATA_CLOTHMODEL:
		return ch->clothModels[z];
	case ePLAYERDATA_MOTION:
		if (ch->binMotions[z] != NULL) {
			return ch->binMotions[z];
		}
		if (anims != NULL) {
			return anims->motions[z];
		}
		break;
	case ePLAYERDATA_STATS:
		if (ch->binStats != NULL) {
			return ch->binStats;
		}
		if (anims != NULL) {
			return anims->stats;
		}
		break;
	case ePLAYERDATA_TABLES:
		if (ch->binTables != NULL) {
			return ch->binTables;
		}
		if (anims != NULL) {
			return anims->tables;
		}
		break;
	case ePLAYERDATA_CAMERAMOTION:
		if (ch->binCameraMotions[z] != NULL) {
			return ch->binCameraMotions[z];
		}
		if (anims != NULL) {
			return anims->cameraMotions[z];
		}
		break;
	case ePLAYERDATA_COMMONSFXFILE:
		return (void *)10;
	case ePLAYERDATA_SFXFILE:
		return (void *)ch->pvFileId;
	}
	return NULL;
}

// Address: 0x000332F0
// Status: matching
// Frees the reads in progress and then the player asked for with this id. One that is also a current player
// stays and loses the request; any other goes with its files, models and textures, and the shared animations
// and sounds go with their last user.
void FileManager::freePlayer(UINT id) {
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
		if (this->pendingCharacter->ribbonTextureKeys[0] != 0) {
			g_textureSlots.ReleaseTexture(this->pendingCharacter->ribbonTextureKeys[0]);
		}
		for (UINT i = 0; i < this->pendingCharacter->textureCount; i++) {
			if (this->pendingCharacter->textureKeys[i] != 0) {
				g_textureSlots.ReleaseTexture(this->pendingCharacter->textureKeys[i]);
			}
		}
		for (UINT k = 0; k < 13; k++) {
			UINT * copy = this->pendingCharacter->partTextures[k];
			if (copy != NULL) {
				operator delete(copy);
			}
			if (this->pendingCharacter->models[k] != NULL) {
				delete this->pendingCharacter->models[k];
			}
		}
		if (this->pendingCharacter->gizaPartTextures[0] != NULL) {
			operator delete(this->pendingCharacter->gizaPartTextures[0]);
		}
		if (this->pendingCharacter->gizaModels[0] != NULL) {
			delete this->pendingCharacter->gizaModels[0];
		}
		if (this->pendingCharacter->shadowPartTextures[0] != NULL) {
			operator delete(this->pendingCharacter->shadowPartTextures[0]);
		}
		if (this->pendingCharacter->shadowModels[0] != NULL) {
			delete this->pendingCharacter->shadowModels[0];
		}
		for (UINT k = 0; k < 10; k++) {
			if (this->pendingCharacter->clothPartTextures[k] != NULL) {
				operator delete(this->pendingCharacter->clothPartTextures[k]);
			}
			if (this->pendingCharacter->clothModels[k] != NULL) {
				delete this->pendingCharacter->clothModels[k];
			}
		}
		if (this->pendingCharacter->hasCommonSounds != 0) {
			this->commonSoundUsers--;
			if (this->commonSoundUsers == 0) {
				ReleaseWavInfo(eSFXFILE_P_CMN);
			}
		}
		if (this->pendingCharacter->hasPlayerSounds != 0) {
			UINT charId = this->pendingCharacter->charId & 0xFF;
			UINT * users = &this->playerSoundUsers[charId];
			*users = *users - 1;
			if (this->playerSoundUsers[this->pendingCharacter->charId & 0xFF] == 0) {
				ReleaseWavInfo(this->pendingCharacter->pvFileId);
			}
		}
		operator delete(this->pendingCharacter);
		this->pendingCharacter = NULL;
	}
	if (this->currentPlayerTempFileBuf != NULL) {
		VirtualFree(this->currentPlayerTempFileBuf, 0, MEM_RELEASE);
		this->currentPlayerTempFileBuf = NULL;
	}
	LoadedCharacter * ptr = this->characters;
	if (ptr != NULL) {
		LoadedCharacter * next;
		do {
			next = ptr->next;
			if (ptr->charId == id && ptr->requested != 0) {
				break;
			}
			ptr = next;
		} while (ptr != NULL);
		if (ptr == NULL) {
			return;
		}
		if (ptr->current != 0) {
			ptr->requested = 0;
			return;
		}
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
		if (ptr->ribbonTextureKeys[0] != 0) {
			g_textureSlots.ReleaseTexture(ptr->ribbonTextureKeys[0]);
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
		if (ptr->gizaPartTextures[0] != NULL) {
			operator delete(ptr->gizaPartTextures[0]);
		}
		if (ptr->gizaModels[0] != NULL) {
			delete ptr->gizaModels[0];
		}
		if (ptr->shadowPartTextures[0] != NULL) {
			operator delete(ptr->shadowPartTextures[0]);
		}
		if (ptr->shadowModels[0] != NULL) {
			delete ptr->shadowModels[0];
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
			this->playerSoundUsers[ptr->charId & 0xFF]--;
			if (this->playerSoundUsers[ptr->charId & 0xFF] == 0) {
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

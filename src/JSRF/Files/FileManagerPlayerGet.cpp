/* JSRF Decompilation: JSRF/Files/FileManagerPlayerGet.cpp
Object 0x00033180-0x000337FF: the getter and the free function of
eFILETYPE_PLAYER (one player), after its init (0x31490), check (0x31500), and
read (0x32C70) in PlayerFileLoaders.
*/

#include "FileManagerPlayerGet.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x00033180
// Status: matching
// Getter of the player files for eFILETYPE_PLAYER: the same as 0x32610 for a player that
// is not current (PlayerFileLoaders.cpp has the comments).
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
	case 0:
		return ch->models[z];
	case 1:
		return ch->shadowModels[0];
	case 2:
		return ch->gizaModels[0];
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

// Address: 0x000332F0
// Status: matching
// Free function of eFILETYPE_PLAYER: drops the reads in progress as 0x32790 does, then
// the player that was asked for with this id (the initializer set `requested`): a
// player that is current stays loaded and loses the request, any other is released:
// the reference on the shared animations (freed with the last one), the .bin, the
// texture keys, the copies and models of the .dat, and the users of the sound
// effect files.
// The loop over the texture keys and the search for the player are written the way
// VC7 compiles to the original (a for loop, and the next pointer read before the test).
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

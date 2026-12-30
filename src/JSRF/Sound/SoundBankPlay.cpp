/* JSRF Decompilation: JSRF/Sound/SoundBankPlay.cpp
CTrtSoundXbox: a sound file is loaded into a bank, and its sounds are played.
*/

#include "../../MUSASHI/MMath.hpp"
#include "TrtSoundXbox.hpp"


// Address: 0x00118BA0
// Status: matching
BOOL ReleaseWavInfo(UINT id) {
	CTrtSoundXbox * sndMgr = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
	// two ifs: as one with || it compiles differently
	if (id >= 400) {
		return FALSE;
	}
	if (sndMgr == NULL) {
		return FALSE;
	}
	return sndMgr->ReleaseWavInfo(id, 0);
}

// Address: 0x00118BD0
// Status: matching
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position) {
	CTrtSoundXbox * sndMgr = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
	if (sndMgr == NULL) {
		return FALSE;
	}
	return sndMgr->PlaceSound(handle, position);
}

// Address: 0x00118C00
// Status: matching
CTrtSoundXbox::CTrtSoundXbox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CTrtSoundXbox) - sizeof(CActBase));
	g_soundSystem->GetCaps(&this->caps);
	this->effectsLocation.dwI3DL2ReverbIndex = 0;
	this->effectsLocation.dwCrosstalkIndex = 1;
	LoadEffectsImage(g_soundSystem, "D:\\Media\\Sounds\\dsstdfx.bin", &this->effectsLocation);
	this->enabled = 1;
	this->sewerReverb = -1;
}

// Address: 0x00119570
// Status: matching
// CTrtSoundXbox::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00119590
// Status: matching
// Adds the bank record of a sound file read by the file manager (at most 256 banks, one per id). The unwind map shows a
// second `new`, ahead of the one that runs, in a branch that is never taken; which test led to it, and what it did with
// the record, is not certain.
UINT CTrtSoundXbox::AddWavInfo(UINT id, void * fileBuf) {
	if (this->wavInfoArrCount >= 0x100) {
		return 0;
	}
	int bank = this->FindWavInfo(id);
	if (bank >= 0) {
		return 0;
	}
	if (bank >= 0) {
		this->wavInfoArrs[bank] = new WavInfo(id, fileBuf, 1);
	} else {
		this->wavInfoArrs[this->wavInfoArrCount] = new WavInfo(id, fileBuf, 1);
	}
	this->CreateBankSounds(this->wavInfoArrCount);
	this->wavInfoArrCount++;
	return 1;
}

// Address: 0x00119670
// Status: matching
UINT AddWavInfo(UINT id, void * fileBuf) {
	CTrtSoundXbox * sndMgr = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
	if (sndMgr == NULL) {
		return 0;
	}
	return sndMgr->AddWavInfo(id, fileBuf);
}

// Address: 0x00118CB0
// Status: matching
CTrtSoundXbox::~CTrtSoundXbox() {
	for (UINT i = 0; i < 400; i++) {
		if (this->managers[i] != NULL) {
			this->managers[i]->Release();
			this->managers[i] = NULL;
			g_soundSystem->RemoveManager(i);
		}
	}
	for (UINT i = 0; i < this->wavInfoArrCount; i++) {
		if (this->wavInfoArrs[i] != NULL) {
			this->ReleaseWavInfo(this->wavInfoArrs[i]->id, 1);   // a defect: refused, as its manager is gone
		}
	}
}

// Address: 0x00118D70
// Status: matching
// Makes the sounds of the bank `bank` on the sound device from a list: one 0x38-byte description per
// sound (and per copy of it) after a list head that names the format, then the reverb and
// listener settings of the bank, then the 3D distances of each sound that is positioned. The listener ends ahead of that
// loop: its slot is the 3D buffer's there.
void CTrtSoundXbox::CreateBankSounds(int bank) {
	DWORD players = g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	WavInfo * wav = this->wavInfoArrs[bank];
	UINT total = wav->count * wav->copies;
	BOOL streamed = FALSE;
	UINT size = (total + 1) * sizeof(SoundCreationEntry);
	SoundCreationEntry * descs = (SoundCreationEntry *)operator new(size);
	memset(descs, 0, size);
	descs[0].size = sizeof(SoundCreationEntry);
	descs[0].flags = SOUND_ENTRY_FORMAT | SOUND_ENTRY_INDEX | SOUND_ENTRY_BUFFER_FLAGS;
	descs[0].bufferFlags = DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRL3D | DSBCAPS_PRIMARYBUFFER;
	descs[0].moduleOrFormat = (DWORD)&g_pcmStereo22050_16;
	this->sewerReverb = -1;
	if (wav->count > 0) {
		for (UINT j = 0; j < wav->count; j++) {
			SoundCreationEntry * desc = &descs[1 + j];
			desc->size = sizeof(SoundCreationEntry);
			desc->flags = SOUND_ENTRY_GROUP | SOUND_ENTRY_START_FLAGS | SOUND_ENTRY_DATA_SIZE | SOUND_ENTRY_DATA |
					SOUND_ENTRY_INDEX | SOUND_ENTRY_BUFFER_FLAGS;
			SoundBankRecord * record = &wav->entries[j];
			if ((record->flags & SoundBankRecord::FLAG_NO_PLACE) == 0 && players <= 1) {
				desc->bufferFlags = DSBCAPS_LOCDEFER | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRL3D;
				streamed = TRUE;
			} else {
				desc->bufferFlags = DSBCAPS_LOCDEFER;
			}
			desc->group = 0;
			desc->index = j + 1;
			desc->nameOrData = (DWORD)wav->formats[j];
			desc->sizeOrLanguage = wav->dataSizes[j];
			desc->startFlags = SOUND_START_FROM_START;
			if (wav->id >= 100) {
				if ((UINT)wav->loopEnds[j] > 0) {
					desc->startFlags = SOUND_START_FROM_START | SOUND_START_REPEAT;
				}
			} else if (wav->oneShots[j] == 0) {
				desc->startFlags = SOUND_START_FROM_START | SOUND_START_REPEAT;
			}
		}
	}
	if (!streamed) {
		wav->flags |= WavInfo::FLAG_NO_PLACES;
	}
	for (UINT copy = 1; copy < wav->copies; copy++) {
		if (wav->count > 0) {
			for (UINT j = 0; j < wav->count; j++) {
				SoundCreationEntry * desc = &descs[wav->count * copy + 1 + j];
				desc->size = sizeof(SoundCreationEntry);
				desc->flags = SOUND_ENTRY_GROUP | SOUND_ENTRY_START_FLAGS | SOUND_ENTRY_SOURCE | SOUND_ENTRY_INDEX |
						SOUND_ENTRY_BUFFER_FLAGS;
				SoundBankRecord * record = &wav->entries[j];
				if ((record->flags & SoundBankRecord::FLAG_NO_PLACE) == 0 && players <= 1) {
					desc->bufferFlags = DSBCAPS_LOCDEFER | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRL3D;
				} else {
					desc->bufferFlags = DSBCAPS_LOCDEFER;
				}
				desc->group = 0;
				desc->index = wav->count * copy + 1 + j;
				desc->source = j + 1;
				desc->startFlags = SOUND_START_FROM_START;
				if (wav->id >= 100) {
					if ((UINT)wav->loopEnds[j] > 0) {
						desc->startFlags = SOUND_START_FROM_START | SOUND_START_REPEAT;
					}
				} else if (wav->oneShots[j] == 0) {
					desc->startFlags = SOUND_START_FROM_START | SOUND_START_REPEAT;
				}
			}
		}
	}
	struct {
		DWORD size;
		UINT count;
		SoundCreationEntry * descs;
	} list = { 0xC, total + 1, descs };
	g_soundSystem->CreateManager(wav->id, &list, (CSoundManager * *)&this->managers[wav->id]);
	SoundParameters settings;
	memset(&settings, 0, sizeof(settings));
	{
		DSI3DL2LISTENER reverb = { -10000, -10000, 0.0f, 1.0f, 1.0f, -10000, 0.0f, -10000, 0.0f, 0.0f, 0.0f, 5000.0f };
		Listener3DBlock listener;
		memset(&listener, 0, sizeof(listener));
		listener.size = sizeof(listener);
		listener.orientFront.z = 1.0f;
		listener.orientTop.y = 1.0f;
		listener.distanceFactor = 0.1f;
		listener.rolloffFactor = 0.2f;
		settings.size = sizeof(settings);
		settings.flags = SOUND_PARAM_I3DL2 | SOUND_PARAM_ORIENTATION | SOUND_PARAM_DISTANCE_FACTOR |
				SOUND_PARAM_ROLLOFF_FACTOR;
		settings.blockKind = SOUND_BLOCK_I3DL2;
		settings.blockMask = I3DL2_LISTENER_ALL;
		settings.block = (DWORD *)&reverb;
		settings.block3D = &listener;
		g_soundSystem->ApplySoundParams(wav->id, 0, &settings);
	}
	if ((wav->flags & WavInfo::FLAG_NO_PLACES) == 0) {
		for (copy = 0; copy < wav->copies; copy++) {
			for (UINT j = 0; j < wav->count; j++) {
				if ((wav->entries[j].flags & SoundBankRecord::FLAG_NO_PLACE) == 0) {
					Buffer3DBlock buffer;
					memset(&buffer, 0, sizeof(buffer));
					buffer.size = sizeof(buffer);
					buffer.minDistance = wav->entries[j].minDistance;
					buffer.maxDistance = wav->entries[j].range;
					settings.flags = SOUND_PARAM_MIN_DISTANCE | SOUND_PARAM_MAX_DISTANCE;
					settings.block3D = &buffer;
					g_soundSystem->ApplySoundParams(wav->id, wav->count * copy + 1 + j, &settings);
				}
			}
		}
	}
	operator delete(descs);
}

// Address: 0x001191D0
// Status: matching
// Starts a copy of a sound at a position and returns the handle of the sound, -1 when it fails.
UINT CTrtSoundXbox::StartSoundCopy(UINT id, UINT index, int copy, D3DVECTOR * position, int wavInfoIndex) {
	this->wavInfoArrs[wavInfoIndex]->volume[index] = 1.0f;
	UINT sound = this->wavInfoArrs[wavInfoIndex]->count * copy + index + 1;
	float attenuation = (1.0f - this->volume);   // without the brackets it compiles differently
	int volume;
	if (attenuation == 1.0f) {
		volume = -9999;
	} else {
		volume = (int)(attenuation * attenuation * -2500.0f);
	}
	g_soundSystem->SetSoundVolumeRange(id, sound, -10000, volume);
	if (id < 100) {
		if ((g_bankRecordTables[id][index].flags & SoundBankRecord::FLAG_NO_PLACE) == 0) {
			this->PlaceSound(id << 16 | index, position);
		}
	} else {
		this->PlaceSound(id << 16 | index, position);
	}
	DWORD status;
	g_soundSystem->GetSoundState(id, sound, &status);
	if (status & (SOUND_STATE_PLAYING | SOUND_STATE_PAUSED)) {
		g_soundSystem->StopSoundItem(id, sound, 0);
	}
	if (g_soundSystem->StartSound(id, sound, SOUND_START_DEFAULT) >= 0) {
		return id << 16 | index;
	}
	return -1;
}

// Address: 0x001192E0
// Status: matching
// Plays a sound and returns its handle. -1 when it is not to be heard: in a demo, a menu or the character
// select by its flags, or too far away. 0 when the bank has no such sound. The players' loops of a grind and
// of a slide take one of g_bank10AltSoundIds that is free, so that each player has one.
int CTrtSoundXbox::PlaySound(UINT bank, UINT soundID, D3DVECTOR * position) {
	CActBase * playDemo = g_lpActMan->GetAction(eACTID_PLAYDEMO);
	CActBase * charSelect = g_lpActMan->GetAction(eACTID_CHARACTERSELECT);
	DWORD status;
	int i = this->FindWavInfo(bank);
	if (i < 0) {
		return -1;
	}
	WavInfo * wav = this->wavInfoArrs[i];
	if (wav->copies * wav->count <= soundID) {
		return 0;
	}
	if ((playDemo != NULL || this->menuOpen != 0) && (wav->entries[soundID].flags & SoundBankRecord::FLAG_NOT_IN_MENUS) != 0) {
		return -1;
	}
	if (charSelect != NULL && (wav->entries[soundID].flags & SoundBankRecord::FLAG_NOT_IN_CHARACTER_SELECT) != 0) {
		return -1;
	}
	if (position != NULL && (wav->flags & WavInfo::FLAG_NO_PLACES) == 0) {
		float range = wav->entries[soundID].range * 10.0f;
		if (range * range < vDistSquared(&this->listener, position)) {
			return -1;
		}
	}
	if (bank == eSFXFILE_P_CMN && (soundID == ePLAYERSOUND_GRINDLOOP || soundID == ePLAYERSOUND_SLIDELOOP)) {
		int players = 1;
		for (eACTID id = eACTID_PLAYERINPUT_MIN; id <= eACTID_PLAYERINPUT_MAX; id = (eACTID)(id + 1)) {
			if (g_lpActMan->GetAction(id) != NULL) {
				players++;
			}
		}
		if (players > 4) {
			players = 4;
		}
		for (int k = 0; k < players; k++) {
			g_soundSystem->GetSoundState(eSFXFILE_P_CMN, g_bank10AltSoundIds[soundID - ePLAYERSOUND_GRINDLOOP][k] + 1, &status);
			if ((status & (SOUND_STATE_PLAYING | SOUND_STATE_PAUSED)) == 0) {
				soundID = g_bank10AltSoundIds[soundID - ePLAYERSOUND_GRINDLOOP][k];
				break;
			}
		}
	}
	int copy = 0;
	for (int j = 0; j < (int)this->wavInfoArrs[i]->copies; j++) {
		g_soundSystem->GetSoundState(bank, this->wavInfoArrs[i]->count * j + 1 + soundID, &status);
		if ((status & (SOUND_STATE_PLAYING | SOUND_STATE_PAUSED)) == 0) {
			copy = j;
			break;
		}
	}
	return this->StartSoundCopy(bank, soundID, copy, position, i);
}

// Address: 0x00119540
// Status: matching
int __cdecl playSound(UINT bank, UINT soundID, D3DVECTOR * position) {
	CTrtSoundXbox * sndMgr = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
	if (sndMgr == NULL) {
		return 0;
	}
	return sndMgr->PlaySound(bank, soundID, position);
}


/* JSRF Decompilation: JSRF/Files/FileManagerEnemies.cpp
The enemy files of FileManager (init, check, get and read) with the tables of the enemies. freeEnemy is in
EventFiles.cpp.
*/
#include "FileTypeReaders.hpp"
#include "../Event/ActSequence.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Musashi.hpp"
#include "../Sound/CTrtSoundXbox.hpp" // eSFXFILE


// Address: 0x00027CD0
// Status: matching
// How stage 1 of the texture is combined, by the flags of the model's record.
static UINT ChooseDrawMode(UINT flags, CModel * model) {
	UINT result;
	if (flags & (eENEMYMODEL_LAYERED | eENEMYMODEL_SKINNED)) {
		if ((flags & eENEMYMODEL_BYMATERIAL) != 0) {
			result = eMODELDRAW_WHOLEBYMATERIAL;
		} else if ((flags & eENEMYMODEL_PLAIN) != 0) {
			result = eMODELDRAW_WHOLE;
		} else {
			result = eMODELDRAW_WHOLETOON;
			model->stage1Transform.y = model->stage1Transform.x = 0.25f;
			model->stage1Transform.z = model->stage1Transform.w = 0.0f;
		}
	} else if ((flags & eENEMYMODEL_PAINT) == 0) {
		if ((flags & eENEMYMODEL_BYMATERIAL) != 0) {
			result = eMODELDRAW_BYMATERIAL;
		} else if ((flags & eENEMYMODEL_PLAIN) != 0) {
			result = eMODELDRAW_PLAIN;
		} else {
			result = eMODELDRAW_TOON;
			model->stage1Transform.y = model->stage1Transform.x = 0.25f;
			model->stage1Transform.z = model->stage1Transform.w = 0.0f;
		}
	} else {
		if ((flags & eENEMYMODEL_BYMATERIAL) != 0) {
			result = eMODELDRAW_WHOLEBYMATERIAL;
		} else if ((flags & eENEMYMODEL_PLAIN) != 0) {
			result = eMODELDRAW_WHOLE;
		} else {
			result = eMODELDRAW_WHOLETOON;
			model->stage1Transform.y = model->stage1Transform.x = 0.25f;
			model->stage1Transform.z = model->stage1Transform.w = 0.0f;
		}
	}
	return result;
}

// The steps of readEnemy, in EnemyReader::state
enum eREADENEMYPROGRESS {
	eREADENEMYPROGRESS_READSOUND,
	eREADENEMYPROGRESS_PARSESOUND,
	eREADENEMYPROGRESS_READEFFECTDAT,
	eREADENEMYPROGRESS_PARSEEFFECTDAT,
	eREADENEMYPROGRESS_READEFFECTBIN,
	eREADENEMYPROGRESS_PARSEEFFECTBIN,
	eREADENEMYPROGRESS_READDAT,
	eREADENEMYPROGRESS_PARSEDAT,
	eREADENEMYPROGRESS_READBIN,
	eREADENEMYPROGRESS_PARSEBIN,
	eREADENEMYPROGRESS_SETPARTTEXTURES
};

// Address: 0x00027D40
// Status: matching
// Starts the read of an enemy: the table of initializers prepares it (its
// sections are read by the loaders that follow).
BOOL FileManager::initEnemy(UINT id) {
	EnemyReader & reader = this->enemyReader;
	reader.enemyId = id;
	if (g_EnemySoundFileMap[id] == -1) {
		reader.state = eREADENEMYPROGRESS_READEFFECTDAT;
	} else {
		reader.state = eREADENEMYPROGRESS_READSOUND;
	}
	(this->*enemyInitializers[id])();
	return TRUE;
}

// Address: 0x00027D70
// Status: matching
BOOL FileManager::checkEnemy(UINT id) {
	return this->enemyRecords[id].present;
}

// Address: 0x00027D90
// Status: matching
void * FileManager::getEnemy(UINT id, UINT y, UINT z) {
	if (this->enemyRecords[id].present != 0) {
		return &this->enemyRecords[id];
	}
	return NULL;
}

// Address: 0x00027DC0
// Status: matching
// Fills the enemy's record from its .bin file: the part textures (section 0), the motions (1) and the
// collision trees (2). They stay in the file's buffer; only their offsets are made into pointers.
void FileManager::ParseEnemyBin(FileSection * file) {
	EnemyFile * record = &this->enemyRecords[this->enemyReader.enemyId];
	FileSectionEntry * entry = &file->first;
	UINT count;
	for (UINT n = 0; n < file->count; n++) {
		FileSectionEntry * item = SECTION_DATA(FileSectionEntry, file, entry);
		entry = NEXT_ENTRY(file, entry);
		FileSection * section = (FileSection *)item++;
		switch (n) {
		case 2:
			count = section->count;
			record->collisionCount = count;
			if (count > 0) {
				record->collisions = new CollisionTreeNode *[count];
				for (UINT i = 0; i < record->collisionCount; i++) {
					if (item->size > 0) {
						record->collisions[i] = SECTION_DATA(CollisionTreeNode, section, item);
						g_collisionManager.RelocateTree(record->collisions[i], (int)record->collisions[i]);
					} else {
						record->collisions[i] = NULL;
					}
					item = NEXT_ENTRY(section, item);
				}
			} else {
				record->collisions = NULL;
			}
			break;
		case 0:
			count = section->count;
			record->partTexturesCount = count;
			if (count > 0) {
				record->partTextures = new UINT *[count];
				for (UINT j = 0; j < record->partTexturesCount; j++) {
					if (item->size > 0) {
						record->partTextures[j] = SECTION_DATA(UINT, section, item);
					} else {
						record->partTextures[j] = NULL;
					}
					item = NEXT_ENTRY(section, item);
				}
			} else {
				record->partTextures = NULL;
			}
			break;
		case 1:
			count = section->count;
			record->animationCount = count;
			if (count > 0) {
				record->animations = new Motion *[count];
				for (UINT k = 0; k < record->animationCount; k++) {
					if (item->size > 0) {
						record->animations[k] = SECTION_DATA(Motion, section, item);
						RelocateMotion(record->animations[k]);
					} else {
						record->animations[k] = NULL;
					}
					item = NEXT_ENTRY(section, item);
				}
			} else {
				record->animations = NULL;
			}
			break;
		}
	}
}

// Address: 0x00027F70
// Status: matching
// Loads the textures and the models of an enemy's .dat file into its record. modelFlags picks the class of
// each model and how it is drawn.
void FileManager::ParseEnemyDat(FileSection * file) {
	FileSectionEntry * item = SECTION_DATA(FileSectionEntry, file, &file->first);
	EnemyFile * record = &this->enemyRecords[this->enemyReader.enemyId];
	UINT i;
	FileSection * section = (FileSection *)item++;
	UINT f;
	UINT count = section->count;
	FileSectionEntry * entry = NEXT_ENTRY(file, &file->first);
	record->textureCount = count;
	if (count > 0) {
		record->textureKeys = new DWORD[count];
		for (i = 0; i < record->textureCount; i++) {
			if (item->size > 0) {
				record->textureKeys[i] = g_textureSlots.ParseTexture(SECTION_DATA(void, section, item));
			} else {
				record->textureKeys[i] = (DWORD)-1;
			}
			item = NEXT_ENTRY(section, item);
		}
	} else {
		record->textureKeys = NULL;
	}
	item = SECTION_DATA(FileSectionEntry, file, entry);
	section = (FileSection *)item++;
	count = section->count;
	record->modelCount = count;
	if (count > 0) {
		record->models = new CModel *[count];
		for (i = 0; i < record->modelCount; i++) {
			if (item->size > 0) {
				ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, section, item)->first;
				RelocateModel(SECTION_DATA(FileSection, section, item), data);
				if ((this->enemyReader.modelFlags[i] & eENEMYMODEL_SHADOW) != 0) {
					CShadowModel * skin = new CShadowModel;
					SET_MODEL_FLAG(skin, eMODELFLAG_SKINNED, this->enemyReader.modelFlags[i] & eENEMYMODEL_SKINNED);
					skin->Create(g_pMGameGLInterface, g_drawFactory, data);
					record->models[i] = skin;
				} else if ((this->enemyReader.modelFlags[i] & eENEMYMODEL_GIZA) != 0) {
					CGizaModel * big = new CGizaModel;
					big->Create(g_pMGameGLInterface, g_drawFactory, data);
					record->models[i] = big;
				} else if ((this->enemyReader.modelFlags[i] & eENEMYMODEL_LAYERED) != 0) {
					CLayeredModel * shaded = new CLayeredModel;
					SET_MODEL_FLAG(shaded, eMODELFLAG_WHOLEONLY, this->enemyReader.modelFlags[i] & eENEMYMODEL_WHOLEONLY);
					f = this->enemyReader.modelFlags[i];
					if ((f & eENEMYMODEL_ONEMATRIX) == 0) {
						f = f & eENEMYMODEL_SCALED ? 1 : 0;
					} else {
						f = f & eENEMYMODEL_SCALED ? 3 : 2;
					}
					shaded->shaderIndex = f;
					shaded->Create(g_pMGameGLInterface, g_drawFactory, data);
					shaded->drawMode = ChooseDrawMode(this->enemyReader.modelFlags[i], shaded);
					shaded->stage23Key = eTEXTUREKEY_MARK1;
					record->models[i] = shaded;
				} else if ((this->enemyReader.modelFlags[i] & eENEMYMODEL_PAINT) != 0) {
					CPaintModel * shaded = new CPaintModel;
					SET_MODEL_FLAG(shaded, eMODELFLAG_WHOLEONLY, this->enemyReader.modelFlags[i] & eENEMYMODEL_WHOLEONLY);
					f = this->enemyReader.modelFlags[i];
					if ((f & eENEMYMODEL_ONEMATRIX) == 0) {
						f = f & eENEMYMODEL_SCALED ? 1 : 0;
					} else {
						f = f & eENEMYMODEL_SCALED ? 3 : 2;
					}
					shaded->shaderIndex = f;
					shaded->Create(g_pMGameGLInterface, g_drawFactory, data);
					shaded->drawMode = ChooseDrawMode(this->enemyReader.modelFlags[i], shaded);
					shaded->stage2Key = eTEXTUREKEY_MARK1;
					record->models[i] = shaded;
				} else {
					record->models[i] = new CModel;
					SET_MODEL_FLAG(record->models[i], eMODELFLAG_SKINNED, this->enemyReader.modelFlags[i] & eENEMYMODEL_SKINNED);
					SET_MODEL_FLAG(record->models[i], eMODELFLAG_WHOLEONLY, this->enemyReader.modelFlags[i] & eENEMYMODEL_WHOLEONLY);
					f = this->enemyReader.modelFlags[i];
					if ((f & eENEMYMODEL_ONEMATRIX) == 0) {
						f = f & eENEMYMODEL_SCALED ? 1 : 0;
					} else {
						f = f & eENEMYMODEL_SCALED ? 3 : 2;
					}
					record->models[i]->shaderIndex = f;
					SET_MODEL_FLAG(record->models[i], eMODELFLAG_PLAINSHADERS, this->enemyReader.modelFlags[i] & eENEMYMODEL_PLAINSHADERS);
					SET_MODEL_FLAG(record->models[i], eMODELFLAG_OUTLINED, this->enemyReader.modelFlags[i] & eENEMYMODEL_OUTLINED);
					record->models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
					record->models[i]->drawMode = ChooseDrawMode(this->enemyReader.modelFlags[i], record->models[i]);
				}
				SET_MODEL_FLAG(record->models[i], eMODELFLAG_SCALED, this->enemyReader.modelFlags[i] & eENEMYMODEL_SCALED);
				SET_MODEL_FLAG(record->models[i], eMODELFLAG_CULLED, this->enemyReader.modelFlags[i] & eENEMYMODEL_CULLED);
				SET_MODEL_FLAG(record->models[i], eMODELFLAG_OUTLINED, this->enemyReader.modelFlags[i] & eENEMYMODEL_OUTLINED);
				if ((this->enemyReader.modelFlags[i] >> 16 & 1) == 0) {
					record->models[i]->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
				} else {
					record->models[i]->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
				}
				SET_MODEL_FLAG(record->models[i], eMODELFLAG_LIT, this->enemyReader.modelFlags[i] & eENEMYMODEL_LIT);
			} else {
				record->models[i] = NULL;
			}
			item = NEXT_ENTRY(section, item);
		}
	} else {
		record->models = NULL;
	}
}

// Address: 0x00028500
// Status: matching
// Reads the files of an enemy, one step a call: the sounds, the two effect files, then
// D:\Media\Enemy\<name>.dat (the models) and .bin (the motions and the collision trees). TRUE when all is
// read.
BOOL FileManager::readEnemy() {
	char path[256];
	UINT id = this->enemyReader.enemyId;
	EnemyFile * record = &this->enemyRecords[id];
	switch (this->enemyReader.state) {
	case eREADENEMYPROGRESS_READSOUND:
		if (this->BeginReadFromPath(makeSoundEffectFilepath(g_EnemySoundFileMap[id]), &this->enemyReader.file)) {
			this->enemyReader.state = eREADENEMYPROGRESS_PARSESOUND;
		}
		break;
	case eREADENEMYPROGRESS_PARSESOUND:
		if (this->FinishRead()) {
			AddWavInfo(g_EnemySoundFileMap[this->enemyReader.enemyId], this->enemyReader.file);
			virtualFree(this->enemyReader.file);
			this->enemyReader.state = eREADENEMYPROGRESS_READEFFECTDAT;
			return FALSE;
		}
		break;
	case eREADENEMYPROGRESS_READEFFECTDAT:
		if (g_enemyEffectFiles[id] == -1) {
			this->enemyReader.state = eREADENEMYPROGRESS_READDAT;
			return FALSE;
		}
		if (this->BeginReadFromPath(EffectFilePath(g_enemyEffectFiles[id], 0), &this->enemyReader.file)) {
			this->enemyReader.state = eREADENEMYPROGRESS_PARSEEFFECTDAT;
			return FALSE;
		}
		break;
	case eREADENEMYPROGRESS_PARSEEFFECTDAT:
		if (this->FinishRead()) {
			LoadEffects(g_enemyEffectFiles[this->enemyReader.enemyId], (FileSection **)&this->enemyReader.file);
			this->enemyReader.state = eREADENEMYPROGRESS_READEFFECTBIN;
			return FALSE;
		}
		break;
	case eREADENEMYPROGRESS_READEFFECTBIN:
		if (this->BeginReadFromPath(EffectFilePath(g_enemyEffectFiles[id], 1), &this->enemyReader.file)) {
			this->enemyReader.state = eREADENEMYPROGRESS_PARSEEFFECTBIN;
			return FALSE;
		}
		break;
	case eREADENEMYPROGRESS_PARSEEFFECTBIN:
		if (this->FinishRead()) {
			RetainEffectBin(g_enemyEffectFiles[this->enemyReader.enemyId], (FileSection **)&this->enemyReader.file);
			this->enemyReader.state = eREADENEMYPROGRESS_READDAT;
			return FALSE;
		}
		break;
	case eREADENEMYPROGRESS_READDAT:
		if (this->enemyRecords[id].present == 0) {
			wsprintf(path, "D:\\Media\\Enemy\\%s.dat", enemyFilenames[id]);
			if (!this->BeginReadFromPath(path, &this->enemyReader.file)) {
				break;
			}
			this->enemyReader.state = eREADENEMYPROGRESS_PARSEDAT;
		} else {
			return TRUE;
		}
	case eREADENEMYPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			break;
		}
		this->ParseEnemyDat((FileSection *)this->enemyReader.file);
		virtualFree(this->enemyReader.file);
		this->enemyReader.file = NULL;
		this->enemyReader.state = eREADENEMYPROGRESS_READBIN;
	case eREADENEMYPROGRESS_READBIN:
		wsprintf(path, "D:\\Media\\Enemy\\%s.bin", enemyFilenames[this->enemyReader.enemyId]);
		if (!this->BeginReadFromPath(path, (void **)&record->file)) {
			break;
		}
		this->enemyReader.state = eREADENEMYPROGRESS_PARSEBIN;
	case eREADENEMYPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			break;
		}
		this->ParseEnemyBin(record->file);
		this->enemyReader.state = eREADENEMYPROGRESS_SETPARTTEXTURES;
	case eREADENEMYPROGRESS_SETPARTTEXTURES:
		for (UINT i = 0; i < record->modelCount; i++) {
			if (i < record->partTexturesCount) {
				record->models[i]->partTextures = record->partTextures[i];
			} else {
				record->models[i]->partTextures = NULL;
			}
		}
		if (this->enemyReader.enemyId == eENEMY_ROBO) {
			this->SetHorizontalNormals();
		}
		record->present = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x001EC310
char * enemyFilenames[24] = {
	"Keikan",
	"Hayashi",
	"Patcar",
	"Zako",
	"Armed",
	"Kigurumi",
	"Heli",
	"Harrier",
	"Tank",
	"Benz",
	"Fire",
	"Arm",
	"Robo",
	"Train",
	0,
	"Noise",
	"Light",
	"Barricad",
	"Effect",
	"Akumu",
	"LastStage",
	"Tower",
	"Switch",
	"Manikin"
};


// Address: 0x001EC370
EnemyInitializer enemyInitializers[24] = {
	&FileManager::SetKeikanModelFlags,
	&FileManager::SetHayashiModelFlags,
	&FileManager::SetPatcarModelFlags,
	&FileManager::SetZakoModelFlags,
	&FileManager::SetArmedModelFlags,
	&FileManager::SetKigurumiModelFlags,
	&FileManager::SetHeliModelFlags,
	&FileManager::SetHarrierModelFlags,
	&FileManager::SetTankModelFlags,
	&FileManager::SetBenzModelFlags,
	&FileManager::SetFireModelFlags,
	&FileManager::SetArmModelFlags,
	&FileManager::SetRoboModelFlags,
	&FileManager::SetTrainModelFlags,
	0,
	&FileManager::SetNoiseModelFlags,
	&FileManager::SetLightModelFlags,
	&FileManager::SetBarricadModelFlags,
	&FileManager::SetEffectModelFlags,
	&FileManager::SetAkumuModelFlags,
	&FileManager::SetLastStageModelFlags,
	&FileManager::SetTowerModelFlags,
	&FileManager::SetSwitchModelFlags,
	&FileManager::SetManikinModelFlags
};

// Address: 0x001EC3D0
int g_EnemySoundFileMap[24] = {
	eSFXFILE_E_POLICE, eSFXFILE_E_HAYA_G, eSFXFILE_E_CAR, eSFXFILE_E_ARMY,
	eSFXFILE_E_POLICE, eSFXFILE_E_ARMY, eSFXFILE_E_HELI, eSFXFILE_E_HARRI,
	eSFXFILE_E_TANK, eSFXFILE_E_CAR, eSFXFILE_E_FIRE_K, eSFXFILE_E_ARM_K,
	eSFXFILE_E_ROBO, eSFXFILE_E_TRAIN, eSFXFILE_NON, eSFXFILE_E_NOISE,
	eSFXFILE_E_SEARCH, eSFXFILE_E_CMN, eSFXFILE_E_CMN, eSFXFILE_E_BOSS,
	eSFXFILE_NON, eSFXFILE_NON, eSFXFILE_NON, eSFXFILE_NON
};


// Address: 0x001EC430
int g_enemyEffectFiles[24] = { 7, 0xd, 0xc, 7, 8, 8, 9, 0x12, 0xa, 0x13, 0x14, 0x15, 0xe, 0x16, -1, 0x10, 0xb, 0xf, 0x11, 0x17, -1, -1, 0x18, 0 };


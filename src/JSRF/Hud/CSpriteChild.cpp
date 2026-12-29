/* JSRF Decompilation: JSRF/Hud/CSpriteChild.cpp
CSpriteChild, a sprite drawn as a child of another action, and OpenBars, PlaySystemSound and StageIndex.
*/

#include "CSpriteChild.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x000F7AF0
// Status: matching
// Makes the bars if there are none and has them slide in within frames.
void __cdecl OpenBars(float frames) {
	if (BARS() == NULL) {
		new CScreenBars(g_lpActMan->GetAction(eACTID_MISSIONOVERLAY), eACTID_SCREENBARS, eACTFLAG_SORTED2, CScreenBars::PLACE_OFF, 1.5f, 0);
	}
	CScreenBars * bars = BARS();
	if (bars != NULL) {
		bars->target = CScreenBars::PLACE_BARS;
	}
	bars = BARS();
	if (bars != NULL) {
		bars->moveFrames = frames;
	}
}

// Address: 0x000F7BC0
// Status: matching
void __cdecl PlaySystemSound(UINT soundId) {
	playSound(eSFXFILE_SYS, soundId, NULL);
}

// Address: 0x000F7BE0
// Status: matching
// The number of a stage from its id: the first number of the file plus the index in it.
DWORD __cdecl StageIndex(DWORD dwStageId) {
	DWORD index = dwStageId & 0xFFFF;
	DWORD base;
	switch (dwStageId >> 16) {
	case 1:
		base = 0;
		break;
	case 2:
		base = 4;
		break;
	case 3:
		base = 9;
		break;
	case 4:
		if (index < 3) {
			base = 0xE;
			break;
		}
		return 0x10;
	case 5:
		base = 0x11;
		break;
	default:
		base = 0x16;
		break;
	}
	return base + index;
}

// Address: 0x000F7C50
// Status: matching
CSpriteChild::CSpriteChild(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, UINT fileIndex, UINT spriteIndex,
	int animIndex, D3DVECTOR * offset, int * rotation, D3DVECTOR * scale, SpriteTexMatrix * spriteSource,
	float depth, int flags) :
	CActBase(lpParent, ActID, ActFlag) {
	this->flags = flags;
	this->kind = kind;
	this->fileIndex = fileIndex;
	this->spriteIndex = spriteIndex;
	this->animIndex = animIndex;
	if (offset != NULL) {
		this->offset.x = offset->x;
		this->offset.y = offset->y;
		this->offset.z = offset->z;
	} else {
		this->offset.x = 0.0f;
		this->offset.y = 0.0f;
		this->offset.z = 0.0f;
	}
	if (rotation != NULL) {
		this->rotation[0] = rotation[0];
		this->rotation[1] = rotation[1];
		this->rotation[2] = rotation[2];
	} else {
		this->rotation[0] = 0;
		this->rotation[1] = 0;
		this->rotation[2] = 0;
	}
	if (scale != NULL) {
		this->scale.x = scale->x;
		this->scale.y = scale->y;
		this->scale.z = scale->z;
	} else {
		this->scale.x = 1.0f;
		this->scale.y = 1.0f;
		this->scale.z = 1.0f;
	}
	if (spriteSource != NULL) {
		this->hasTextureTransform = TRUE;
		this->textureTransform = *spriteSource;
	} else {
		this->hasTextureTransform = FALSE;
	}
	this->depth = depth;
	this->sprite = NULL;
	this->animation = NULL;
	this->unused_0xA4 = 0;
	this->frame = 0;
	this->unused_0x48 = 0;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_NEW;
	this->unused_0xAC = 0;
	switch (kind) {
	case eSPRITEFILE_CHARICON:
		this->sprite = (CModel *)FileGet(eFILETYPE_CHARICON, fileIndex, 0, spriteIndex);
		if (animIndex != -1) {
			this->animation = (Motion *)FileGet(eFILETYPE_CHARICON, this->fileIndex, 0, animIndex);
		}
		break;
	case eSPRITEFILE_MAP:
		this->sprite = (CModel *)FileGet(eFILETYPE_MAP, fileIndex, eMAPDATA_TEXTURE, spriteIndex);
		if (animIndex != -1) {
			this->animation = (Motion *)FileGet(eFILETYPE_MAP, this->fileIndex, eMAPDATA_TEXTURE, animIndex);
		}
		break;
	case eSPRITEFILE_GARAGE:
		this->sprite = (CModel *)FileGet(eFILETYPE_GARAGE, fileIndex, eGARAGEDATA_MODEL, spriteIndex);
		break;
	default:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, spriteIndex);
		if (animIndex != -1) {
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, animIndex);
		}
		break;
	}
	if (this->flags & FLAG_LIT) {
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_LIT, TRUE);
	}
}

// Address: 0x000F7E80
// Status: matching
CSpriteChild::~CSpriteChild() {
}

// Address: 0x000F7E90
// Status: matching
// Steps the frame and wraps it after the last one of the animation.
void CSpriteChild::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->frame = 0.0f;
		this->state = STATE_PLAYS;
	case STATE_PLAYS:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		break;
	}
}

// Address: 0x000F7F00
// Status: matching
void CSpriteChild::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: case eDRAWPHASE_SORTED1: case eDRAWPHASE_OPAQUE2: case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(this->depth - 25.0f);
		PushIdentityMatrix();
		if (this->flags & FLAG_LIT) {
			LightSettings light = *g_lightStack.currentPart;
			light.lightDirection1.x = 0.0f;
			light.lightDirection1.y = 0.0f;
			light.lightDirection1.z = 1.0f;
			light.fogEnable = FALSE;
			light.lightColour = 0xFFFFFF;
			light.ambient = 0xFFFFFF;
			g_lightStack.PushPart();
			g_lightStack.SetPart(&light);
			g_lightStack.ApplyPartLights(FALSE);
		}
		TranslateCoord(&this->position.x);
		TranslateCoord(&this->offset.x);
		RotateCoord(this->rotation, 0);
		ScaleCoord(&this->scale.x);
		if (this->sprite != NULL) {
			if (this->hasTextureTransform != 0) {
				this->sprite->entryList->SetTextureTransformKind(0, 7);
				this->sprite->entryList->SetTextureTransform(0, this->textureTransform.values);
			}
			this->sprite->Draw(this->animation, this->frame);
			if (this->hasTextureTransform != 0) {
				this->sprite->entryList->ResetTextureTransform(0);
			}
		}
		if (this->flags & FLAG_LIT) {
			g_lightStack.PopPart();
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x000F80A0
// Status: matching
// CSpriteChild::`scalar_deleting_destructor', generated with the vtable.

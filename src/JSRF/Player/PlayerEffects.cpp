/* JSRF Decompilation: JSRF/Player/PlayerEffects.cpp
The actions that follow the player: CPlayerEffects (sparks, paint, boost), CWindEffect, the ribbons of
boosting and of wall riding (CSkateRibbon, CWallrideRibbon) with the copies that fade out behind them, and
CAttachedEffect.
*/

#include "PlayerEffects.hpp"
#include "PlayerHelpers.hpp"
#include "../Stage/CShatteringStageObjects.hpp" // CollisionPlane, DistanceToPlane
#include "../../MUSASHI/MMath.hpp"

float __cdecl FAbs(float x);
float __cdecl FSqrt(float x);
extern int g_texIndexPerStage[4];

// A speed setting of the grind effects: GRIND_NS where they start, GRIND_XS where they are at full strength
// (GRIND_NR and GRIND_XR are the strengths there). The parentheses keep the two factors apart.
#define grindSetting(setting) ((g_graphicsSettings.getGraphicsSetting(setting) * 10000.0f) * 4.6296295e-06f)

// The strength of the speed effects: GRIND_NR below the speed GRIND_NS, GRIND_XR above GRIND_XS, in
// proportion between the two, then limited to 0 to 1.
#define speedEffectStrength(strength, player) { \
	if (FAbs((player)->speedForwards) < grindSetting(eGRAPHICSSETTINGTYPE_GRIND_NS)) { \
		strength = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GRIND_NR); \
	} else if (FAbs((player)->speedForwards) > grindSetting(eGRAPHICSSETTINGTYPE_GRIND_XS)) { \
		strength = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GRIND_XR); \
	} else { \
		strength = FAbs((player)->speedForwards) - grindSetting(eGRAPHICSSETTINGTYPE_GRIND_NS); \
		strength = strength / (grindSetting(eGRAPHICSSETTINGTYPE_GRIND_XS) - grindSetting(eGRAPHICSSETTINGTYPE_GRIND_NS)); \
		strength = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GRIND_NR) + (g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GRIND_XR) - g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GRIND_NR)) * strength; \
	} \
	strength = fmin(strength, 1.0f); \
	strength = fmax(strength, 0.0f); \
}

// Keeps one effect of CEffectManager in step with whether it is wanted: starts it the first time, shows it
// again after it was hidden, moves it, points it (when dir is given) and scales it (with useScale); hides it
// when it is not wanted.
#define keepEffect(effects, handle, active, wanted, type, position, spawnDir, dir, useScale, scale) { \
	if (wanted) { \
		if (*(handle) < 0) { \
			*(handle) = (effects)->CreateEffect((type), (position), (spawnDir)); \
			*(active) = 1; \
		} else { \
			if (*(active) == 0) { \
				(effects)->SetEmissionStopped(*(handle), 0); \
				*(active) = 1; \
			} \
			(effects)->SetPosition(*(handle), (position)); \
			if ((dir) != NULL) { \
				(effects)->SetDirection(*(handle), (dir)); \
			} \
			if (useScale) { \
				(effects)->SetBlend(*(handle), (scale)); \
			} \
		} \
	} else if (*(active) != 0) { \
		(effects)->SetEmissionStopped(*(handle), 1); \
		*(active) = 0; \
	} \
}

// Address: 0x000947F0
// Status: matching
CPlayerEffects::CPlayerEffects(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	this->handles[0] = -1;
	this->handles[1] = -1;
	this->handles[2] = -1;
	this->handles[3] = -1;
	this->handles[4] = -1;
	this->handles[5] = -1;
	this->handles[6] = -1;
	this->handles[7] = -1;
	this->handles[8] = -1;
	this->handles[9] = -1;
	this->handles[10] = -1;
	this->handles[11] = -1;
	this->handles[12] = -1;
	this->handles[13] = -1;
	this->handles[14] = -1;
	this->handles[15] = -1;
	this->handles[16] = -1;
	this->handles[17] = -1;
	this->handles[18] = -1;
	this->handles[19] = -1;
	this->handles[20] = -1;
	this->active[0] = 0;
	this->active[1] = 0;
	this->active[2] = 0;
	this->active[3] = 0;
	this->active[4] = 0;
	this->active[5] = 0;
	this->active[6] = 0;
	this->active[7] = 0;
	this->active[8] = 0;
	this->active[9] = 0;
	this->active[10] = 0;
	this->active[11] = 0;
	this->active[12] = 0;
	this->active[13] = 0;
	this->active[14] = 0;
	this->active[15] = 0;
	this->active[16] = 0;
	this->active[17] = 0;
	this->active[18] = 0;
	this->active[19] = 0;
	this->active[20] = 0;
}

#define RELEASE(i) if (this->handles[i] >= 0) { effects->StopEmission(this->handles[i]); }

// Address: 0x00097370
// Status: matching
// CPlayerEffects::`scalar_deleting_destructor', generated with the vtable.

// Releases every effect that is still running, then ~CActBase.
// Address: 0x000948F0
// Status: matching
CPlayerEffects::~CPlayerEffects() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		RELEASE(0);
		RELEASE(1);
		RELEASE(2);
		RELEASE(3);
		RELEASE(4);
		RELEASE(5);
		RELEASE(6);
		RELEASE(7);
		RELEASE(8);
		RELEASE(9);
		RELEASE(10);
		RELEASE(11);
		RELEASE(12);
		RELEASE(13);
		RELEASE(14);
		RELEASE(15);
		RELEASE(16);
		RELEASE(17);
		RELEASE(18);
		RELEASE(19);
		RELEASE(20);
	}
}

#undef RELEASE

// Keeps the effects that follow the player going while player->animationFlags, the boost and the ground ask for
// them: sparks at the feet, paint at the hand, the boost, the trail on the ground. The mission's flags say which
// groups are allowed.
// Address: 0x00094AB0
// Status: matching
void CPlayerEffects::Exec1Default() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player == NULL) {
		return;
	}
	if (effects == NULL) {
		return;
	}
	D3DVECTOR velocity;  // the player's velocity, negated
	D3DVECTOR boneSpan;  // from one bone position to the next
	D3DVECTOR normal;
	D3DVECTOR offset;
	float     strength;
	velocity.x = -player->moveVector.x;
	velocity.y = -player->moveVector.y;
	velocity.z = -player->moveVector.z;
	boneSpan.x = player->attachPointsWorld[4].x - player->attachPointsWorld[3].x;
	boneSpan.y = player->attachPointsWorld[4].y - player->attachPointsWorld[3].y;
	boneSpan.z = player->attachPointsWorld[4].z - player->attachPointsWorld[3].z;
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_GRIND) {
		D3DVECTOR dir = velocity;
		if (FAbs(player->speedForwards) >= grindSetting(eGRAPHICSSETTINGTYPE_GRIND_NS)) {
			speedEffectStrength(strength, player);
			vNormalized(&dir, &dir);
			keepEffect(effects, &this->handles[0], &this->active[0], (player->animationFlags & eANIMFLAG_GRIND0) && player->grindBraking == 0, eEFFECT_GRINDSPARKS, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, strength);
			keepEffect(effects, &this->handles[1], &this->active[1], (player->animationFlags & eANIMFLAG_GRIND1) && player->grindBraking == 0, eEFFECT_GRINDSPARKS, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, strength);
			keepEffect(effects, &this->handles[2], &this->active[2], (player->animationFlags & eANIMFLAG_GRIND0) && player->grindBraking != 0, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, strength);
			keepEffect(effects, &this->handles[3], &this->active[3], (player->animationFlags & eANIMFLAG_GRIND1) && player->grindBraking != 0, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, strength);
		} else {
			keepEffect(effects, &this->handles[0], &this->active[0], FALSE, eEFFECT_GRINDSPARKS, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 0.0f);
			keepEffect(effects, &this->handles[1], &this->active[1], FALSE, eEFFECT_GRINDSPARKS, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 0.0f);
			keepEffect(effects, &this->handles[2], &this->active[2], FALSE, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 0.0f);
			keepEffect(effects, &this->handles[3], &this->active[3], FALSE, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 0.0f);
		}
	}
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_SLIDE) {
		D3DVECTOR dir = velocity;
		if (FAbs(player->speedForwards) >= grindSetting(eGRAPHICSSETTINGTYPE_GRIND_NS)) {
			speedEffectStrength(strength, player);
			vNormalized(&dir, &dir);
			keepEffect(effects, &this->handles[16], &this->active[16], (player->animationFlags & eANIMFLAG_SLIDE0) != 0, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, strength);
			keepEffect(effects, &this->handles[17], &this->active[17], (player->animationFlags & eANIMFLAG_SLIDE1) != 0, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, strength);
		} else {
			keepEffect(effects, &this->handles[16], &this->active[16], FALSE, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 0.0f);
			keepEffect(effects, &this->handles[17], &this->active[17], FALSE, eEFFECT_GRINDBRAKE, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 0.0f);
		}
		D3DVECTOR dir2 = velocity;
		if (FSqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z) > 1.0f) {
			vNormalized(&dir2, &dir2);   // not used
			strength = player->speedForwards * 0.432f;
			strength = fmin(strength, 1.0f);
			strength = fmax(strength, 0.2f);
			keepEffect(effects, &this->handles[14], &this->active[14], (player->animationFlags & eANIMFLAG_SLIDEDUST0) != 0, eEFFECT_FEET, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, NULL, TRUE, strength);
			keepEffect(effects, &this->handles[15], &this->active[15], (player->animationFlags & eANIMFLAG_SLIDEDUST1) != 0, eEFFECT_FEET, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, NULL, TRUE, strength);
		}
	}
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_DUST) {
		D3DVECTOR dir2 = velocity;
		if (FSqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z) > 1.0f) {
			strength = player->speedForwards * 0.432f;
			strength = fmin(strength, 1.0f);
			strength = fmax(strength, 0.2f);
			vNormalized(&dir2, &dir2);   // not used
			keepEffect(effects, &this->handles[4], &this->active[4], (player->animationFlags & eANIMFLAG_DUST0) != 0, eEFFECT_FEET, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, NULL, TRUE, strength);
			keepEffect(effects, &this->handles[5], &this->active[5], (player->animationFlags & eANIMFLAG_DUST1) != 0, eEFFECT_FEET, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, NULL, TRUE, strength);
		}
	}
	D3DVECTOR * bone = &player->attachPointsWorld[3];
	keepEffect(effects, &this->handles[6], &this->active[6], (player->animationFlags & eANIMFLAG_SPRAYTAG) != 0, eEFFECT_SPRAYTAG, bone, &boneSpan, &boneSpan, FALSE, 0.0f);
	keepEffect(effects, &this->handles[7], &this->active[7], (player->animationFlags & eANIMFLAG_SPRAYAIR) != 0, eEFFECT_SPRAYAIR, bone, &boneSpan, &boneSpan, FALSE, 0.0f);
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_BOOSTTRAIL) {
		D3DVECTOR dir = velocity;
		vNormalized(&dir, &dir);
		keepEffect(effects, &this->handles[8], &this->active[8], player->boostTimer != 0, eEFFECT_BOOST, &player->attachPointsWorld[ePLAYERPOINT_BOOST0], NULL, &dir, TRUE, 1.0f);
		keepEffect(effects, &this->handles[9], &this->active[9], player->boostTimer != 0, eEFFECT_BOOST, &player->attachPointsWorld[ePLAYERPOINT_BOOST1], NULL, &dir, TRUE, 1.0f);
	}
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_SKATETRAIL) {
		D3DVECTOR dir = velocity;
		vNormalized(&dir, &dir);
		if (player->boostTimer == 0 && (player->animationFlags & eANIMFLAG_SKATETRAIL) && player->wallAttribute != 2) {
			keepEffect(effects, &this->handles[10], &this->active[10], TRUE, eEFFECT_SKATETRAIL, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 1.0f);
			keepEffect(effects, &this->handles[11], &this->active[11], TRUE, eEFFECT_SKATETRAIL, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 1.0f);
		} else {
			keepEffect(effects, &this->handles[10], &this->active[10], FALSE, eEFFECT_SKATETRAIL, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 1.0f);
			keepEffect(effects, &this->handles[11], &this->active[11], FALSE, eEFFECT_SKATETRAIL, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 1.0f);
		}
		if (player->boostTimer == 0 && (player->animationFlags & eANIMFLAG_SKATETRAIL) && player->wallAttribute == 2) {
			keepEffect(effects, &this->handles[12], &this->active[12], TRUE, eEFFECT_SKATETRAIL2, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 1.0f);
			keepEffect(effects, &this->handles[13], &this->active[13], TRUE, eEFFECT_SKATETRAIL2, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 1.0f);
		} else {
			keepEffect(effects, &this->handles[12], &this->active[12], FALSE, eEFFECT_SKATETRAIL2, &player->attachPointsWorld[ePLAYERPOINT_FOOT0], NULL, &dir, TRUE, 1.0f);
			keepEffect(effects, &this->handles[13], &this->active[13], FALSE, eEFFECT_SKATETRAIL2, &player->attachPointsWorld[ePLAYERPOINT_FOOT1], NULL, &dir, TRUE, 1.0f);
		}
	}
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_WATERTRAIL) {
		if (FSqrt(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z) > 0.1f) {
			strength = player->speedForwards * 0.61714286f;
			strength = fmin(strength, 1.0f);
			strength = fmax(strength, 0.1f);
			keepEffect(effects, &this->handles[18], &this->active[18], player->inWater != 0 && player->waterAttribute == 1, eEFFECT_WATERTRAIL2, &player->waterPoint, NULL, NULL, TRUE, strength);
			keepEffect(effects, &this->handles[19], &this->active[19], player->inWater != 0 && player->waterAttribute == 0, eEFFECT_WATERTRAIL, &player->waterPoint, NULL, NULL, TRUE, strength);
		} else {
			keepEffect(effects, &this->handles[18], &this->active[18], FALSE, eEFFECT_WATERTRAIL2, &player->waterPoint, NULL, NULL, TRUE, 0.0f);
			keepEffect(effects, &this->handles[19], &this->active[19], FALSE, eEFFECT_WATERTRAIL, &player->waterPoint, NULL, NULL, TRUE, 0.0f);
		}
	}
	if (getMissionFlags5Inverted() & eMISSIONEFFECT_HEADWIND) {
		PushIdentityMatrix();
		RotateX(player->angles[0]);
		RotateZ(player->angles[2]);
		RotateY(player->angles[1]);
		D3DVECTOR forward;
		forward.x = 0.0f;
		forward.y = 0.0f;
		forward.z = 14.0f;
		TransformNormal(&offset.x, &forward.x);
		velocity.x = 0.0f;
		velocity.y = 0.0f;
		velocity.z = -1.0f;
		TransformNormal(&normal.x, &velocity.x);
		PopMatrix();
		D3DVECTOR dir;
		dir.x = player->attachPointsWorld[ePLAYERPOINT_BODY].x;
		dir.y = player->attachPointsWorld[ePLAYERPOINT_BODY].y;
		dir.z = player->attachPointsWorld[ePLAYERPOINT_BODY].z;
		vAdd(&dir, &offset);
		keepEffect(effects, &this->handles[20], &this->active[20], (player->animationFlags & eANIMFLAG_HEADWIND) && player->boostTimer == 0, eEFFECT_HEADWIND, &dir, &normal, &normal, FALSE, 0.0f);
	}
}

#undef keepEffect
#undef speedEffectStrength
#undef grindSetting

// Address: 0x00095FC0
// Status: matching
CWindEffect::CWindEffect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	this->playing = 0;
	this->kind = 0;
	this->variant = 0;
}

// Address: 0x00097390
// Status: matching
// CWindEffect::`scalar_deleting_destructor', generated with the vtable.

// Stops its effect, then ~CActBase.
// Address: 0x00095FF0
// Status: matching
CWindEffect::~CWindEffect() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL && this->playing != 0) {
		effects->StopEmission(this->handle);
		this->playing = 0;
	}
}

#define WIND_STATE(state, whenSet, whenClear) \
	case state: \
		if (player->facingBackwards != 0) { \
			id = whenSet; \
			this->variant = 1; \
		} else { \
			id = whenClear; \
			this->variant = 0; \
		} \
		break;

// The wind that whirls round the player when it turns round on a rail, for as long as the animation lasts.
// Address: 0x00096070
// Status: matching
void CWindEffect::Exec1Default() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	int id = 0;
	switch (player->currentAnimation) {
	WIND_STATE(0x1B, 1, 2)
	WIND_STATE(0x23, 3, 4)
	WIND_STATE(0x2B, 5, 6)
	WIND_STATE(0x33, 7, 8)
	WIND_STATE(0x3B, 9, 10)
	WIND_STATE(0x43, 11, 12)
	WIND_STATE(0x1C, 13, 14)
	WIND_STATE(0x24, 15, 16)
	WIND_STATE(0x2C, 17, 18)
	WIND_STATE(0x34, 19, 20)
	WIND_STATE(0x3C, 21, 22)
	WIND_STATE(0x44, 23, 24)
	}
	D3DVECTOR up;
	D3DVECTOR direction;
	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	PushIdentityMatrix();
	RotateX(player->drawAngles[0]);
	RotateZ(player->drawAngles[2]);
	RotateY(player->drawAngles[1] + 0x8000);
	TransformNormal(&direction.x, &up.x);
	PopMatrix();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		if (id != 0) {
			if (this->kind == id) {
				if (effects->IsOver(this->handle) == 1) {
					this->playing = 0;
				} else {
					effects->SetPosition(this->handle, &player->attachPointsWorld[ePLAYERPOINT_BODY]);
					effects->SetDirection(this->handle, &direction);
				}
			} else {
				if (this->playing != 0) {
					effects->StopEmission(this->handle);
				}
				if (this->variant != 0) {
					this->handle = effects->CreateEffect(eEFFECT_WIND, &player->attachPointsWorld[ePLAYERPOINT_BODY], &direction);
				} else {
					this->handle = effects->CreateEffect(eEFFECT_WIND2, &player->attachPointsWorld[ePLAYERPOINT_BODY], &direction);
				}
				this->playing = 1;
			}
			this->kind = id;
		} else if (this->playing != 0) {   // a defect: kind stays, so the same turn twice in a row makes the wind once
			effects->StopEmission(this->handle);
			this->playing = 0;
		}
		if (player->movementState != MOVESTATE_GRIND && this->playing != 0) {
			effects->StopEmission(this->handle);
			this->playing = 0;
		}
	}
}

#undef WIND_STATE

// Address: 0x000963E0
// Status: matching
CSkateRibbon::CSkateRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED1);
	this->counts[0] = 0;
	this->counts[1] = 0;
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffers[0]);
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffers[1]);
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			this->handles[i][j] = -1;
		}
	}
	this->unused_0x1E84[0] = 0;
	this->unused_0x1E84[1] = 0;
}

// CSkateRibbon::`scalar_deleting_destructor', generated with the vtable.
// Address: 0x000973B0
// Status: matching

void CFadingWallrideRibbon::Exec1Default() {
	int framesLeft = this->framesLeft;
	if (framesLeft < 0x3C) {
		this->fade = framesLeft * 256 / 0x3C;
	} else {
		this->fade = 0x100;
	}
	this->framesLeft = framesLeft - 1;
	if (this->framesLeft < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// The two points of the player (ePLAYERPOINT) that each side of a ribbon follows, and the frames of the boost
// animation in which a side leaves one
extern int  g_ribbonAttachIndices[2][2];
extern BYTE g_ribbonFrameFlags[2][0x1C];

// While the player boosts on the ground, puts two of its points for each side, moved onto the ground, in
// front of the samples of the ribbon, and moves the two effects at its head. When a side stops, a
// CFadingRibbon takes its samples over and fades them out.
// Address: 0x000973D0
// Status: matching
void CSkateRibbon::Exec1Default() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	for (UINT i = 0; i < 2; i++) {
		for (UINT j = 0; j < 2; j++) {
			this->current[i][j].x = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].x;
			this->current[i][j].y = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].y;
			this->current[i][j].z = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].z;
		}
	}
	for (UINT i = 0; i < 2; i++) {
		UINT frame = (UINT)player->animationFrame;
		if (player->movementState == MOVESTATE_SKATE && player->currentAnimation == 7 && player->boostTimer > 0 && frame < 0x1C && g_ribbonFrameFlags[i][frame] != 0 && this->counts[i] < 0x78) {
			CollisionPlane * plane = &player->groundPlane;
			for (UINT k = this->counts[i]; k > 0; k--) {
				this->segments[i][k].a = this->segments[i][k - 1].a;
				this->segments[i][k].b = this->segments[i][k - 1].b;
				this->alphas[i][k][0] = this->alphas[i][k - 1][0];
				this->alphas[i][k][1] = this->alphas[i][k - 1][1];
			}
			D3DVECTOR projected;
			DistanceToPlane((float *)&projected, (float *)&this->current[i][0], (float *)plane);
			this->segments[i][0].a.x = plane->normal.x * 0.5f + projected.x;
			this->segments[i][0].a.y = plane->normal.y * 0.5f + projected.y;
			this->segments[i][0].a.z = plane->normal.z * 0.5f + projected.z;
			DistanceToPlane((float *)&projected, (float *)&this->current[i][1], (float *)plane);
			this->segments[i][0].b.x = plane->normal.x * 0.5f + projected.x;
			this->segments[i][0].b.y = plane->normal.y * 0.5f + projected.y;
			this->segments[i][0].b.z = plane->normal.z * 0.5f + projected.z;
			if (effects != NULL && this->counts[i] > 1) {
				if (this->handles[i][0] < 0) {
					this->handles[i][0] = effects->CreateEffect(eEFFECT_SKATERIBBON, &this->segments[i][0].a, NULL);
				} else {
					D3DVECTOR dirA;
					dirA.x = this->segments[i][1].a.x - this->segments[i][0].a.x;
					dirA.y = this->segments[i][1].a.y - this->segments[i][0].a.y;
					dirA.z = this->segments[i][1].a.z - this->segments[i][0].a.z;
					effects->SetPosition(this->handles[i][0], &this->segments[i][0].a);
					effects->SetDirection(this->handles[i][0], &dirA);
				}
				if (this->handles[i][1] < 0) {
					this->handles[i][1] = effects->CreateEffect(eEFFECT_SKATERIBBON, &this->segments[i][0].b, NULL);
				} else {
					D3DVECTOR dirB;
					dirB.x = this->segments[i][1].b.x - this->segments[i][0].b.x;
					dirB.y = this->segments[i][1].b.y - this->segments[i][0].b.y;
					dirB.z = this->segments[i][1].b.z - this->segments[i][0].b.z;
					effects->SetPosition(this->handles[i][1], &this->segments[i][0].b);
					effects->SetDirection(this->handles[i][1], &dirB);
				}
			}
			UINT n = this->counts[i];
			if (n > 0) {
				this->alphas[i][0][1] = 0x80;
				this->alphas[i][0][0] = 0x80;
			} else {
				this->alphas[i][0][1] = 0;
				this->alphas[i][0][0] = 0;
			}
			this->counts[i] = n + 1;
		} else {
			if (effects != NULL) {
				if (this->handles[i][0] >= 0) {
					effects->StopEmission(this->handles[i][0]);
				}
				if (this->handles[i][1] >= 0) {
					effects->StopEmission(this->handles[i][1]);
				}
				this->handles[i][0] = -1;
				this->handles[i][1] = -1;
			}
			if (this->counts[i] > 1) {
				new CFadingRibbon(this, eACTID_NOTINDEXED, eACTFLAG_NONE, this, i);
			}
			this->counts[i] = 0;
		}
	}
}

// Address: 0x000964B0
// Status: matching
CSkateRibbon::~CSkateRibbon() {
	for (UINT i = 0; i < 2; i++) {
		while (this->buffers[i]->Release() != 0) {
		}
	}
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 2; i++) {
			for (int j = 0; j < 2; j++) {
				if (this->handles[i][j] >= 0) {
					effects->StopEmission(this->handles[i][j]);
				}
			}
		}
	}
}

// Draws each side as a strip of its samples, without texture and lighting.
// Address: 0x00096560
// Status: matching
void CSkateRibbon::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_AFTERSORTED1) {
		void * data;
		for (UINT i = 0; i < 2; i++) {
			if (this->counts[i] > 1) {
				this->buffers[i]->LockVertices((BYTE * *)&data, 0);
				for (UINT k = 0; k < this->counts[i]; k++) {
					((RibbonVertex *)data)[k * 2].position.x = this->segments[i][k].a.x;
					((RibbonVertex *)data)[k * 2].position.y = this->segments[i][k].a.y;
					((RibbonVertex *)data)[k * 2].position.z = this->segments[i][k].a.z;
					((RibbonVertex *)data)[k * 2].colour = this->alphas[i][k][0] << 24;
					((RibbonVertex *)data)[k * 2].u = (float)k;
					((RibbonVertex *)data)[k * 2].v = 0.0f;
					((RibbonVertex *)data)[k * 2 + 1].position.x = this->segments[i][k].b.x;
					((RibbonVertex *)data)[k * 2 + 1].position.y = this->segments[i][k].b.y;
					((RibbonVertex *)data)[k * 2 + 1].position.z = this->segments[i][k].b.z;
					((RibbonVertex *)data)[k * 2 + 1].colour = this->alphas[i][k][1] << 24;
					((RibbonVertex *)data)[k * 2 + 1].u = (float)k;
					((RibbonVertex *)data)[k * 2 + 1].v = 1.0f;
				}
				this->buffers[i]->UnlockVertices();
			}
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
		if (g_lighting != 0) {
			g_lighting = 0;
			g_pMGameGLInterface->setLighting(FALSE);
		}
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		for (UINT i = 0; i < 2; i++) {
			if (this->counts[i] > 1) {
				this->buffers[i]->SelectVertexShader();
				this->buffers[i]->SetStreamSource(0);
				this->buffers[i]->DrawTriangleStrip(this->counts[i] * 2 - 2);
			}
		}
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(TRUE);
		}
	}
}

// Drawn in an event only while the player is in it.
// Address: 0x000967B0
// Status: matching
// Symbol: ?DrawListEvent@CSkateRibbon@@UAEXI@Z
inline void CSkateRibbon::DrawListEvent(unsigned phase) {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->DrawListDefault(phase);
	}
}

// Copies the samples of one side of the ribbon.
// Address: 0x000967E0
// Status: matching
CFadingRibbon::CFadingRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CSkateRibbon * source, int side) : CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED1);
	this->count = source->counts[side];
	for (UINT i = 0; i < this->count; i++) {
		this->segments[i].a = source->segments[side][i].a;
		this->segments[i].b = source->segments[side][i].b;
		this->alphas[i][0] = source->alphas[side][i][0];
		this->alphas[i][1] = source->alphas[side][i][1];
	}
	this->framesLeft = 0x168;
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffer);
}

// CFadingRibbon::`scalar_deleting_destructor', generated with the vtable.
// Address: 0x00097830
// Status: matching

// Releases the vertex buffer (until nothing holds it), then ~CActBase.
// Address: 0x00096920
// Status: matching
CFadingRibbon::~CFadingRibbon() {
	while (this->buffer->Release() != 0) {
	}
}

// Fades out over the last 60 frames, then goes.
// Address: 0x00096980
// Status: matching
// Symbol: ?Exec1Default@CFadingRibbon@@UAEXXZ
inline void CFadingRibbon::Exec1Default() {
	int framesLeft = this->framesLeft;
	if (framesLeft < 0x3C) {
		this->fade = framesLeft * 256 / 0x3C;
	} else {
		this->fade = 0x100;
	}
	this->framesLeft = framesLeft - 1;
	if (this->framesLeft < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000969E0
// Status: matching
CWallrideRibbon::CWallrideRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED1);
	this->counts[0] = 0;
	this->counts[1] = 0;
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffers[0]);
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffers[1]);
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			this->handles[i][j] = -1;
		}
	}
	this->unused_0x1E84[0] = 0;
	this->unused_0x1E84[1] = 0;
}

// CWallrideRibbon::`scalar_deleting_destructor', generated with the vtable.
// Address: 0x00097850
// Status: matching

// As CSkateRibbon's, but on the wall the player rides, with a CFadingWallrideRibbon.
// Address: 0x00097870
// Status: matching
void CWallrideRibbon::Exec1Default() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	for (UINT i = 0; i < 2; i++) {
		for (UINT j = 0; j < 2; j++) {
			this->current[i][j].x = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].x;
			this->current[i][j].y = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].y;
			this->current[i][j].z = player->attachPointsWorld[g_ribbonAttachIndices[i][j]].z;
		}
	}
	for (UINT i = 0; i < 2; i++) {
		if (player->movementState == MOVESTATE_WALLRIDE && this->counts[i] < 0x78) {
			CollisionPlane * plane = &player->surfacePlane;
			for (UINT k = this->counts[i]; k > 0; k--) {
				this->segments[i][k].a = this->segments[i][k - 1].a;
				this->segments[i][k].b = this->segments[i][k - 1].b;
				this->alphas[i][k][0] = this->alphas[i][k - 1][0];
				this->alphas[i][k][1] = this->alphas[i][k - 1][1];
			}
			D3DVECTOR projected;
			DistanceToPlane((float *)&projected, (float *)&this->current[i][0], (float *)plane);
			this->segments[i][0].a.x = plane->normal.x * 0.5f + projected.x;
			this->segments[i][0].a.y = plane->normal.y * 0.5f + projected.y;
			this->segments[i][0].a.z = plane->normal.z * 0.5f + projected.z;
			DistanceToPlane((float *)&projected, (float *)&this->current[i][1], (float *)plane);
			this->segments[i][0].b.x = plane->normal.x * 0.5f + projected.x;
			this->segments[i][0].b.y = plane->normal.y * 0.5f + projected.y;
			this->segments[i][0].b.z = plane->normal.z * 0.5f + projected.z;
			if (effects != NULL && this->counts[i] > 1) {
				if (this->handles[i][0] < 0) {
					this->handles[i][0] = effects->CreateEffect(eEFFECT_WALLRIDERIBBON, &this->segments[i][0].a, NULL);
				} else {
					D3DVECTOR dirA;
					dirA.x = this->segments[i][1].a.x - this->segments[i][0].a.x;
					dirA.y = this->segments[i][1].a.y - this->segments[i][0].a.y;
					dirA.z = this->segments[i][1].a.z - this->segments[i][0].a.z;
					effects->SetPosition(this->handles[i][0], &this->segments[i][0].a);
					effects->SetDirection(this->handles[i][0], &dirA);
				}
				if (this->handles[i][1] < 0) {
					this->handles[i][1] = effects->CreateEffect(eEFFECT_WALLRIDERIBBON, &this->segments[i][0].b, NULL);
				} else {
					D3DVECTOR dirB;
					dirB.x = this->segments[i][1].b.x - this->segments[i][0].b.x;
					dirB.y = this->segments[i][1].b.y - this->segments[i][0].b.y;
					dirB.z = this->segments[i][1].b.z - this->segments[i][0].b.z;
					effects->SetPosition(this->handles[i][1], &this->segments[i][0].b);
					effects->SetDirection(this->handles[i][1], &dirB);
				}
			}
			UINT n = this->counts[i];
			if (n > 0) {
				this->alphas[i][0][1] = 0x80;
				this->alphas[i][0][0] = 0x80;
			} else {
				this->alphas[i][0][1] = 0;
				this->alphas[i][0][0] = 0;
			}
			this->counts[i] = n + 1;
		} else {
			if (effects != NULL) {
				if (this->handles[i][0] >= 0) {
					effects->StopEmission(this->handles[i][0]);
				}
				if (this->handles[i][1] >= 0) {
					effects->StopEmission(this->handles[i][1]);
				}
				this->handles[i][0] = -1;
				this->handles[i][1] = -1;
			}
			if (this->counts[i] > 1) {
				new CFadingWallrideRibbon(this, eACTID_NOTINDEXED, eACTFLAG_NONE, this, i);
			}
			this->counts[i] = 0;
		}
	}
}

// Address: 0x00096AB0
// Status: matching
CWallrideRibbon::~CWallrideRibbon() {
	for (UINT i = 0; i < 2; i++) {
		while (this->buffers[i]->Release() != 0) {
		}
	}
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 2; i++) {
			for (int j = 0; j < 2; j++) {
				if (this->handles[i][j] >= 0) {
					effects->StopEmission(this->handles[i][j]);
				}
			}
		}
	}
}

// As CSkateRibbon's.
// Address: 0x00096B60
// Status: matching
void CWallrideRibbon::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_AFTERSORTED1) {
		void * data;
		for (UINT i = 0; i < 2; i++) {
			if (this->counts[i] > 1) {
				this->buffers[i]->LockVertices((BYTE * *)&data, 0);
				for (UINT k = 0; k < this->counts[i]; k++) {
					((RibbonVertex *)data)[k * 2].position.x = this->segments[i][k].a.x;
					((RibbonVertex *)data)[k * 2].position.y = this->segments[i][k].a.y;
					((RibbonVertex *)data)[k * 2].position.z = this->segments[i][k].a.z;
					((RibbonVertex *)data)[k * 2].colour = this->alphas[i][k][0] << 24;
					((RibbonVertex *)data)[k * 2].u = (float)k;
					((RibbonVertex *)data)[k * 2].v = 0.0f;
					((RibbonVertex *)data)[k * 2 + 1].position.x = this->segments[i][k].b.x;
					((RibbonVertex *)data)[k * 2 + 1].position.y = this->segments[i][k].b.y;
					((RibbonVertex *)data)[k * 2 + 1].position.z = this->segments[i][k].b.z;
					((RibbonVertex *)data)[k * 2 + 1].colour = this->alphas[i][k][1] << 24;
					((RibbonVertex *)data)[k * 2 + 1].u = (float)k;
					((RibbonVertex *)data)[k * 2 + 1].v = 1.0f;
				}
				this->buffers[i]->UnlockVertices();
			}
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
		if (g_lighting != 0) {
			g_lighting = 0;
			g_pMGameGLInterface->setLighting(FALSE);
		}
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		g_pMGameGLInterface->setMaterial(7);
		for (UINT i = 0; i < 2; i++) {
			if (this->counts[i] > 1) {
				this->buffers[i]->SelectVertexShader();
				this->buffers[i]->SetStreamSource(0);
				this->buffers[i]->DrawTriangleStrip(this->counts[i] * 2 - 2);
			}
		}
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(TRUE);
		}
	}
}

// Copies the samples of one side of the ribbon.
// Address: 0x00096DC0
// Status: matching
CFadingWallrideRibbon::CFadingWallrideRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CWallrideRibbon * source, int side) : CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED1);
	this->count = source->counts[side];
	for (UINT i = 0; i < this->count; i++) {
		this->segments[i].a = source->segments[side][i].a;
		this->segments[i].b = source->segments[side][i].b;
		this->alphas[i][0] = source->alphas[side][i][0];
		this->alphas[i][1] = source->alphas[side][i][1];
	}
	this->framesLeft = 0x168;
	g_pMGameGLInterface->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0xF0, 0, 0, (CVertexBuffer **)&this->buffer);
}

// CFadingWallrideRibbon::`scalar_deleting_destructor', generated with the vtable.
// Address: 0x00097C70
// Status: matching

// Releases the vertex buffer (until nothing holds it), then ~CActBase.
// Address: 0x00096F00
// Status: matching
CFadingWallrideRibbon::~CFadingWallrideRibbon() {
	while (this->buffer->Release() != 0) {
	}
}

// Address: 0x00096F60
// Status: matching
// Symbol: ?Exec1Event@CPlayerEffects@@UAEXXZ
// Runs in an event only while the player is in it.
inline void CPlayerEffects::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

void CFadingRibbon::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

inline void CFadingRibbon::DrawListEvent(unsigned phase) {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->DrawListDefault(phase);
	}
}

// As CSkateRibbon's, with the alpha of each point scaled by the fade.
// Address: 0x00096F80
// Status: matching
// Symbol: ?DrawListDefault@CFadingRibbon@@UAEXI@Z
inline void CFadingRibbon::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_AFTERSORTED1) {
		void * data;
		if (this->count > 1) {
			this->buffer->LockVertices((BYTE * *)&data, 0);
			for (UINT k = 0; k < this->count; k++) {
				((RibbonVertex *)data)[k * 2].position.x = this->segments[k].a.x;
				((RibbonVertex *)data)[k * 2].position.y = this->segments[k].a.y;
				((RibbonVertex *)data)[k * 2].position.z = this->segments[k].a.z;
				((RibbonVertex *)data)[k * 2].colour = ((this->alphas[k][0] * this->fade) >> 8) << 24;
				((RibbonVertex *)data)[k * 2].u = (float)k;
				((RibbonVertex *)data)[k * 2].v = 0.0f;
				((RibbonVertex *)data)[k * 2 + 1].position.x = this->segments[k].b.x;
				((RibbonVertex *)data)[k * 2 + 1].position.y = this->segments[k].b.y;
				((RibbonVertex *)data)[k * 2 + 1].position.z = this->segments[k].b.z;
				((RibbonVertex *)data)[k * 2 + 1].colour = ((this->alphas[k][1] * this->fade) >> 8) << 24;
				((RibbonVertex *)data)[k * 2 + 1].u = (float)k;
				((RibbonVertex *)data)[k * 2 + 1].v = 1.0f;
			}
			this->buffer->UnlockVertices();
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
		if (g_lighting != 0) {
			g_lighting = 0;
			g_pMGameGLInterface->setLighting(FALSE);
		}
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		this->buffer->SelectVertexShader();
		this->buffer->SetStreamSource(0);
		this->buffer->DrawTriangleStrip(this->count * 2 - 2);
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(TRUE);
		}
	}
}

void CWallrideRibbon::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

void CSkateRibbon::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

void CFadingWallrideRibbon::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

inline void CWallrideRibbon::DrawListEvent(unsigned phase) {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->DrawListDefault(phase);
	}
}

inline void CFadingWallrideRibbon::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_AFTERSORTED1) {
		void * data;
		if (this->count > 1) {
			this->buffer->LockVertices((BYTE * *)&data, 0);
			for (UINT k = 0; k < this->count; k++) {
				((RibbonVertex *)data)[k * 2].position.x = this->segments[k].a.x;
				((RibbonVertex *)data)[k * 2].position.y = this->segments[k].a.y;
				((RibbonVertex *)data)[k * 2].position.z = this->segments[k].a.z;
				((RibbonVertex *)data)[k * 2].colour = ((this->alphas[k][0] * this->fade) >> 8) << 24;
				((RibbonVertex *)data)[k * 2].u = (float)k;
				((RibbonVertex *)data)[k * 2].v = 0.0f;
				((RibbonVertex *)data)[k * 2 + 1].position.x = this->segments[k].b.x;
				((RibbonVertex *)data)[k * 2 + 1].position.y = this->segments[k].b.y;
				((RibbonVertex *)data)[k * 2 + 1].position.z = this->segments[k].b.z;
				((RibbonVertex *)data)[k * 2 + 1].colour = ((this->alphas[k][1] * this->fade) >> 8) << 24;
				((RibbonVertex *)data)[k * 2 + 1].u = (float)k;
				((RibbonVertex *)data)[k * 2 + 1].v = 1.0f;
			}
			this->buffer->UnlockVertices();
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
		if (g_lighting != 0) {
			g_lighting = 0;
			g_pMGameGLInterface->setLighting(FALSE);
		}
		g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
		g_pMGameGLInterface->SetVertexShader(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x18);
		this->buffer->SelectVertexShader();
		this->buffer->SetStreamSource(0);
		this->buffer->DrawTriangleStrip(this->count * 2 - 2);
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(TRUE);
		}
	}
}

inline void CFadingWallrideRibbon::DrawListEvent(unsigned phase) {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->DrawListDefault(phase);
	}
}

// Address: 0x00097190
// Status: matching
CAttachedEffect::CAttachedEffect(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int type, int point) : CActBase(lpParent, ActID, Flags) {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	CPlayer * player = (CPlayer *)this->getParentAction();
	this->type = type;
	if (player != NULL && effects != NULL) {
		this->point = point;
		if (type == eEFFECT_SHOTHITPLAYER) {
			this->handle = effects->CreateEffect(eEFFECT_SHOTHITPLAYER, &player->attachPointsWorld[point], &player->upDirection);
		} else {
			this->handle = effects->CreateEffect(type, &player->attachPointsWorld[point], NULL);
		}
	}
}

// CAttachedEffect::`scalar_deleting_destructor', generated with the vtable.
// Address: 0x00097C90
// Status: matching

// Address: 0x00097250
// Status: matching
CAttachedEffect::~CAttachedEffect() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL && this->handle >= 0) {
		effects->StopEmission(this->handle);
	}
}

// Address: 0x000972C0
// Status: matching
void CAttachedEffect::Exec0Default() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player != NULL && effects != NULL) {
		if (effects->IsOver(this->handle) == 1) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		} else {
			effects->SetPosition(this->handle, &player->attachPointsWorld[this->point]);
			if (this->type == eEFFECT_SHOTHITPLAYER) {
				effects->SetDirection(this->handle, &player->upDirection);
			}
		}
	}
}

void CWindEffect::Exec1Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec1Default();
	}
}

// Address: 0x00097350
// Status: matching
// Symbol: ?Exec0Event@CAttachedEffect@@UAEXXZ
inline void CAttachedEffect::Exec0Event() {
	CPlayer * player = (CPlayer *)this->getParentAction();
	if (player->movementState == MOVESTATE_EVENT) {
		this->Exec0Default();
	}
}

// Address: 0x0020E41C
int g_ribbonAttachIndices[2][2] = { { 8, 7 }, { 9, 0xa } };

// Address: 0x0020E42C
BYTE g_ribbonFrameFlags[2][0x1C] = { { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } };

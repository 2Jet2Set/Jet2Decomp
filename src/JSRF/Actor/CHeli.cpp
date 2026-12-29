/* JSRF Decompilation: JSRF/Actor/CHeli.cpp
CHeli, a helicopter that flies a list of points and aims at the player.
*/

#include <string.h>
#include "CHeli.hpp"
#include "../Core/KeyframeAnimation.hpp"


// Address: 0x00217BB0
static TagMarkSource g_heliTagMark = {
	{ {
		{ -62.219994f, -78.71531f, -133.3645f },
		{ 62.219994f, -78.71531f, -133.3645f },
		{ 62.219994f, -78.71531f, 84.022316f },
		{ -62.219994f, -78.71531f, 84.022316f },
		{ 62.219994f, -78.71531f, -133.3645f },
		{ -62.219994f, 65.22452f, -133.3645f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 28.0260086f, 0.0f },
	{ 0.0f, -2.268591f, 0.0f }
};

// Address: 0x00217C58
static TagData g_heliTag = {
	{ {
		{ -62.219994f, -78.71531f, -133.3645f },
		{ 62.219994f, -78.71531f, -133.3645f },
		{ 62.219994f, -78.71531f, 84.022316f },
		{ -62.219994f, -78.71531f, 84.022316f },
		{ 62.219994f, -78.71531f, -133.3645f },
		{ -62.219994f, 65.22452f, -133.3645f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 28.0260086f, 0.0f },
	&g_heliTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// Address: 0x00217D10
static PointWalkParams g_heliParams = {
	0.027777778f, 0.027777778f, 0.027777778f, 300.0f, 700.0f, 1000.0f, 30.0f, 0x16C, 1.3333334f, 5, 250.0f
};

// Address: 0x00217D3C
static HeliRecord g_heliRecord = {
	0x6B, 1, 250.0f, 10, 6, 1, 30, 0x5A, 0
};

// Address: 0x00217D60
static ColliderSpherePart g_heliColliderParts[3] = {
	{ { { 0.0f, 0.0f, -30.0f }, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_HELI },
	{ { { 0.0f, 0.0f, 0.0f }, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_HELI },
	{ { { 0.0f, 0.0f, 30.0f }, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_HELI }
};
// Address: 0x00217DCC
static ColliderSphere g_heliCollider = { g_heliColliderParts, 3, { { 0.0f, 8.0f, 0.0f }, 11.0f } };

// From where to where a shot flies, on the mesh 3 of the model
// Address: 0x00217DE4
static D3DVECTOR g_heliMuzzleLine[2] = {
	{ 0.0f, 2.0f, -19.6f },
	{ 0.0f, 2.0f, -20.6f }
};

// By STATE_*, then by MODE_*
// Address: 0x00217DFC
HeliState g_heliStates[13] = {
	&CHeli::PlaceAtStart, &CHeli::WaitForPlayer, &CHeli::Patrol, &CHeli::FlyToPoint,
	&CHeli::HoverAtPoint, &CHeli::HoverInPlace, &CHeli::BlowUp, &CHeli::HideAfterBlast,
	&CHeli::Remove, &CHeli::HoldFire, &CHeli::StartAttack, &CHeli::Shoot,
	&CHeli::Rearm
};

// Address: 0x00217E30
static int g_heliEffectIds[2] = { eEFFECT_HELISHOT, eEFFECT_HELISHOT2 };

// Address: 0x000E03A0
// Status: matching
// The sound for an event of the owner, -1 for those it has none for
int __cdecl PlayHeliSound(int event, D3DVECTOR * soundPosition) {
	D3DVECTOR * position = soundPosition;
	int group = g_missionGeometry->GetSoundGroup(eENEMY_HELI);
	int kind;
	switch (event) {
	case eENEMYSOUND_FLY:
		kind = 0;
		break;
	case eENEMYSOUND_HOVER:
		kind = 1;
		break;
	case eENEMYSOUND_GUN:
		kind = 2;
		break;
	case eENEMYSOUND_BLOWUP:
		group = 0x22;
	case eENEMYSOUND_GUNHITS:
		kind = 3;
		break;
	default:
		return -1;
	}
	return g_missionPlayer->RequestSound(group, kind, position);
}

// Address: 0x000E0440
// Status: matching
CHeli::CHeli(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_HELI, 0, 0);
	this->models = file->models;
	CModel ** models = this->models;
	this->animations = file->animations;
	CShadowModel * model = (CShadowModel *)models[2];
	model->shadowLength = 300.0f;
	model->shadowOffset = 3.0f;
	this->state = STATE_PLACE_AT_START;
	this->mode = MODE_HOLD_FIRE;
	this->restFrame = 0;
	this->fireFrame = 0;
	this->viewSphere = this->models[1]->wholeMesh->sphere;
	this->states = (PointWalkerState *)g_heliStates;
	this->blend = NewAnimation(this->animations[0], 1);
	this->collider = g_collisionManager.createColliderSphere(&g_heliCollider);
	this->shape = &g_heliCollider;
	this->sphereQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	if (owner->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_heliTag, -1, -1, TRUE, 0.3f, eTAGTARGET_ENEMY, owner->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
		this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	} else {
		this->tag = -1;
		this->point = -1;
	}
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	this->shotEffects[1] = -1;
	this->shotEffects[0] = -1;
	this->hitSound = -1;
	this->gunSound = -1;
	this->engineSounds[1] = -1;
	this->engineSounds[0] = -1;
}

// Address: 0x000E05E0
// Status: matching
CHeli::~CHeli() {
	if (this->owner->IsSoundHandlePlaying(this->hitSound)) {
		this->owner->StopSoundHandle(&this->hitSound);
	}
	if (this->owner->IsSoundHandlePlaying(this->gunSound)) {
		this->owner->StopSoundHandle(&this->gunSound);
	}
	if (this->owner->IsSoundHandlePlaying(this->engineSounds[1])) {
		this->owner->StopSoundHandle(&this->engineSounds[1]);
	}
	if (this->owner->IsSoundHandlePlaying(this->engineSounds[0])) {
		this->owner->StopSoundHandle(&this->engineSounds[0]);
	}
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->collider != NULL) {
		g_collisionManager.freeCollider(this->collider);
	}
	FreeAnimation(this->blend);
}

// Address: 0x000E0710
// Status: matching
void CHeli::Draw(unsigned phase) {
	UINT flags = this->owner->flags;
	if (flags & FLAG_GONE) {
		return;
	}
	if (!(flags & FLAG_FLIES)) {
		TranslateCoord(&this->owner->position.x);
		RotateCoord(&this->owner->angles.x, 0);
	}
	this->models[0]->Animate(this->blend, 0.0f);
	switch (phase) {
	case eDRAWPHASE_SORTED1: {
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		this->owner->flags &= ~FLAG_OUT_OF_VIEW;
		model->LoadMeshMatrix(0);
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		g_missionGeometry->DrawTagMarker(this->tag);
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->stage1VOffset = this->light;
		model->SetShaderConstants();
		model->DrawAt(model);
		this->models[1]->alphaOverride = model->alphaOverride;
		this->models[1]->DrawAt(model);
		break;
	}
	case eDRAWPHASE_DEPTH1:
		this->models[0]->LoadMeshMatrix(1);
		TransformVertex(&this->viewSphere.x, NULL);
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		this->models[2]->DrawAt(this->models[0]);
		break;
	}
}

// Address: 0x000E08A0
// Status: matching
void CHeli::DrawFreezeCam(unsigned phase) {
	if (this->owner->flags & FLAG_GONE) {
		return;
	}
	TranslateCoord(&this->owner->position.x);
	RotateCoord(&this->owner->angles.x, 0);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: {
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		PointWalkParams * params = this->params;
		this->visibility = g_missionGeometry->GetVisibility(model, &this->viewSphere, params->nearLimit, params->fadeDistance, params->goneDistance);
		// in a variable of its own: in the if it compiles differently
		BOOL shown = this->visibility == eVISIBILITY_NEAR || this->visibility == eVISIBILITY_MIDDLE;
		if (shown) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else if (this->visibility == eVISIBILITY_FADES) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, FALSE);
		} else {
			return;
		}
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->stage1VOffset = this->light;
		model->Draw(0, 0);
		this->models[1]->alphaOverride = model->alphaOverride;
		this->models[1]->DrawAt(model);
		break;
	}
	case eDRAWPHASE_DEPTH1:
		this->models[0]->Animate(this->blend, 0.0f);
		PushMatrix();
		this->models[0]->LoadMeshMatrix(1);
		TransformVertex(&this->viewSphere.x, NULL);
		PopMatrix();
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		this->models[0]->Animate(this->blend, 0.0f);
		this->models[2]->DrawAt(this->models[0]);
		break;
	}
}

void CHeli::HoldFire() {
}

// Address: 0x000E0A20
// Status: matching
// Starts at the end of the animation that leads to its first point; with a single point it hovers there.
void CHeli::PlaceAtStart() {
	this->owner->flags &= ~(eOBJECTFLAG_HIDDEN | eOBJECTFLAG_WAITS);
	this->pointIndex = rint(this->points[0].speed);
	this->nearest = 0;
	if (this->count <= 1) {
		this->state = STATE_HOVER_IN_PLACE;
		this->owner->position = this->points[0].position;
	} else {
		this->state = STATE_HOVER_AT_POINT;
		Motion * animation = this->animations[5 + this->pointIndex * 2];
		AnimPose place;
		SampleBonePose(animation, (float)animation->frames - 1.0f, 0, &place);
		this->owner->position.x = place.translation.x;
		this->owner->position.y = place.translation.y;
		this->owner->position.z = place.translation.z;
		this->owner->angles.y = place.rotation[1];
		this->owner->angles.z = 0;
		this->owner->angles.x = 0;
	}
	this->turnSpeed = 0;
	this->gunPitch = 0;
	this->gunRoll = 0;
	this->gunTilt = 0;
	this->sinceShot = -1.0f;
	this->modeFrames = 0;
	this->pointAnimation = NULL;
	this->animationFrame = 0.0f;
	this->light = g_lightStack.LightValue(&this->owner->position, -1);
}

// Address: 0x000E0B30
// Status: matching
// Flies by the point's animation, then stays where it ends.
void CHeli::FlyToPoint() {
	if (AdvanceMotionFrame(this->pointAnimation, &this->animationFrame, 0.5f, TRUE)) {
		Motion * animation = this->pointAnimation;
		AnimPose place;
		SampleBonePose(animation, (float)animation->frames - 1.0f, 0, &place);
		this->owner->position.x = place.translation.x;
		this->owner->position.y = place.translation.y;
		this->owner->position.z = place.translation.z;
		this->owner->angles.y = place.rotation[1];
		this->owner->angles.z = 0;
		this->owner->angles.x = 0;
		this->pointAnimation = NULL;
		this->owner->flags &= ~FLAG_FLIES;
		this->state = STATE_HOVER_AT_POINT;
	}
}

// Address: 0x000E0BF0
// Status: matching
void CHeli::BlowUp() {
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateCoord(&this->owner->angles.x, 0);
	SpawnFadingModel(eFADINGMODEL_HELI);
	PopMatrix();
	MakeExplosion(NULL, &this->owner->position, eEXPLOSION_LARGE2);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_HELIEXPLOSION, &this->owner->position, NULL);
	}
	this->state = STATE_HIDE_AFTER_BLAST;
	this->counter = 0;
	this->owner->speed = 0.0f;
	g_missionGeometry->ShowDefeatedCount();
}

// Address: 0x000E0C80
// Status: matching
// Hides the model after 5 frames, ends after 120.
void CHeli::HideAfterBlast() {
	this->counter++;
	if (this->counter > 0x78) {
		this->state = STATE_REMOVE;
		return;
	}
	if (!(this->owner->flags & FLAG_GONE) && this->counter > 5) {
		this->owner->flags |= FLAG_GONE;
	}
}

void CHeli::Remove() {
	CActBase * owner = this->owner;
	if (owner != NULL) {
		owner->SetDelete(owner);
		owner->SetDeleteChild(owner->m_lpChild);
	}
	this->owner->flags |= eOBJECTFLAG_BEATEN | eOBJECTFLAG_OVER;
}

// Address: 0x000E0CC0
// Status: matching
void CHeli::StartAttack() {
	this->modeFrames = this->record->firstShotFrames;
	this->mode = MODE_SHOOT;
	this->shotsLeft = this->record->shotCount;
}

// Address: 0x000E0CF0
// Status: matching
// Shoots while the player is in range, until the shots are used up or the tag is painted.
void CHeli::Shoot() {
	D3DVECTOR from;
	D3DVECTOR to;
	D3DVECTOR offset;
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateCoord(&this->owner->angles.x, 0);
	this->models[0]->Animate(this->blend, 0.0f);
	this->models[0]->LoadMeshMatrix(3);
	TransformVertex(&from.x, &g_heliMuzzleLine[0].x);
	TransformVertex(&to.x, &g_heliMuzzleLine[1].x);
	vSub(&to, &from);
	PopMatrix();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (UINT i = 0; i < 2; i++) {
			if (this->shotEffects[i] >= 0) {
				effects->SetPosition(this->shotEffects[i], &from);
			} else {
				this->shotEffects[i] = effects->CreateEffect(g_heliEffectIds[i], &from, NULL);
			}
		}
	}
	if (!(this->owner->flags & FLAG_PAINTED)) {
		vDiff(&offset, &g_missionPlayer->olderPositionCopy, &this->owner->position);
		offset.y = 0.0f;
		if (this->record->playerRange > vNormalizedEx(&offset, &offset)) {
			this->modeFrames--;
			if (this->modeFrames <= 0) {
				this->owner->flags |= FLAG_SHOOTS;
				this->modeFrames = this->record->shotInterval;
				this->sinceShot = 0.0f;
				SpawnShot(NULL, &from, &to, eSHOT_HELI);
				this->shotsLeft--;
				if (this->shotsLeft == 0) {
					this->mode = MODE_REARM;
					this->owner->flags &= ~FLAG_SHOOTS;
					this->modeFrames = this->record->rearmFrames;
				}
			}
		} else {
			this->mode = MODE_REARM;
			this->owner->flags &= ~FLAG_SHOOTS;
			this->modeFrames = this->record->rearmFrames;
		}
	} else {
		this->mode = MODE_REARM;
		this->owner->flags &= ~FLAG_SHOOTS;
		this->modeFrames = 0x7FFFFFFF;
	}
	if (this->owner->IsSoundHandlePlaying(this->gunSound)) {
		this->owner->MoveSoundHandle(this->gunSound, &this->owner->position);
	} else {
		this->gunSound = this->owner->PlayEventSound(eENEMYSOUND_GUN, &this->owner->position);
	}
	if (this->owner->IsSoundHandlePlaying(this->hitSound)) {
		this->owner->MoveSoundHandle(this->hitSound, &g_missionPlayer->playerPosition);
	} else {
		this->hitSound = this->owner->PlayEventSound(eENEMYSOUND_GUNHITS, &g_missionPlayer->playerPosition);
	}
}

// Address: 0x000E0F70
// Status: matching
void CHeli::Rearm() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 2; i++) {
			if (this->shotEffects[i] >= 0) {
				effects->DeleteEffect(this->shotEffects[i]);
				this->shotEffects[i] = -1;
			}
		}
	}
	this->modeFrames--;
	if (this->modeFrames <= 0) {
		this->mode = MODE_HOLD_FIRE;
		this->sinceShot = -1.0f;
	}
	this->owner->StopSoundHandle(&this->gunSound);
	this->owner->StopSoundHandle(&this->hitSound);
}

// Address: 0x000E1000
// Status: matching
// Turns by turnSpeed, which grows to maxTurn and slows down again. TRUE within reachDistance.
BOOL CHeli::TurnTowardPoint(int * angles, float distance, float * direction) {
	if (distance < this->params->reachDistance) {
		return TRUE;
	}
	int target[3];
	g_missionGeometry->TurnTowards(target, (D3DVECTOR *)direction, 0x8000);
	int turnA = g_missionGeometry->AngleDifference(angles[0], target[0]);
	int turnB = g_missionGeometry->AngleDifference(angles[1], target[1]);
	turnA = max(turnA, -turnA);
	turnB = max(turnB, -turnB);
	int turn = max(turnA, turnB);
	if (this->turnSpeed >= turn) {
		this->turnSpeed -= this->params->turnStep;
		if (this->turnSpeed < turn) {
			this->turnSpeed = turn;
		}
	} else {
		int fastest = this->params->maxTurn;
		if (turn > fastest) {
			turn = fastest;
		}
		this->turnSpeed = g_missionGeometry->MoveAngleTowards(this->turnSpeed, turn, this->params->turnStep);
	}
	angles[0] = g_missionGeometry->MoveAngleTowards(angles[0], target[0], this->turnSpeed);
	angles[1] = g_missionGeometry->MoveAngleTowards(angles[1], target[1], this->turnSpeed);
	angles[2] = 0;
	return FALSE;
}

// Address: 0x000E1110
// Status: matching
void CHeli::AimGunAtPlayer() {
	D3DVECTOR place = { 0.0f, -18.0f, -18.0f };
	D3DVECTOR direction;
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateCoord(&this->owner->angles.x, 0);
	TransformVertex(&place.x, &place.x);
	vDiff(&direction, &g_missionPlayer->playerPosition, &place);
	direction.y += 1.0f;
	TransposeMatrix();
	TransformNormal(&direction.x, &direction.x);
	PopMatrix();
	float ground = FSqrt(direction.x * direction.x + direction.z * direction.z);
	int angle = ATan(direction.y, ground);
	this->gunPitch = g_missionGeometry->MoveAngleTowards(this->gunPitch, -angle, 0xB6);
	if (this->gunPitch > 0x2000) {
		// the sum in a variable, else it compiles differently
		int lowered = -0x2000 - ATan(ground, direction.y);
		this->gunTilt = g_missionGeometry->MoveAngleTowards(this->gunTilt, -lowered, 0xB6);
	} else {
		this->gunTilt = g_missionGeometry->MoveAngleTowards(this->gunTilt, 0, 0xB6);
	}
}

// Address: 0x000E1240
// Status: matching
// Whether the other end of the point's animation is nearer to the player than the owner; if so it is the next.
BOOL CHeli::IsPlayerNearOtherEnd() {
	int other = 1 - this->nearest;
	Motion * animation = this->animations[5 + other + this->pointIndex * 2];
	AnimPose place;
	SampleBonePose(animation, (float)animation->frames - 1.0f, 0, &place);
	if (vDist(&place.translation, &g_missionPlayer->playerPosition) < this->owner->playerDistance) {
		this->nearest = other;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x000E12C0
// Status: matching
// Turns to how the point's animation starts; TRUE once it is reached.
BOOL CHeli::TurnToStartHeading() {
	Motion * animation = this->animations[5 + this->nearest + this->pointIndex * 2];
	AnimPose place;
	SampleBonePose(animation, 0.0f, 0, &place);
	this->owner->angles.x = g_missionGeometry->MoveAngleTowards(this->owner->angles.x, place.rotation[0], this->params->maxTurn);
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, place.rotation[1], this->params->maxTurn);
	this->owner->angles.z = g_missionGeometry->MoveAngleTowards(this->owner->angles.z, place.rotation[2], this->params->maxTurn);
	int difference = memcmp(&this->owner->angles.x, place.rotation, 12);
	return difference == 0;
}

// Address: 0x000E1390
// Status: matching
void __cdecl MakeHeli(CMissionObject * owner, MissionRecord * record) {
	CHeli * machine = new CHeli(owner);
	machine->owner = owner;
	machine->params = &g_heliParams;
	machine->record = &g_heliRecord;
	machine->count = record->count;
	machine->points = (WalkPoint *)record->data;
	owner->walker = machine;
	owner->firstMember = NULL;
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | eACTFLAG_SORTED1 | eACTFLAG_SHADOW2);
	owner->playEventSound = PlayHeliSound;
}

// Address: 0x000E1430
// Status: matching
// CHeli::`scalar_deleting_destructor', generated with the vtable.

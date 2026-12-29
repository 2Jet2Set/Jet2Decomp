/* JSRF Decompilation: JSRF/Actor/CHarrier.cpp
Object 0x000DB840-0x000DC9EE: the state machine CHarrier (vtable
0x001CE780, 0x15C bytes) of a mission object that walks a list of points and
turns toward the player, derived from CPointWalker, the sound callback that
its factory 0x000DC3D0 stores in the owner, and the factory.
*/

#include <string.h>
#include "CHarrier.hpp"
#include "../Files/Files.hpp"


extern HarrierState g_harrierStates[12];
extern ColliderSphere g_harrierCollider;
extern TagData g_harrierTag;
extern PointWalkParams g_harrierParams;
extern HarrierRecord g_harrierRecord;
// Address: 0x000DB840
// Status: matching
// The sound for an event of the owner (the callback that MakeHarrier stores in
// it).
int __cdecl PlayHarrierSound(int event, D3DVECTOR * point) {
	D3DVECTOR * position = point;
	int group = g_missionGeometry->GetSoundGroup(7);
	int kind;
	switch (event) {
	case eENEMYSOUND_HOVER:
		kind = 0;
		break;
	case eENEMYSOUND_FLY:
		kind = 1;
		break;
	case eENEMYSOUND_FIRE:
		kind = 2;
		break;
	case eENEMYSOUND_ARMHITS:
		kind = 4;
		break;
	case eENEMYSOUND_BLOWUP:
		group = 0x22;
	case eENEMYSOUND_ARMMOVES:
		kind = 3;
		break;
	default:
		return -1;
	}
	return g_missionPlayer->RequestSound(group, kind, position);
}

// Address: 0x000DB8F0
// Status: matching
CHarrier::CHarrier(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_HARRIER, 0, 0);
	this->models = file->models;
	CShadowModel * model = (CShadowModel *)this->models[1];
	model->shadowLength = 300.0f;
	model->shadowOffset = 3.0f;
	this->state = STATE_PLACE_AT_START;
	this->mode = MODE_HOLD_FIRE;
	this->viewSphere = this->models[0]->wholeMesh->sphere;
	this->states = (PointWalkerState *)g_harrierStates;
	this->collider = g_collisionManager.createColliderSphere(&g_harrierCollider);
	this->shape = &g_harrierCollider;
	this->objectCollision.collision = this->collision = g_collisionManager.MakeObject(file->collisions[0], owner->m_ActID);
	memset(&this->floor, 0, sizeof(this->floor));
	this->floor.mask = eSURFACEMASK_ENEMYFLOORS | eSURFACE_WALL | eSURFACE_WALLRIDE;
	this->sphereQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	if (owner->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_harrierTag, -1, -1, TRUE, 1.0f, 1, owner->m_ActID, -1);
		this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	} else {
		this->tag = -1;
		this->point = -1;
	}
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	for (int i = 0; i < 2; i++) {
		this->effectHandles[i] = -1;
		this->effectHandles[i + 2] = -1;
	}
	this->flySound = -1;
	this->hoverSound = -1;
}

// Address: 0x000DBA90
// Status: matching
CHarrier::~CHarrier() {
	this->owner->StopSoundHandle(&this->flySound);
	this->owner->StopSoundHandle(&this->hoverSound);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 2; i++) {
			if (this->effectHandles[i] >= 0) {
				effects->DeleteEffect(this->effectHandles[i]);
			}
			if (this->effectHandles[i + 2] >= 0) {
				effects->DeleteEffect(this->effectHandles[i + 2]);
			}
		}
	}
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->collision != NULL) {
		g_collisionManager.RemoveObject(this->collision);
	}
	if (this->collider != NULL) {
		g_collisionManager.freeCollider(this->collider);
	}
}

// Address: 0x000DBBA0
// Status: matching
void CHarrier::Draw(unsigned phase) {
	if (this->owner->flags & FLAG_GONE) {
		return;
	}
	TranslateCoord(&this->owner->position.x);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: {
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		RotateY(this->owner->angles.y + 0x8000);
		RotateX(this->owner->angles.x);
		RotateZ(this->owner->angles.z);
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		PointWalkParams * params = this->params;
		this->visibility = g_missionGeometry->GetVisibility(model, &this->viewSphere, params->nearLimit, params->fadeDistance, params->goneDistance);
		// kept in shown: tested in the if itself, the two arms would change places
		BOOL shown = this->visibility == eVISIBILITY_NEAR || this->visibility == eVISIBILITY_MIDDLE;
		if (shown) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else if (this->visibility == eVISIBILITY_FADES) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, FALSE);
		} else {
			this->owner->flags |= FLAG_OUT_OF_VIEW;
			return;
		}
		this->owner->flags &= ~FLAG_OUT_OF_VIEW;
		g_missionGeometry->DrawTagMarker(this->tag);
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->stage1VOffset = this->light;
		model->Draw(0, 0);
		break;
	}
	case eDRAWPHASE_DEPTH1:
		TransformVertex(&this->viewSphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		RotateY(this->owner->angles.y + 0x8000);
		RotateX(this->owner->angles.x);
		RotateZ(this->owner->angles.z);
		this->models[0]->Animate(0, 0);
		this->models[1]->DrawAt(this->models[0]);
		break;
	}
}

// Address: 0x000DBD80
// Status: matching
void CHarrier::DrawFreezeCam(unsigned phase) {
	if (this->owner->flags & FLAG_GONE) {
		return;
	}
	TranslateCoord(&this->owner->position.x);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: {
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		RotateY(this->owner->angles.y + 0x8000);
		RotateX(this->owner->angles.x);
		RotateZ(this->owner->angles.z);
		PointWalkParams * params = this->params;
		this->visibility = g_missionGeometry->GetVisibility(model, &this->viewSphere, params->nearLimit, params->fadeDistance, params->goneDistance);
		BOOL shown = this->visibility == eVISIBILITY_NEAR || this->visibility == eVISIBILITY_MIDDLE;   // in a flag of its own, as in Draw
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
		break;
	}
	case eDRAWPHASE_DEPTH1:
		TransformVertex(&this->viewSphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		RotateY(this->owner->angles.y + 0x8000);
		RotateX(this->owner->angles.x);
		RotateZ(this->owner->angles.z);
		this->models[0]->Animate(0, 0);
		this->models[1]->DrawAt(this->models[0]);
		break;
	}
}

// Address: 0x000DBF00
// Status: matching
// Puts the object on its first point, still, and lets it turn.
void CHarrier::PlaceAtStart() {
	CPointWalker::PlaceAtStart();
	this->nextPlace = 0;
	this->state = STATE_WATCH_PLAYER;
	this->owner->angles.z = 0;
	this->owner->angles.x = 0;
	this->owner->flags &= ~(eOBJECTFLAG_HIDDEN | eOBJECTFLAG_WAITS);
}

// Address: 0x000DBF40
// Status: matching
// Walks toward the current point; stops when the point is reached.
void CHarrier::Patrol() {
	float scaled = this->points[this->index].speed * 10000.0f;
	this->AdjustSpeed(scaled * 4.6296295e-06f);
	if (this->WalkTowardPoint() < this->params->reachDistance) {
		this->state = STATE_WATCH_PLAYER;
		this->owner->speed = 0.0f;
		this->counter = 0;
		this->owner->angles.z = 0;
		this->owner->angles.x = 0;
	}
}

// Address: 0x000DBFA0
// Status: matching
// State 4: turns toward the point; after 180 frames, and once the turn is done, goes on to state 2.
void CHarrier::TurnToPoint() {
	Angles angles = this->owner->angles;
	D3DVECTOR direction;
	vDiff(&direction, &this->points[this->index].position, &this->owner->position);
	this->TurnTowardPoint(&angles.x, this->params->reachDistance, &direction.x);
	if (++this->counter > 0xB4) {
		if (angles.y - this->owner->angles.y == 0) {
			this->state = STATE_PATROL;
		}
	}
	this->owner->angles.y = angles.y;
}

// Address: 0x000DC030
// Status: matching
// State 5: the tag is finished, the harrier explodes.
void CHarrier::BlowUp() {
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	RotateX(this->owner->angles.x);
	RotateZ(this->owner->angles.z);
	SpawnFadingModel(eFADINGMODEL_HARRIER);
	PopMatrix();
	MakeExplosion(NULL, &this->owner->position, eEXPLOSION_LARGE2);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_HARRIEREXPLOSION, &this->owner->position, NULL);
	}
	this->state = STATE_HIDE_AFTER_BLAST;
	this->counter = 0;
	this->owner->speed = 0.0f;
	if (this->hoverSound != 0) {
		this->owner->StopSoundHandle(&this->hoverSound);
	}
	if (this->flySound != 0) {
		this->owner->StopSoundHandle(&this->flySound);
	}
	this->owner->RunCallback(eENEMYSOUND_BLOWUP, &this->owner->position);
	g_missionGeometry->ShowDefeatedCount();
}

// Address: 0x000DC120
// Status: matching
// State 6: waits, then hides the owner.
void CHarrier::HideAfterBlast() {
	this->counter++;
	if (this->counter > 0x78) {
		this->state = STATE_REMOVE;
		return;
	}
	if (!(this->owner->flags & FLAG_GONE) && this->counter > 5) {
		this->owner->flags |= FLAG_GONE;
	}
}

// Address: 0x000DC160
// Status: matching
// State 7: deletes the owner.
void CHarrier::Remove() {
	CActBase * owner = this->owner;
	if (owner != NULL) {
		owner->SetDelete(owner);
		owner->SetDeleteChild(owner->m_lpChild);
	}
	this->owner->flags |= eOBJECTFLAG_BEATEN | eOBJECTFLAG_OVER;
}

// Address: 0x000DC1A0
// Status: matching
// State 9 (mode 1).
void CHarrier::StartAttack() {
	this->owner->flags |= FLAG_SHOOTS;
	this->counter = 0;
	this->mode = MODE_LAUNCH_MISSILE;
}

// Address: 0x000DC1C0
// Status: matching
// State 11 (mode 3).
void CHarrier::Rearm() {
	this->owner->flags &= ~FLAG_SHOOTS;
	this->countdown--;
	if (this->countdown <= 0) {
		this->mode = MODE_HOLD_FIRE;
	}
}

// Address: 0x000DC1F0
// Status: matching
// When the first rider is the player and there is more than one point, turns to the next point (state 4);
// then registers the collision.
void CHarrier::UpdateCollision() {
	ObjectCollisionNode * collision = this->objectCollision.collision;
	int * actId = &collision->riders[0].actId;
	this->owner->flags &= ~FLAG_RIDDEN;
	UINT i = 0;
	// a defect: actId stays on the first rider, so no other is tested
	while (i < this->objectCollision.collision->riderCnt) {
		if (*actId == 0x2C) {
			this->owner->flags |= FLAG_RIDDEN;
			if (this->count > 1) {
				this->state = STATE_TURN_TO_POINT;
				if (this->mode != MODE_HOLD_FIRE) {
					this->mode = MODE_REARM;
				}
			}
			break;
		}
		i++;
	}
	g_collisionManager.PoseObject(this->collision);
	g_collisionManager.registerObjectCollisions((&this->objectCollision));
}

// Address: 0x000DC290
// Status: matching
// Both turns are limited by the member, read back behind its store: the
// first read is the stored value copied to the next scratch register, the
// second a load behind the call.
// Turns the object toward the direction by a limited angle; TRUE when it is
// within the distance of the point.
BOOL CHarrier::TurnTowardPoint(int * angles, float distance, float * direction) {
	if (distance < this->params->reachDistance) {
		return TRUE;
	}
	int target[3];
	g_missionGeometry->TurnTowards(target, (D3DVECTOR *)direction, 0x8000);
	int turn = g_missionGeometry->AngleDifference(angles[1], target[1]);
	turn = max(turn, -turn);
	if (this->turnSpeed < turn) {
		int fastest = this->params->maxTurn;
		if (turn > fastest) {
			turn = fastest;
		}
		this->turnSpeed = g_missionGeometry->MoveAngleTowards(this->turnSpeed, turn, this->params->turnStep);
	} else {
		this->turnSpeed = turn;
	}
	angles[0] = g_missionGeometry->MoveAngleTowards(angles[0], target[0], this->turnSpeed);
	angles[1] = g_missionGeometry->MoveAngleTowards(angles[1], target[1], this->turnSpeed);
	angles[2] = 0;
	return FALSE;
}

// Address: 0x000DC360
// Status: matching
// TRUE when the player is within the height and the range of the attack.
BOOL CHarrier::IsPlayerInAttackRange() {
	D3DVECTOR offset;
	vDiff(&offset, &g_missionPlayer->playerPosition, &this->owner->position);
	if (FAbs(offset.y) <= 40.0f) {
		HarrierRecord * record = this->record;
		if (vNorm(&offset) < record->attackRange) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x000DC3D0
// Status: matching
// Makes the machine for a mission object and hands the owner its sound
// callback.
void __cdecl MakeHarrier(CMissionObject * owner, MissionRecord * record) {
	CHarrier * machine = new CHarrier(owner);
	machine->owner = owner;
	machine->params = &g_harrierParams;
	machine->record = &g_harrierRecord;
	machine->count = record->count;
	machine->points = (WalkPoint *)record->data;
	owner->walker = machine;
	owner->firstMember = NULL;
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | eACTFLAG_SORTED1 | eACTFLAG_SHADOW2);
	owner->callback = PlayHarrierSound;
}

// Address: 0x000DC470
// Status: matching
// CHarrier::`scalar_deleting_destructor', generated with the vtable.

/* JSRF Decompilation: JSRF/Actor/BenzSlots.cpp
Object 0x000D62C0-0x000D7CEA: the sound helper of the owner and the mission
object CBenz (vtable 0x001CE5F0, 0x2E0 bytes) that walks a list of
points and bounces off the stage, derived from CPointWalker.
*/

#include <string.h>
#include "CBenz.hpp"

extern PointWalkerState g_benzStates[];
extern ColliderSphere g_benzCollider;
extern TagData g_benzTag;
extern D3DVECTOR g_benzBoxTops[4];
extern D3DVECTOR g_benzFeet[4];
extern CarWalkParams g_benzParams;
// Address: 0x000D77D0
// Status: matching
void CBenz::UpdatePose() {
	this->UpdateAnimations();
	this->lastYaw = this->owner->angles.y;
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	RotateX(this->owner->angles.x);
	RotateZ(this->owner->angles.z);
	this->QueueFootQueries();
	if (this->tag != -1 && !(this->owner->flags & eOBJECTFLAG_WAITS)) {
		if (this->owner->playerDistance < 100.0f) {
			g_lpTagManager.SetTagActive(this->tag, TRUE);
			g_missionGeometry->RefreshTagPosition(this->tag);
		} else {
			g_lpTagManager.SetTagActive(this->tag, FALSE);
		}
	}
	PopMatrix();
}

// Address: 0x000D7880
// Status: matching
void CBenz::UpdateContacts() {
	this->SettleOnFloor();
	if (!(this->owner->flags & eOBJECTFLAG_BEATEN)) {
		if (g_missionGeometry->UpdateTag(&this->tag, &this->tagOffset, &this->tagFraction)) {
			this->owner->flags |= eOBJECTFLAG_BEATEN;
			this->state = STATE_STOP_TAGGED;
			this->owner->CountDefeated(1);
			this->releasePoint = 1;
		} else {
			AddMapObject(this->owner->kind, &this->owner->position);
		}
		if (this->point != -1) {
			D3DVECTOR place = this->owner->position;
			place.y += 10.0f;
			g_pointRegistry.SetPointPosition(this->point, &place);
		}
		this->lastSpeed = this->owner->speed;
	}
}

// Address: 0x000D7950
// Status: matching
void CBenz::Patrol() {
	CPointWalker::Patrol();
	if (this->owner->IsPlayerInRegion()) {
		if (this->IsPlayerNearRoute(0)) {
			this->state = STATE_CHASE_PLAYER;
		}
	}
	if (this->owner->IsSoundHandlePlaying(this->handle)) {
		this->owner->MoveSoundHandle(this->handle, &this->owner->position);
	} else {
		this->handle = this->owner->RunCallback(eENEMYSOUND_CARENGINE, &this->owner->position);
	}
}

// Address: 0x000D79B0
// Status: matching
void CBenz::ChasePlayer() {
	this->WalkToPlayer();
	if (!this->IsPlayerNearRoute(1) || !this->owner->IsPlayerInRegion()) {
		this->state = STATE_PATROL;
	}
}

/* JSRF Decompilation: JSRF/Actor/ThrownPickup.cpp
CThrownPickup, a pickup that flies off, and the function that throws two of them.
*/

#include <string.h>
#include "ThrownPickup.hpp"
#include "../../MUSASHI/MMath.hpp"

// The original treats PopMatrix as a function that cannot throw (the unwind state
// is not reset before the call at the end of 0x000C6950).
// Layout: stand-in (PopMatrix is declared again with throw() for this file alone, only for the unwind state of one call)
void __fastcall PopMatrix() throw();

// Address: 0x000C6690
// Status: matching
// The pickup itself is a CPickupList of one, made here.
CThrownPickup::CThrownPickup(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * velocity, DWORD type)
	: CActBase(lpParent, ActID, Flags) {
	MissionBinPickupList list;
	MissionBinPickup pickup;
	this->position = *position;
	this->previous = *position;
	this->velocity = *velocity;
	this->state = STATE_FLIES;
	this->settleFrames = 0;
	this->flightFrames = 0;
	this->bounces = 0;
	memset(&this->query, 0, sizeof(this->query));
	list.pickups = &pickup;
	this->query.mask = eSURFACEMASK_ENEMYFLOORS | eSURFACEMASK_ENEMYWALLS;
	this->radius = 4.0f;
	list.count = 1;
	pickup.position = this->previous;
	pickup.type = type;
	this->pickupList = spawnPickupList(this, &list);
}

// Address: 0x000C67A0
// Status: matching
void CThrownPickup::PlaceQueryBox() {
	PushMatrix();
	TranslateCoord(&this->position.x);
	D3DVECTOR up;
	up.x = 0.0f;
	up.y = this->radius;
	up.z = 0.0f;
	TransformVertex(&this->center.x, &up.x);
	g_collisionManager.makeAABB(&this->query.bounds, &this->center, 1, this->radius);
	g_collisionManager.addQuery(&this->query, -1);
	PopMatrix();
}

// Address: 0x000C6820
// Status: matching
// Loses 30% of its speed at each contact, and comes to rest a second after the second one.
void CThrownPickup::Bounce() {
	BOOL touched = FALSE;
	if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
		SegmentHits probe;
		void * record;
		if (g_collisionManager.TraceSphere(&this->query.results, &this->center, this->radius, &probe, eSURFACEMASK_ALL, -1)) {
			int kind = g_collisionManager.NearestContact(&probe, &record);
			if (kind == 0) {
				SegmentStageHit * hit = (SegmentStageHit *)record;
				vProd(&this->velocity, &this->velocity, 0.7f);
				vAddProd(&this->velocity, &hit->normal, vDot(&this->velocity, &hit->normal) * -2.0f);
				vAdd(&this->position, &hit->offset);
			} else {
				SegmentObjectHit * hit = (SegmentObjectHit *)record;
				vProd(&this->velocity, &this->velocity, 0.7f);
				vAddProd(&this->velocity, &hit->normal, vDot(&this->velocity, &hit->normal) * -2.0f);
				vAdd(&this->position, &hit->offset);
			}
			touched = TRUE;
			this->bounces++;
		}
	}
	this->previous = this->position;
	if (!touched) {
		this->velocity.y = this->velocity.y - 1.0f / 18.0f;
	}
	if (this->bounces >= 2) {
		this->settleFrames++;
		if (this->settleFrames > 0x3C) {
			this->state = STATE_LIES;
		}
	}
}

// Address: 0x000C6950
// Status: matching
void __cdecl SpawnPickupPair(D3DVECTOR * position, D3DVECTOR * direction) {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	int angle = ATan(direction->x, direction->z);
	PushIdentityMatrix();
	RotateY(angle);
	D3DVECTOR spawn = *position;
	D3DVECTOR velocity;
	TransformNormal(&velocity.x, &g_pickupRightDirection.x);
	vAddProd(&spawn, &velocity, 10.0f);
	new CThrownPickup(mission, eACTID_NOTINDEXED, eACTFLAG_NONE, &spawn, &velocity, 1);
	spawn = *position;
	TransformNormal(&velocity.x, &g_pickupLeftDirection.x);
	vAddProd(&spawn, &velocity, 10.0f);
	new CThrownPickup(mission, eACTID_NOTINDEXED, eACTFLAG_NONE, &spawn, &velocity, 1);
	PopMatrix();
}

// Address: 0x000C6A90
// Status: matching
// Ends after 1200 frames, or when the pickup is taken.
void CThrownPickup::Exec0Default() {
	CPickupList * list = (CPickupList *)g_lpActMan->GetAction(this->pickupList);
	if (list == NULL) {
		this->state = STATE_ENDS;
	}
	switch (this->state) {
	case STATE_FLIES:
		this->flightFrames++;
		if (this->flightFrames < 0x4B0) {
			list->allocatedPickups->position = this->previous;
			PushMatrix();
			TranslateCoord(&this->previous.x);
			g_collisionManager.TransformSphereCollider(list->allocatedPickups->query.collider, &g_colliderSphereTemplatePickup);
			PopMatrix();
			vSum(&this->position, &this->previous, &this->velocity);
			this->PlaceQueryBox();
		} else {
			this->state = STATE_ENDS;
		}
		break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000C6B50
// Status: matching
void CThrownPickup::Exec1Default() {
	CPickupList * list = (CPickupList *)g_lpActMan->GetAction(this->pickupList);
	if (list != NULL) {
		if (list->allocatedPickups->visible != 0) {
			if (this->state == STATE_FLIES) {
				this->Bounce();
			}
		} else {
			this->state = STATE_ENDS;
		}
	}
}

// Address: 0x00216228
D3DVECTOR g_pickupRightDirection = { 0.4f, 1.0f, 0.0f };

// Address: 0x00216234
D3DVECTOR g_pickupLeftDirection = { -0.4f, 1.0f, 0.0f };

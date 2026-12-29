/* JSRF Decompilation: JSRF/Actor/CFlameJet.cpp
CFlameJet, the flames that CFireKaijin sprays.
*/

#include <string.h>
#include "CFlameJet.hpp"
#include "../Mission/MissionObjectManager.hpp"

// Address: 0x002174CC
static ColliderSpherePart g_effectSphereParts[1] = {
	{ { 0.0f, 0.0f, 0.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_FIRE, eENEMY_FIREKAIJIN }
};
// Address: 0x002174F0
static ColliderSphere g_effectSphere = { g_effectSphereParts, 1, { 0.0f, 0.0f, 0.0f, 3.0f } };

// Address: 0x000DAC90
// Status: matching
CFlameJet::CFlameJet(CActBase * lpParent, eACTID ActID, eACTFLAG Flags)
	: CActBase(lpParent, ActID, Flags) {
	this->state = STATE_EMIT;
	this->flags = 0;
	this->emitFrames = 0;
	this->head = 0;
	this->tail = 0;
	this->toggle = 1;
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_WALL | eSURFACE_STEP | eSURFACE_SLIDE | eSURFACE_WALLRIDE;
	for (int i = 0; i < 0x10; i++) {
		this->spheres[i].collider = g_collisionManager.createColliderSphere(&g_effectSphere);
		this->spheres[i].mask1 = 7;
		this->spheres[i].mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
		this->spheres[i].results = NULL;
	}
}

// Address: 0x000DAD60
// Status: matching
CFlameJet::~CFlameJet() {
	for (int i = 0; i < 0x10; i++) {
		if (this->spheres[i].collider != NULL) {
			g_collisionManager.freeCollider(this->spheres[i].collider);
		}
	}
}

// Address: 0x000DADD0
// Status: matching
// Makes no more flames; the action goes when the last one is over.
void CFlameJet::Stop() {
	if (this->state == STATE_EMIT) {
		this->state = STATE_STOPPED;
	}
}

// Address: 0x000DADE0
// Status: matching
void CFlameJet::SetNextEffect(D3DVECTOR * position, D3DVECTOR * velocity) {
	this->effects[this->head].position = *position;
	this->effects[this->head].velocity = *velocity;
}

// Address: 0x000DAE30
// Status: matching
// Makes a flame every second frame. The next one starts as its copy.
void CFlameJet::EmitEffect() {
	if (this->toggle != 0) {
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL) {
			this->effects[this->head].handle = manager->CreateEffect(eEFFECT_FLAMEJET, &this->effects[this->head].position, &this->effects[this->head].velocity);
		}
		UINT next = this->head + 1;
		if (next >= 0x3C) {
			next = 0;
		}
		this->effects[next] = this->effects[this->head];
		this->head = next;
	}
	this->toggle = this->toggle == 0;
}

// Address: 0x000DAED0
// Status: matching
// Moves the flames and drops the oldest that are over; flag 1 once the newest is over too.
void CFlameJet::UpdateEffects() {
	UINT index = this->tail;
	while (index != this->head) {
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL && manager->IsOver(this->effects[index].handle) == 0) {
			vAddProd(&this->effects[index].position, &this->effects[index].velocity, 2.0f);
			index++;
			if (index >= 0x3C) {
				index = 0;
			}
		} else {
			index++;
			if (index >= 0x3C) {
				index = 0;
			}
			this->tail = index;
		}
	}
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager == NULL || manager->IsOver(this->effects[this->head].handle) != 0) {
		this->flags |= FLAG_EFFECTS_OVER;
	}
}

// Address: 0x000DAF90
// Status: matching
// The spheres of up to 16 flames near the player, and the line from the newest flame to the oldest
void CFlameJet::QueueEffectQueries() {
	UINT used = 0;
	if (this->tail != this->head) {
		UINT index = this->tail;
		do {
			D3DVECTOR * point = &this->effects[index].position;
			if (vDistSquared(&g_missionPlayer->playerPosition, point) < 225.0f) {
				*(D3DVECTOR *)&this->spheres[used].collider->bounds = *point;
				*(D3DVECTOR *)&this->spheres[used].collider->parts->sphere = *point;
				g_collisionManager.addColliderSphereQuery(&this->spheres[used]);
				used++;
				if (used >= 0x10) {
					break;
				}
			}
			index++;
			if (index >= 0x3C) {
				index = 0;
			}
		} while (index != this->head);
	}
	D3DVECTOR ends[2];
	ends[0] = this->effects[this->head].position;
	ends[1] = this->effects[this->tail].position;
	if (vDistSquared(&ends[0], &ends[1]) > 0.0f) {
		g_collisionManager.PointsBounds(&this->query.bounds, ends, 2);
		g_collisionManager.addQuery(&this->query, -1);
		return;
	}
	this->query.results.stageResultCnt = 0;
	this->query.results.objectResultCnt = 0;
}

// Address: 0x000DB0F0
// Status: matching
// Where the line hits first, a CSpreadingFire starts; every hit drops the oldest flame. As two variables, the
// ends of the line are laid out differently.
void CFlameJet::TestJetHit() {
	if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
		D3DVECTOR segment[2];
		SegmentHits probe;
		segment[0] = this->effects[this->head].position;
		segment[1] = this->effects[this->tail].position;
		if (g_collisionManager.TraceSegment(&this->query.results, &segment[0], &segment[1], &probe, eSURFACEMASK_ALL, -1)) {
			if (!(this->flags & FLAG_FIRE_STARTED)) {
				void * hit;
				if (g_collisionManager.NearestContact(&probe, &hit) == 0) {
					this->hit = ((SegmentStageHit *)hit)->point;
				} else {
					this->hit = ((SegmentObjectHit *)hit)->point;
				}
				MakeSpreadingFire(&this->hit, &this->effects[this->tail].velocity);
				this->flags |= FLAG_FIRE_STARTED;
			}
			if (this->tail != this->head) {
				CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (effects != NULL) {
					effects->DeleteEffect(this->effects[this->tail].handle);
				}
				this->tail++;
				if (this->tail >= 60) {
					this->tail = 0;
				}
			}
		}
	}
}

// Address: 0x000DB260
// Status: matching
int __cdecl MakeFlameJet(D3DVECTOR * position, D3DVECTOR * velocity) {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	int id = g_lpActMan->GetFreeActionID(eACTID_EFFECT_MIN, eACTID_EFFECT_MAX);
	if (id >= 0) {
		CFlameJet * action = new CFlameJet(mission, (eACTID)id, eACTFLAG_NONE);
		if (action != NULL) {
			action->SetNextEffect(position, velocity);
		}
		return id;
	}
	return -1;
}

// Address: 0x000DB310
// Status: matching
// CFlameJet::`scalar_deleting_destructor', generated with the vtable.

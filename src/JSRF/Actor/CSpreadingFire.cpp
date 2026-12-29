/* JSRF Decompilation: JSRF/Actor/CSpreadingFire.cpp
CSpreadingFire, a fire that spreads flame by flame from where a CFlameJet hit the stage.
*/

#include <string.h>
#include "CSpreadingFire.hpp"
#include "../Mission/MissionObjectManager.hpp"

// Address: 0x00217480
static ColliderSpherePart g_flameSphereParts[1] = {
	{ { { 0.0f, 10.0f, 0.0f }, 10.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_FIRE, eENEMY_FIREKAIJIN }
};
// Address: 0x002174A4
static ColliderSphere g_flameSphere = { g_flameSphereParts, 1, { { 0.0f, 10.0f, 0.0f }, 10.0f } };

// Address: 0x000DA1E0
// Status: matching
CSpreadingFire::CSpreadingFire(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CActBase(lpParent, ActID, Flags) {
	this->state = STATE_SPREADS;
	this->unused_0x48 = 0;
	this->counter = 0;
	this->head = 0;
	this->tail = 0;
	this->direction = *direction;
	this->direction.y = 0.0f;
	vNormalized(&this->direction, &this->direction);
	memset(this->flames, 0, sizeof(this->flames));
	for (int i = 0; i < 0x3C; i++) {
		this->flames[i].state = Flame::STATE_NEW;
	}
	this->flames[this->head].position = *position;
	D3DVECTOR up;
	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_SPREADINGFIRE, position, &up);
	}
	this->head++;
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_WALL | eSURFACE_STEP | eSURFACE_SLIDE | eSURFACE_WALLRIDE;
	for (int i = 0; i < 0x10; i++) {
		this->spheres[i].collider = g_collisionManager.createColliderSphere(&g_flameSphere);
		this->spheres[i].mask1 = 7;
		this->spheres[i].mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
		this->spheres[i].results = NULL;
	}
	this->handle = g_missionPlayer->RequestSound(eSFXFILE_E_FIRE_K, 0xE, position);
}

// Address: 0x000DA360
// Status: matching
CSpreadingFire::~CSpreadingFire() {
	StopSound(this->handle);
	for (int i = 0; i < 0x10; i++) {
		if (this->spheres[i].collider != NULL) {
			g_collisionManager.freeCollider(this->spheres[i].collider);
		}
	}
}

// Address: 0x000DA3E0
// Status: matching
// The next flame stands where the segment hits something, or at its end.
void CSpreadingFire::AddFlame() {
	void * hit;
	D3DVECTOR point;
	D3DVECTOR normal;
	D3DVECTOR * where;
	SegmentHits probe;
	if ((this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) &&
	    g_collisionManager.TraceSegment(&this->query.results, &this->segmentFrom, &this->segmentTo, &probe, eSURFACEMASK_ALL, -1)) {
		if (g_collisionManager.NearestContact(&probe, &hit) == 0) {
			point = ((SegmentStageHit *)hit)->point;
			normal = ((SegmentStageHit *)hit)->normal;
		} else {
			point = ((SegmentObjectHit *)hit)->point;
			normal = ((SegmentObjectHit *)hit)->normal;
		}
		this->flames[this->head].position = point;
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(eEFFECT_SPREADINGFIRE, &point, &normal);
			where = &point;
		} else {
			where = &point;
		}
	} else {
		where = &this->segmentTo;
		normal.x = 0.0f;
		normal.y = 1.0f;
		normal.z = 0.0f;
		this->flames[this->head].position = *where;
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(eEFFECT_SPREADINGFIRE, where, &normal);
		}
	}
	if (IsSoundPlaying(this->handle)) {
		g_missionPlayer->MoveRequest(this->handle, where);
	} else {
		this->handle = g_missionPlayer->RequestSound(eSFXFILE_E_FIRE_K, 0xE, where);
	}
	this->head++;
	if (this->head >= 0x3C) {
		this->head = 0;
	}
	if (this->head == this->tail) {
		this->flames[this->tail].state = Flame::STATE_NEW;
		this->tail++;
		if (this->tail >= 0x3C) {
			this->tail = 0;
		}
	}
}

// Address: 0x000DA5B0
// Status: matching
// The flame to spread from: the one with the lowest state, the oldest first. When all are used up, those with
// STATE_NEW start again; -1 when none is left, which ends the spreading.
int CSpreadingFire::PickFlame() {
	UINT index;
	int best = -1;
	UINT lowest = Flame::STATE_NEW;
	for (index = this->tail; index != this->head; ) {
		UINT state = this->flames[index].state;
		if (state < lowest) {
			best = index;
			lowest = state;
			index++;
			if (index >= 0x3C) {
				index = 0;
			}
		} else {
			index++;
			if (index >= 0x3C) {
				index = 0;
			}
		}
	}
	if (lowest == Flame::STATE_NEW) {
		for (index = this->tail; index != this->head; ) {
			UINT * slot = &this->flames[index].state;
			if (*slot == Flame::STATE_NEW) {
				*slot = Flame::STATE_READY;
			}
			UINT state = *slot;
			if (state < lowest) {
				best = index;
				lowest = state;
				index++;
				if (index >= 0x3C) {
					index = 0;
				}
			} else {
				index++;
				if (index >= 0x3C) {
					index = 0;
				}
			}
		}
	}
	switch (lowest) {
	default:
		this->state = STATE_BURNS;
		return best;
	case Flame::STATE_SPREAD_ONCE:
		this->flames[best].state = Flame::STATE_SPENT;
		return best;
	case Flame::STATE_READY:
		this->flames[best].state++;
		return best;
	}
}

// Address: 0x000DA670
// Status: matching
void __cdecl MakeSpreadingFire(D3DVECTOR * position, D3DVECTOR * direction) {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	new CSpreadingFire(mission, eACTID_NOTINDEXED, eACTFLAG_NONE, position, direction);
}

// Address: 0x000DA6E0
// Status: matching
// CSpreadingFire::`scalar_deleting_destructor', generated with the vtable.

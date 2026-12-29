/* JSRF Decompilation: JSRF/Menu/CBlastPointList.cpp
CBlastPointList, the action that keeps the places of a mission record that go off, and CBlastPoint, one of
them.
*/

#include "CBlastPointList.hpp"

// The steps of a place, by its state
typedef void (CBlastPoint::*BlastPointState)();
// Address: 0x002174BC
BlastPointState g_blastPointStates[4] = {
	&CBlastPoint::WaitForPlayer, &CBlastPoint::CountDown, &CBlastPoint::Explode, &CBlastPoint::Finish
};

// Address: 0x000DAB10
// Status: matching
CBlastPointList::CBlastPointList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MissionRecord * record)
	: CActBase(lpParent, ActID, Flags) {
	this->first = NULL;
	D3DVECTOR * place = (D3DVECTOR *)record->data;
	CBlastPoint * last;
	for (UINT i = 0; i < (UINT)record->count; i++) {
		CBlastPoint * element = new CBlastPoint(place);
		if (this->first != NULL) {
			last->next = element;
		} else {
			this->first = element;
		}
		place++;
		last = element;
	}
}

// Address: 0x000DA940
// Status: matching
CBlastPointList::~CBlastPointList() {
	CBlastPoint * element = this->first;
	while (element != NULL) {
		CBlastPoint * dying = element;
		element = element->next;
		delete dying;
	}
}

// Address: 0x000DA9B0
// Status: matching
// Runs the places; one that went off sets off those within 30 units; when all
// are done the action ends.
void CBlastPointList::Exec0Default() {
	CBlastPoint * element = this->first;
	int active = 0;
	if (element != NULL) {
		do {
			element->UpdateState();
			if (element->state == CBlastPoint::STATE_EXPLODE) {
				for (CBlastPoint * other = this->first; other != NULL; other = other->next) {
					if (vDist(element->position, other->position) < 30.0f) {
						other->triggered = 1;
					}
				}
			}
			if (element->active == 1) {
				active++;
			}
			element = element->next;
		} while (element != NULL);
		if (active != 0) {
			return;
		}
	}
	this->SetDelete(this);
	this->SetDeleteChild(this->m_lpChild);
}

// Address: 0x000DAA40
// Status: matching
// Measures the distance to the player and runs the state function.
void CBlastPoint::UpdateState() {
	this->distance = vDist(this->position, &g_missionPlayer->playerPosition);
	(this->*g_blastPointStates[this->state])();
}

// Address: 0x000DAA70
// Status: matching
// State 0: waits for the player to come near, or for another place.
void CBlastPoint::WaitForPlayer() {
	if (this->triggered == 1) {
		this->counter = 0xF;
		this->state = STATE_COUNT_DOWN;
		return;
	}
	if (this->distance < 100.0f) {
		this->counter = 0;
		this->state = STATE_COUNT_DOWN;
	}
}

// Address: 0x000DAAB0
// Status: matching
// State 1: counts 60 frames.
void CBlastPoint::CountDown() {
	UINT counter = this->counter;
	if (counter > 0x3C) {
		this->state = STATE_EXPLODE;
		return;
	}
	if (counter == 0) {
		this->counter = 1;
		return;
	}
	this->counter = counter + 1;
}

// Address: 0x000DAAE0
// Status: matching
// State 2: goes off.
void CBlastPoint::Explode() {
	MakeExplosion(NULL, this->position, eEXPLOSION_SMALL);
	this->state = STATE_FINISH;
}

// Address: 0x000DAB00
// Status: matching
// State 3: done.
void CBlastPoint::Finish() {
	this->active = 0;
}

inline CBlastPoint::CBlastPoint(D3DVECTOR * place) {
	this->position = place;
	this->distance = 1000.0f;
	this->counter = 0;
	this->state = STATE_WAIT_FOR_PLAYER;
	this->next = NULL;
	this->active = 1;
	this->triggered = 0;
}

inline CBlastPoint::~CBlastPoint() {
}

// Address: 0x000DABE0
// Status: matching
// CBlastPointList::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000DAC00
// Status: matching
// CBlastPoint::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000DAC20
// Status: matching
void __cdecl MakeBlastPointList(CActBase * parent, MissionRecord * record) {
	new CBlastPointList(parent, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_NONE, record);
}

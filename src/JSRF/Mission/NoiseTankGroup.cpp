/* JSRF Decompilation: JSRF/Mission/NoiseTankGroup.cpp
MakeNoiseTank, and what a tank does while it stands.
*/

#include "CNoiseTank.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x000E7CA0
// Status: matching
// Marks the tank on the map while it stands. Once something has touched its sphere it vanishes and
// the owner's callback runs.
void CNoiseTank::Exec1Default() {
	if (this->state == STATE_LOOP_IDLE) {
		if (this->body.results != NULL) {
			this->state = STATE_VANISH;
			this->owner->PlayEventSound(eENEMYSOUND_BEATEN, &this->position);
		}
		AddMapObject(this->owner->kind, &this->position);
	}
}

// Address: 0x000E7CF0
// Status: matching
// The member's idle state: plays its animation in a loop and, while it is not hidden, keeps it colliding.
void CNoiseTank::LoopIdle() {
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, 0);
	if ((float)this->animation->frames - 1.0f < this->frame) {
		this->frame = 0.0f;
	}
	if (this->flags & eMEMBERFLAG_HIDDEN) {
		this->body.results = NULL;
	} else {
		g_collisionManager.addColliderSphereQuery(&this->body);
	}
}

// Address: 0x000E7D70
// Status: matching
// Makes a tank for each of the records that is not done yet, and the drawer of the group.
void __cdecl MakeNoiseTank(CMissionObject * owner, NoiseTankRecords * record) {
	NoiseTankRecord * entry = record->records;
	CMissionMember * prev = NULL;
	DWORD index = entry->flags / 10;
	for (UINT i = 0; i < record->count; i++, entry++, index++) {
		if (!g_SaveData.GetNoiseTankDone(index)) {
			CNoiseTank * member = new CNoiseTank(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_NONE, entry, index);
			member->AddToOwner(prev, owner, i);
			prev = member;
		}
	}
	owner->playEventSound = PlayNoiseTankSound;
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | eACTFLAG_SORTED2);
	CNoiseTankDrawer * machine = new CNoiseTankDrawer;
	owner->walker = machine;
	machine->owner = owner;
	if (prev == NULL) {
		owner->flags |= eOBJECTFLAG_BEATEN | eOBJECTFLAG_OVER;
	}
}

// Address: 0x000E7EB0
// Symbol: ??1CNoiseTankDrawer@@UAE@XZ
// Status: matching
// CNoiseTankDrawer::~CNoiseTankDrawer

inline void CNoiseTankDrawer::DrawFreezeCam(unsigned phase) {
	this->Draw(phase);
}

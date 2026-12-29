/* JSRF Decompilation: JSRF/Mission/NoiseTankGroup.cpp
CNoiseTank, CNoiseTankDrawer, 0x000E7CA0-0x000E7EB0.
*/

#include "CNoiseTank.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x000E7CA0
// Status: matching
// Slot 2: in state 1, adds the tank's point; once the sphere has touched something, goes to state 2 and
// runs the owner's callback.
void CNoiseTank::Exec1Default() {
	if (this->state == 1) {
		if (this->body.results != NULL) {
			this->state = 2;
			this->owner->RunCallback(0x11, &this->position);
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
	if (this->flags & 0x100) {
		this->body.results = NULL;
	} else {
		g_collisionManager.addColliderSphereQuery(&this->body);
	}
}

// Address: 0x000E7D70
// Status: matching
// The vtable of the machine has the scalar deleting destructor in slot 4, folded into 0x000CD890.
// Makes the machine of the group and a member for each tank of the
// records that is not done, and hands the owner the sound callback.
void __cdecl MakeNoiseTank(CMissionObject * owner, NoiseTankRecords * record) {
	NoiseTankRecord * entry = record->records;
	CMissionMember * prev = NULL;
	DWORD index = entry->flags / 10;
	for (UINT i = 0; i < record->count; i++, entry++, index++) {
		if (!g_SaveData.GetNoiseTankDone(index)) {
			CNoiseTank * member = new CNoiseTank(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)0, entry, index);
			// The original does not test the new member for NULL before it takes the path node.
			member->AddToOwner(prev, owner, i);
			prev = member;
		}
	}
	owner->callback = PlayNoiseTankSound;
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | 0x100);
	CNoiseTankDrawer * machine = new CNoiseTankDrawer;
	owner->walker = machine;
	machine->owner = owner;
	if (prev == NULL) {
		owner->flags |= 0x2020;
	}
}

// Address: 0x000E7EB0
// Symbol: ??1CNoiseTankDrawer@@UAE@XZ
// Status: matching
// The destructor of the machine, which the compiler writes behind the
// factory that makes one. The linker folded the destructors of the classes
// derived from CMissionComponent into it, so it is also
// CPointWalker::~CPointWalker.

// Slot 3 of the machine: folded into the thunk 0x000AEE80 (a jump to slot 2)
inline void CNoiseTankDrawer::DrawFreezeCam(unsigned phase) {
	this->Draw(phase);
}

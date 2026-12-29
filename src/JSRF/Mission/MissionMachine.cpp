/* JSRF Decompilation: JSRF/Mission/MissionMachine.cpp
Object 0x000C3D90-0x000C44FF: the state machines CSquadAttack (vtable
0x001CDDB8) and CChainAttack (vtable 0x001CDDCC) of the mission objects, with
their abstract base CAttackMachine (vtable 0x001CDDA4).
The scalar deleting destructor shared by both vtables (0x000C44F0) calls the
base destructor 0x000C4060.
*/

#include "MissionMachine.hpp"

// Address: 0x000C3D90
// Status: matching
// Runs the state function of the current state.
void CSquadAttack::Exec0() {
	(this->*g_squadAttackStates[this->state])();
}

// Address: 0x000C3DA0
// Status: matching
// State 0: takes the time of the state from the parameters and the first
// node of the path of the owner.
void CSquadAttack::Start() {
	this->state = STATE_WAIT_FOR_CHASE;
	this->counter = this->params->startFrames;
	this->current = this->owner->firstMember;
}

// Address: 0x000C3DC0
// Status: matching
// State 1: when the owner chases the player, stops it if another object of its kind does, else goes to state 2.
void CSquadAttack::WaitForChase() {
	CMissionObject * owner = this->owner;
	UINT flags = owner->flags;
	if (flags & eOBJECTFLAG_CHASES) {
		MissionObjectNode * node = g_missionPlayer->lists[owner->kind];
		CMissionMember * element = owner->firstMember;
		while (node != NULL) {
			CMissionObject * other = node->object;
			if (other != owner && (other->flags & eOBJECTFLAG_CHASES)) {
				owner->flags = flags & ~eOBJECTFLAG_CHASES;
				return;
			}
			node = node->next;
		}
		while (element != NULL && (element->flags & eMEMBERFLAG_INPLACE) == 0) {
			element = element->next;
		}
		this->state = STATE_SEND_NEXT_MEMBER;
		if (element != NULL) {
			if (owner->flags & eOBJECTFLAG_SAMEWAY) {
				this->counter = 1;
			}
		} else {
			this->current = NULL;
			this->counter = 1;
		}
	}
}

// Address: 0x000C3E60
// Status: matching
// State 3: counts frames up to the time in the parameters, then calls back the members that attack and goes to state 4.
void CSquadAttack::RecallMembers() {
	CMissionObject * owner = this->owner;
	CMissionMember * element = owner->firstMember;
	if (owner->flags & eOBJECTFLAG_LEAVES) {
		if (element != NULL) {
			do {
				if (element->flags & eMEMBERFLAG_ATTACKS) {
					element->flags = (element->flags & ~eMEMBERFLAG_ATTACKS) | eMEMBERFLAG_CALLEDBACK;
				}
				element = element->next;
			} while (element != NULL);
		}
		this->state = STATE_WAIT_FOR_RETURN;
		return;
	}
	if (this->counter == 0.0f && element != NULL) {
		while (element != NULL && (element->flags & eMEMBERFLAG_ATTACKS) == 0) {
			element = element->next;
		}
		if (element == NULL) {
			this->state = STATE_START;
			owner->flags &= ~eOBJECTFLAG_CHASES;
			this->owner->flags &= ~eOBJECTFLAG_STAYS;
		}
	}
	this->counter++;
	if (this->counter > this->params->turnFrames) {
		element = this->owner->firstMember;
		if (element != NULL) {
			do {
				if (element->flags & eMEMBERFLAG_ATTACKS) {
					element->flags = (element->flags & ~eMEMBERFLAG_ATTACKS) | eMEMBERFLAG_CALLEDBACK;
				}
				element->flags &= ~eMEMBERFLAG_TOUCHED;
				element = element->next;
			} while (element != NULL);
		}
		this->counter = 0;
		this->state = STATE_WAIT_FOR_RETURN;
	}
}

// Address: 0x000C3F30
// Status: matching
// State 4: waits until all that were called back are in their places or 600 frames have passed, then returns to state 0.
void CSquadAttack::WaitForReturn() {
	int count = this->counter;
	this->counter = count + 1;
	if (count < 600) {
		for (CMissionMember * element = this->owner->firstMember; element != NULL; element = element->next) {
			if (element->flags & eMEMBERFLAG_CALLEDBACK) {
				return;
			}
		}
	}
	this->state = STATE_START;
	this->owner->flags &= ~eOBJECTFLAG_CHASES;
	this->owner->flags &= ~eOBJECTFLAG_STAYS;
	this->owner->flags &= ~4;
}

// Address: 0x000C3F90
// Status: matching
// The point on the curve through the three last positions of the player
// that the first parameter of the node's path selects (a quadratic).
void CSquadAttack::PredictPlayerPosition(D3DVECTOR * out) {
	UINT t = *this->params->hopFrames;
	D3DVECTOR a;
	D3DVECTOR b;
	D3DVECTOR c;
	vDiff(&a, &g_missionPlayer->prevPosition, &g_missionPlayer->olderPosition);
	vDiff(&b, &g_missionPlayer->playerPosition, &g_missionPlayer->prevPosition);
	vDiff(&c, &b, &a);
	out->x = (c.x * (float)t * 0.5f + b.x) * (float)t + g_missionPlayer->playerPosition.x;
	out->y = (c.y * (float)t * 0.5f + b.y) * (float)t + g_missionPlayer->playerPosition.y;
	out->z = (c.z * (float)t * 0.5f + b.z) * (float)t + g_missionPlayer->playerPosition.z;
}

// Address: 0x00216148
SquadAttackState g_squadAttackStates[5] = {
	&CSquadAttack::Start,
	&CSquadAttack::WaitForChase,
	&CSquadAttack::SendNextMember,
	&CSquadAttack::RecallMembers,
	&CSquadAttack::WaitForReturn
};

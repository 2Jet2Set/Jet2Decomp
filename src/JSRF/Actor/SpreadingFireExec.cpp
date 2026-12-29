/* JSRF Decompilation: JSRF/Actor/SpreadingFireExec.cpp
The object after CSpreadingFire: the order the compiler emits CSpreadingFire in ends there.
*/

#include <string.h>
#include "CSpreadingFire.hpp"

// Address: 0x000DA700
// Status: matching
void CSpreadingFire::Exec1Default() {
	if (this->state == STATE_SPREADS) {
		this->AddFlame();
	}
}

// Address: 0x000DA710
// Status: matching
// Queues the colliders of the flames near the player, and while the fire
// spreads picks a flame and tests the segment from it, turned by a random
// angle and 40 units long, against the stage.
void CSpreadingFire::QueueFlameQueries() {
	UINT used = 0;
	if (this->tail != this->head) {
		UINT index = this->tail;
		do {
			D3DVECTOR * point = &this->flames[index].position;
			if (vDistSquared(&g_missionPlayer->playerPosition, point) < 400.0f) {
				this->spheres[used].collider->centre = *point;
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
	if (this->state == STATE_SPREADS) {
		int next = this->PickFlame();
		if (next != -1) {
			D3DVECTOR * from = &this->flames[next].position;
			this->segmentFrom = *from;
			this->segmentTo = *from;
			MGLROTATE rotation;
			rotation.axis[0] = 0.0f;
			rotation.axis[1] = 1.0f;
			rotation.axis[2] = 0.0f;
			rotation.angle = 0;
			rotation.angle = (int)((g_missionPlayer->random->get() - 0.5f) * 10922.0f);
			D3DVECTOR away;
			PushIdentityMatrix();
			Rotate(&rotation);
			TransformNormal(&away.x, &this->direction.x);
			PopMatrix();
			vAddProd(&this->segmentTo, &away, 40.0f);
			this->segmentFrom.y = this->segmentFrom.y + 20.0f;
			this->segmentTo.y = this->segmentTo.y - 20.0f;
			g_collisionManager.PointsBounds(&this->query.bounds, &this->segmentFrom, 2);
			g_collisionManager.addQuery(&this->query, -1);
		}
	}
}

// Address: 0x000DA8D0
// Status: matching
void CSpreadingFire::Exec0Default() {
	switch (this->state) {
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->QueueFlameQueries();
		return;
	case STATE_BURNS:
		this->counter++;
		if (this->counter >= 0x78) {
			this->state = STATE_ENDS;
			this->QueueFlameQueries();
			return;
		}
		break;
	case STATE_SPREADS:
		this->counter++;
		if (this->counter >= 0x78) {
			this->state = STATE_BURNS;
			this->counter = 0;
		}
		break;
	}
	this->QueueFlameQueries();
}

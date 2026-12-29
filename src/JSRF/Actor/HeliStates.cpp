/* JSRF Decompilation: JSRF/Actor/HeliStates.cpp
The object after CHeli: the order the compiler emits CHeli in ends there.
*/

#include <string.h>
#include "CHeli.hpp"
#include "../Core/KeyframeAnimation.hpp"


extern HeliState g_heliStates[13];

// Address: 0x000E1450
// Status: matching
// Runs the state of the mode (the machine starts the attack when the player is
// in front of it), then the animation, the collider, the tag and the sounds.
void CHeli::UpdatePose() {
	if (this->state == STATE_HOVER_AT_POINT && this->mode == MODE_HOLD_FIRE) {
		D3DVECTOR offset;
		vDiff(&offset, &this->owner->position, &g_missionPlayer->playerPosition);
		HeliRecord * record = this->record;
		offset.y = 0.0f;
		if (vNormalizedEx(&offset, &offset) < record->playerRange) {
			D3DVECTOR facing;
			g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &facing.x);
			facing.y = 0.0f;
			vNormalized(&facing, &facing);
			if (vDot(&offset, &facing) > 0.7f) {
				this->mode = MODE_START_ATTACK;
			}
		}
	} else {
		(this->*g_heliStates[9 + this->mode])();
	}
	this->PlayAnimation();
	PushIdentityMatrix();
	if (this->owner->flags & FLAG_FLIES) {
		AnimPose place;
		SampleBonePose(this->blend, 0.0f, 0, &place);
		this->owner->position.x = place.translation.x;
		this->owner->position.y = place.translation.y;
		this->owner->position.z = place.translation.z;
		this->owner->angles = *(Angles *)place.rotation;
	}
	TranslateCoord(&this->owner->position.x);
	RotateCoord(&this->owner->angles.x, 0);
	g_collisionManager.TransformSphereCollider(this->collider, this->shape);
	this->sphereQuery.collider = this->collider;
	g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
	if (this->tag != -1 && !(this->owner->flags & eOBJECTFLAG_WAITS)) {
		if (this->owner->playerDistance < 200.0f) {
			g_lpTagManager.SetTagActive(this->tag, TRUE);
			g_missionGeometry->RefreshTagPosition(this->tag);
		} else {
			g_lpTagManager.SetTagActive(this->tag, FALSE);
		}
	}
	PopMatrix();
	if (this->state != STATE_FLY_TO_POINT) {
		if (this->owner->IsSoundHandlePlaying(this->engineSounds[1])) {
			this->owner->StopSoundHandle(&this->engineSounds[1]);
		}
		if (!this->owner->IsSoundHandlePlaying(this->engineSounds[0])) {
			this->engineSounds[0] = this->owner->RunCallback(eENEMYSOUND_HOVER, &this->owner->position);
		} else {
			this->owner->MoveSoundHandle(this->engineSounds[0], &this->owner->position);
		}
		return;
	}
	if (this->owner->IsSoundHandlePlaying(this->engineSounds[0])) {
		this->owner->StopSoundHandle(&this->engineSounds[0]);
	}
	if (this->owner->IsSoundHandlePlaying(this->engineSounds[1])) {
		this->owner->MoveSoundHandle(this->engineSounds[1], &this->owner->position);
	} else {
		this->engineSounds[1] = this->owner->RunCallback(eENEMYSOUND_FLY, &this->owner->position);
	}
}

// Address: 0x000E16F0
// Status: matching
// Catches the tag once it is hit, and moves the point of the object.
void CHeli::UpdateContacts() {
	if (!(this->owner->flags & FLAG_PAINTED)) {
		if (g_missionGeometry->UpdateTag(&this->tag, &this->tagOffset, &this->tagFraction)) {
			this->owner->flags |= FLAG_PAINTED;
			this->owner->CountDefeated(1);
			this->releasePoint = 1;
		} else {
			AddMapObject(this->owner->kind, &this->owner->position);
		}
		if (this->point != -1) {
			g_pointRegistry.SetPointPosition(this->point, &this->owner->position);
		}
	}
}

// Address: 0x000E1780
// Status: matching
// State 2: when the object has turned to the start of the animation of the point, it starts it (state 3).
void CHeli::Patrol() {
	if (this->TurnToStartHeading()) {
		this->pointAnimation = this->animations[5 + this->nearest + this->pointIndex * 2];
		this->animationFrame = 0.0f;
		this->owner->flags |= FLAG_FLIES;
		this->state = STATE_FLY_TO_POINT;
	}
}

// Address: 0x000E17D0
// Status: matching
// State 4: turns toward the player; state 2 once the player is out of range and nearer to the other end of the animation of the point.
void CHeli::HoverAtPoint() {
	if (!(this->owner->flags & FLAG_PAINTED)) {
		int angles[3];
		angles[0] = 0;
		angles[1] = this->owner->angles.y;
		angles[2] = 0;
		D3DVECTOR direction;
		vDiff(&direction, &this->owner->position, &g_missionPlayer->playerPosition);
		this->TurnTowardPoint(angles, this->owner->playerDistance, &direction.x);
		this->owner->angles.y = angles[1];
		this->owner->angles.x = g_missionGeometry->MoveAngleTowards(this->owner->angles.x, 0, this->params->turnStep);
		this->owner->angles.z = g_missionGeometry->MoveAngleTowards(this->owner->angles.z, 0, this->params->turnStep);
		this->AimGunAtPlayer();
		if (this->owner->playerDistance > this->record->playerRange && this->IsPlayerNearOtherEnd()) {
			this->state = STATE_PATROL;
			this->counter = 0;
		}
	} else {
		this->state = STATE_BLOW_UP;
	}
}

// Address: 0x000E18D0
// Status: matching
// State 5: turns toward the player.
void CHeli::HoverInPlace() {
	if (!(this->owner->flags & FLAG_PAINTED)) {
		int angles[3];
		angles[0] = 0;
		angles[1] = this->owner->angles.y;
		angles[2] = 0;
		D3DVECTOR direction;
		vDiff(&direction, &this->owner->position, &g_missionPlayer->playerPosition);
		this->TurnTowardPoint(angles, this->owner->playerDistance, &direction.x);
		this->owner->angles.y = angles[1];
		this->owner->angles.x = g_missionGeometry->MoveAngleTowards(this->owner->angles.x, 0, this->params->turnStep);
		this->owner->angles.z = g_missionGeometry->MoveAngleTowards(this->owner->angles.z, 0, this->params->turnStep);
		this->AimGunAtPlayer();
	} else {
		this->state = STATE_BLOW_UP;
	}
}

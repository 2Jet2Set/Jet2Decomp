/* JSRF Decompilation: JSRF/Actor/HayashiAnimations.cpp
The states of CPlayerPoint and the animations of CHayashi, an object of its own.
*/

#include <string.h>
#include "CHayashi.hpp"
#include "../Core/KeyframeAnimation.hpp"


// By ANIMATION_*
// Address: 0x00217AB8
HayashiState g_hayashiAnimations[28] = {
	&CHayashi::PlayStand, &CHayashi::PlayWalk, &CHayashi::PlayNothing, &CHayashi::PlayAim,
	&CHayashi::PlayShoot, &CHayashi::PlayLower, &CHayashi::PlayNotice, &CHayashi::PlayIdle,
	&CHayashi::PlayLookAround, &CHayashi::PlayFlyForwardSoft, &CHayashi::PlayFlyForwardHard, &CHayashi::PlayLandForward,
	&CHayashi::PlayGetUpForward, &CHayashi::PlayFlyBackwardSoft, &CHayashi::PlayFlyBackwardHard, &CHayashi::PlayLandBackward,
	&CHayashi::PlayGetUpBackward, &CHayashi::PlayFlyRight, &CHayashi::PlayLandRight, &CHayashi::PlayFlyLeft,
	&CHayashi::PlayLandLeft, &CHayashi::PlayKnockedBack, &CHayashi::PlayTagged, &CHayashi::HoldLastFrame,
	&CHayashi::PlayFallForward, &CHayashi::PlayFallForwardLanding, &CHayashi::PlayFallBackward, &CHayashi::PlayFallBackwardLanding
};

// What PlayTagged plays for each animation of the file
// Address: 0x00217B28
static int g_hayashiTaggedAnimations[34] = {
	0, 1, 27, 27, 27, 27, 27, 0, 1, 27, 0, 27, 1, 27, 27, 27, 27, 27, 27, 27,
	27, 27, 27, 0, 0, 27, 1, 1, 27, 27, 1, 27, 1, 27
};

// Address: 0x000DF1F0
// Status: matching
void CPlayerPoint::FadeIn() {
	this->scale = this->scale + (1.0f / 30.0f);
	if (this->scale >= 1.0f) {
		this->scale = 1.0f;
		this->state = STATE_MOVE_TO_PLAYER;
	}
}

// Address: 0x000DF220
// Status: matching
// To 13 above the player's position
void CPlayerPoint::MoveToPlayer() {
	D3DVECTOR target = g_missionPlayer->playerPosition;
	target.y = target.y + 13.0f;
	D3DVECTOR step;
	vDiff(&step, &target, &this->position);
	if (vNormalizedEx(&step, &step) > 1.388888836f) {
		vAddProd(&this->position, &step, 1.388888836f);
	} else {
		this->position = target;
		this->state = STATE_STAY_AT_PLAYER;
	}
}

// Address: 0x000DF2C0
// Status: matching
void CPlayerPoint::StayAtPlayer() {
	this->position = g_missionPlayer->playerPosition;
}

// Address: 0x000DF2E0
// Status: matching
void CPlayerPoint::FadeOut() {
	this->scale = this->scale - (1.0f / 30.0f);
	if (this->scale <= 0.0f) {
		this->scale = 0.0f;
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000DF320
// Status: matching
// Restarts when the animation has changed. A quarter of the new pose goes into the one that is drawn.
void CHayashi::UpdateAnimation() {
	if (!(this->owner->flags & eOBJECTFLAG_HIDDEN)) {
		int animation = this->animationState;
		if (animation != this->lastAnimation) {
			this->animPhase = eANIMATIONPHASE_START;
			this->lastAnimation = animation;
			this->frameBlend = 0.0f;
			this->frame = 0.0f;
			this->blend = NULL;
			this->overlay = NULL;
		}
		(this->*g_hayashiAnimations[animation])();
		if (this->blend != NULL) {
			PoseTreeBlend(this->models[0]->meshes, this->pose2, 0, this->animation, this->frame, this->blend, this->frameBlend, this->weightBlend);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->pose2, 0, this->animation, this->frame);
		}
		if (this->overlay != NULL) {
			PoseTreeOverlaid(this->models[0]->meshes, this->pose2, 0, this->pose2, 0, this->overlay, this->frameOverlay);
		}
		PoseTreeBlend(this->models[0]->meshes, this->pose1, 0, this->pose1, 0.0f, this->pose2, 0.0f, 0.25f);
	}
}

// Address: 0x000DF450
// Status: matching
void CHayashi::PlayStand() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		PoseTreeAtTime(this->models[0]->meshes, this->pose3, 0, this->pose1, 0.0f);
		this->animation = this->animations[19];
		this->blendLeft = 0.8f;
		this->weightBlend = 0.8f;
		this->frame = 0.0f;
		this->frameBlend = 0.0f;
		this->blend = this->pose3;
		this->animPhase++;
		return;
	}
	if (this->blendLeft <= 0.0f) {
		this->blend = NULL;
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	} else {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->weightBlend = this->blendLeft;
	}
	// a defect: a move along x or z alone gives 0
	if ((this->owner->position.x - this->previous.x) * (this->owner->position.z - this->previous.z) != 0.0f) {
		this->animationState = ANIMATION_WALK;
	}
}

// Address: 0x000DF570
// Status: matching
// The faster he walks, the more of animation 12 is in it.
void CHayashi::PlayWalk() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		PoseTreeAtTime(this->models[0]->meshes, this->pose3, 0, this->pose1, 0.0f);
		this->animation = this->animations[32];
		AdvanceMotionFrame(this->animation, &this->walkFrame, 0.5f, FALSE);
		this->frame = this->walkFrame;
		this->blendLeft = 0.8f;
		this->weightBlend = 0.8f;
		this->frameBlend = 0.0f;
		this->walkBlend = 0.0f;
		this->blend = this->pose3;
		this->animPhase++;
		return;
	}
	float speed = this->owner->speed;
	if (speed == 0.0f) {
		this->animationState = ANIMATION_STAND;
		return;
	}
	if (this->blendLeft > 0.0f) {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->weightBlend = this->blendLeft;
		this->walkBlend = 0.0f;
		AdvanceMotionFrame(this->animation, &this->walkFrame, 0.35f, FALSE);
		return;
	}
	this->animation = this->animations[32];
	this->blend = this->animations[12];
	this->frameBlend = this->frame = this->walkFrame;
	speed = speed * 1.44f;
	if (speed > 1.0f) {
		speed = 1.0f;
	}
	float difference = speed - this->walkBlend;
	if (FAbs(difference) < 0.1f) {
		this->walkBlend = speed;
	} else {
		if (difference > 0.0f) {
			this->walkBlend = this->walkBlend + 0.1f;
		} else {
			this->walkBlend = this->walkBlend - 0.1f;
		}
	}
	this->weightBlend = this->walkBlend;
	AdvanceMotionFrame(this->animation, &this->walkFrame, (this->weightBlend * 0.3f + 0.7f) * 0.5f, FALSE);
}

// Address: 0x000DF7A0
// Status: matching
void CHayashi::PlayNotice() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[4];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_IDLE;
	}
}

// Address: 0x000DF800
// Status: matching
void CHayashi::PlayIdle() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[19];
		this->frame = 0.0f;
		this->frameOverlay = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		if (g_missionPlayer->random->get() < 0.1f) {
			this->animationState = ANIMATION_LOOK_AROUND;
			return;
		}
		this->frame = 0.0f;
	}
}

// Address: 0x000DF890
// Status: matching
void CHayashi::PlayLookAround() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[20];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_IDLE;
	}
}

// Address: 0x000DF8F0
// Status: matching
void CHayashi::PlayFlyForwardSoft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[24];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DF950
// Status: matching
void CHayashi::PlayFlyForwardHard() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[25];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DF9B0
// Status: matching
void CHayashi::PlayLandForward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[26];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFA10
// Status: matching
void CHayashi::PlayGetUpForward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[7];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_STAND;
	}
}

// Address: 0x000DFA70
// Status: matching
void CHayashi::PlayFlyBackwardSoft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[21];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFAD0
// Status: matching
void CHayashi::PlayFlyBackwardHard() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[22];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFB30
// Status: matching
void CHayashi::PlayLandBackward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[23];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFB90
// Status: matching
void CHayashi::PlayGetUpBackward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[6];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_STAND;
	}
}

// Address: 0x000DFBF0
// Status: matching
void CHayashi::PlayFlyRight() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[28];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFC50
// Status: matching
void CHayashi::PlayLandRight() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[29];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFCB0
// Status: matching
void CHayashi::PlayFlyLeft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[30];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFD10
// Status: matching
void CHayashi::PlayLandLeft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[31];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000DFD70
// Status: matching
void CHayashi::PlayKnockedBack() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[21];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_GET_UP_BACKWARD;
	}
}

// Address: 0x000DFDD0
// Status: matching
// Plays what g_hayashiTaggedAnimations gives for the current animation.
void CHayashi::PlayTagged() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		for (UINT i = 0; i < 0x21; i++) {
			if (this->animation == this->animations[i]) {
				this->animation = this->animations[g_hayashiTaggedAnimations[i]];
				break;
			}
		}
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_HOLD_LAST_FRAME;
	}
}

// Address: 0x000DFE60
// Status: matching
void CHayashi::HoldLastFrame() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->frame = this->animation->frames - 1.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	}
}

// Address: 0x000DFEA0
// Status: matching
// Until FatalFall sets eANIMATIONPHASE_OVER
void CHayashi::PlayFallForward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[10];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animPhase == eANIMATIONPHASE_OVER) {
		this->animationState = ANIMATION_FALL_FORWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000DFF00
// Status: matching
void CHayashi::PlayFallForwardLanding() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[11];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000DFF50
// Status: matching
// Until FatalFall sets eANIMATIONPHASE_OVER
void CHayashi::PlayFallBackward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[8];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animPhase == eANIMATIONPHASE_OVER) {
		this->animationState = ANIMATION_FALL_BACKWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000DFFB0
// Status: matching
void CHayashi::PlayFallBackwardLanding() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[9];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000E0000
// Status: matching
// As the end of PlayWalk, at a steady pace
void CHayashi::UpdateWalk() {
	float speed = this->owner->speed;
	this->animation = this->animations[32];
	this->blend = this->animations[12];
	this->frameBlend = this->frame = this->walkFrame;
	speed = speed * 1.44f;
	if (speed > 1.0f) {
		speed = 1.0f;
	}
	float difference = speed - this->walkBlend;
	if (FAbs(difference) < 0.1f) {
		this->walkBlend = speed;
	} else {
		if (difference > 0.0f) {
			this->walkBlend = this->walkBlend + 0.1f;
		} else {
			this->walkBlend = this->walkBlend - 0.1f;
		}
	}
	this->weightBlend = this->walkBlend;
	AdvanceMotionFrame(this->animations[32], &this->walkFrame, 0.5f, FALSE);
}

// Address: 0x000E00F0
// Status: matching
// Laid over standing or walking
void CHayashi::PlayAim() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->overlay = this->animations[14];
		this->frameOverlay = -1.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	}
	if (this->owner->speed != 0.0f) {
		this->animation = this->animations[32];
		this->blend = this->animations[12];
		this->frame = this->frameBlend = this->walkFrame;
		this->UpdateWalk();
	} else {
		this->animation = this->animations[19];
		this->blend = NULL;
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	}
	AdvanceMotionFrame(this->overlay, &this->frameOverlay, 0.5f, TRUE);
}

// Address: 0x000E01C0
// Status: matching
// As PlayAim; he steps while he turns.
void CHayashi::PlayShoot() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->overlay = this->animations[16];
		this->frameOverlay = -1.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	}
	if (this->owner->speed != 0.0f) {
		this->animation = this->animations[32];
		this->blend = this->animations[12];
		this->frame = this->frameBlend = this->walkFrame;
		this->UpdateWalk();
	} else {
		// a defect: a turn to the other side is negative and counts as none
		if (g_missionGeometry->AngleDifference(this->owner->angles.y, this->angle) < DEG(1)) {
			this->animation = this->animations[19];
		} else {
			this->animation = this->animations[32];
		}
		this->blend = NULL;
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	}
	AdvanceMotionFrame(this->overlay, &this->frameOverlay, 0.5f, TRUE);
}

// Address: 0x000E02C0
// Status: matching
// As PlayAim
void CHayashi::PlayLower() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->overlay = this->animations[18];
		this->frameOverlay = -1.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	}
	if (this->owner->speed != 0.0f) {
		this->animation = this->animations[32];
		this->blend = this->animations[12];
		this->frame = this->frameBlend = this->walkFrame;
		this->UpdateWalk();
	} else {
		this->animation = this->animations[19];
		this->blend = NULL;
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	}
	if (AdvanceMotionFrame(this->overlay, &this->frameOverlay, 0.5f, TRUE)) {
		this->animationState = ANIMATION_WALK;
	}
}

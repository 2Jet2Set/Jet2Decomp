/* JSRF Decompilation: JSRF/Actor/HayashiAnimations.cpp
A separate object: functions of CHayashi call forward into it, and a function never lies below a callee of its own object.
It opens with the four states of CPlayerPoint (0x000DF1F0-0x000DF2E0): they call nothing, so in CHayashi's object
they would come out with its first functions, not behind its last.
*/

#include <string.h>
#include "CHayashi.hpp"
#include "../Core/KeyframeAnimation.hpp"


// The animation functions by animation number (0x00217AB8)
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

// The animations by animation (for the file's 33 first), that animation 22
// takes in the place of each
// Address: 0x00217B28
static int g_hayashiTaggedAnimations[34] = {
	0, 1, 27, 27, 27, 27, 27, 0, 1, 27, 0, 27, 1, 27, 27, 27, 27, 27, 27, 27,
	27, 27, 27, 0, 0, 27, 1, 1, 27, 27, 1, 27, 1, 27
};

// Address: 0x000DF1F0
// Status: matching
// The first state of the object in CPlayerPoint: fades in.
void CPlayerPoint::FadeIn() {
	this->scale = this->scale + (1.0f / 30.0f);
	if (this->scale >= 1.0f) {
		this->scale = 1.0f;
		this->state = 1;
	}
}

// Address: 0x000DF220
// Status: matching
// The second state: the point follows the player (13 above the player's
// place) at 1.3889 per frame and stops there.
void CPlayerPoint::MoveToPlayer() {
	D3DVECTOR target = g_missionPlayer->playerPosition;
	target.y = target.y + 13.0f;
	D3DVECTOR step;
	vDiff(&step, &target, &this->position);
	if (vNormalizedEx(&step, &step) > 1.388888836f) {
		vAddProd(&this->position, &step, 1.388888836f);
	} else {
		this->position = target;
		this->state = 2;
	}
}

// Address: 0x000DF2C0
// Status: matching
// The third state: the point is at the player's place.
void CPlayerPoint::StayAtPlayer() {
	this->position = g_missionPlayer->playerPosition;
}

// Address: 0x000DF2E0
// Status: matching
// The last state: fades out and deletes the object.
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
// Starts the animation state when it changes, runs it, and sets the poses: the
// animation (blended with a second one and an overlay) into pose2, and pose2
// blended into pose1.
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
// Animation 0: stands (animation 19) and fades the blend out; moves on to
// animation 1 when the owner has moved.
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
	if ((this->owner->position.x - this->previous.x) * (this->owner->position.z - this->previous.z) != 0.0f) {
		this->animationState = ANIMATION_WALK;
	}
}

// Address: 0x000DF570
// Status: matching
// Animation 1: walks (animation 32, with animation 12 blended in by the speed); stops when the owner does.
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
// Animation 6: plays the file's animation 4 once, then animation 7.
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
// Animation 7: plays the file's animation 19, then repeats it or, once in ten, goes to animation 8.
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
// Animation 8: plays the file's animation 20 once, then animation 7.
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
// Animation 9: plays the file's animation 24 once, then goes on to the next phase.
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
// Animation 10: plays the file's animation 25 once, then goes on to the next phase.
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
// Animation 11: plays the file's animation 26 once, then goes on to the next phase.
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
// Animation 12: plays the file's animation 7 once, then animation 0.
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
// Animation 13: plays the file's animation 21 once, then goes on to the next phase.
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
// Animation 14: plays the file's animation 22 once, then goes on to the next phase.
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
// Animation 15: plays the file's animation 23 once, then goes on to the next phase.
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
// Animation 16: plays the file's animation 6 once, then animation 0.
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
// Animation 17: plays the file's animation 28 once, then goes on to the next phase.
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
// Animation 18: plays the file's animation 29 once, then goes on to the next phase.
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
// Animation 19: plays the file's animation 30 once, then goes on to the next phase.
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
// Animation 20: plays the file's animation 31 once, then goes on to the next phase.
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
// Animation 21: plays the file's animation 21 once, then animation 16.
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
// Animation 22: looks for the animation in the file and takes the one that
// g_hayashiTaggedAnimations lists for it, then plays it once and goes to animation 23.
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
// Animation 23: holds the last frame of the animation.
void CHayashi::HoldLastFrame() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->frame = this->animation->frames - 1.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	}
}

// Address: 0x000DFEA0
// Status: matching
// Animation 24: plays the file's animation 10, then goes to animation 25 in
// its second phase.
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
// Animation 25: plays the file's animation 11 once.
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
// Animation 26: plays the file's animation 8, then goes to animation 27 in
// its second phase.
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
// Animation 27: plays the file's animation 9 once.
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
// The walk of animations 3 to 5: animation 32 with animation 12 blended in
// by the speed (as in animation 1, the blend set before the frames).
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
// Animation 3: stands (animation 19) or walks, with the overlay 14 on top (the
// blend set before the frames, as in UpdateWalk).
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
// Animation 4: like animation 3 with the overlay 16; when it stands, the
// turn of the owner picks between animation 19 and 32.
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
		if (g_missionGeometry->AngleDifference(this->owner->angles.y, this->angle) < 0xB6) {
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
// Animation 5: like animation 3 with the overlay 18; goes back to state 1
// when the overlay ends.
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

/* JSRF Decompilation: JSRF/Actor/FireKaijinAnimation.cpp
A separate object: functions of CFireKaijin call forward into it, and a function never lies below a callee of its own object.
*/

#include <string.h>
#include "CFireKaijin.hpp"
#include "../Core/KeyframeAnimation.hpp"


// The animation states by state number (0xE0)
// Address: 0x002173C0
static RouteState g_fireKaijinAnimationStates[13] = {
	&CFireKaijin::PlayStand, &CFireKaijin::PlayWalk, &CFireKaijin::PlayRaise, &CFireKaijin::PlaySpray,
	&CFireKaijin::PlayLower, &CFireKaijin::PlayGetUpLeft, &CFireKaijin::PlayGetUpRight, &CFireKaijin::PlayFlyRight,
	&CFireKaijin::PlayLandRight, &CFireKaijin::PlayFlyLeft, &CFireKaijin::PlayLandLeft, &CFireKaijin::PlayTagged,
	&CFireKaijin::HoldLastFrame
};

// The animation (by its index in the file) that PlayTagged changes each one to
// Address: 0x002173F8
static int g_fireKaijinTaggedAnimations[23] = {
	0, 1, 0x11, 0x11, 0x11, 0x11, 0x11, 0, 1, 0x11, 0, 0x11,
	1, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11
};

// Address: 0x000D97D0
// Status: matching
// Starts the animation state when it changes, runs it, and sets the poses: the
// animation (blended with a second one and two overlays) into pose2, and pose2
// blended into pose1.
void CFireKaijin::UpdateAnimation() {
	int state = this->animationState;
	if (state != this->lastAnimationState) {
		this->animationPhase = 0;
		this->lastAnimationState = state;
		this->frame_blend = 0;
		this->frame_animation = 0;
		this->blend = NULL;
		this->overlay1 = NULL;
		this->overlay2 = NULL;
		this->frame_overlay2 = 0;
	}
	(this->*g_fireKaijinAnimationStates[state])();
	if (this->blend != NULL) {
		PoseTreeBlend(this->models[0]->meshes, this->pose2, 0, this->animation, this->frame_animation, this->blend, this->frame_blend, this->weight_blend);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->pose2, 0, this->animation, this->frame_animation);
	}
	if (this->overlay1 != NULL) {
		PoseTreeOverlaid(this->models[0]->meshes, this->pose2, 0, this->pose2, 0, this->overlay1, this->frame_overlay1);
	}
	if (this->overlay2 != NULL) {
		PoseTreeOverlaid(this->models[0]->meshes, this->pose2, 0, this->pose2, 0, this->overlay2, this->frame_overlay2);
	}
	PoseTreeBlend(this->models[0]->meshes, this->pose1, 0, this->pose1, 0.0f, this->pose2, 0.0f, 0.25f);
}

// Address: 0x000D9920
// Status: matching
// The stores follow the member order (animation, blend, then the frames).
// Part of the walking animation: the speed of the owner blends the walk into
// the animation, and the walk frame runs on.
void CFireKaijin::UpdateWalk() {
	float speed = this->owner->speed;
	this->animation = this->file->entries[22];
	this->blend = this->file->entries[6];
	this->frame_blend = this->frame_animation = this->frame_walk;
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
	this->weight_blend = this->walkBlend;
	AdvanceMotionFrame(this->file->entries[22], &this->frame_walk, 0.6f, FALSE);
}

// Address: 0x000D9A10
// Status: matching
// Overlay animation for turning: which way the angle to the owner's heading
// turns (AngleDifference) picks the animation.
void CFireKaijin::SetTurnOverlay() {
	int turn = g_missionGeometry->AngleDifference(this->angle, this->owner->angles.y);
	if (turn != 0) {
		if (turn >= 0) {
			this->overlay1 = this->file->entries[15];
		} else {
			this->overlay1 = this->file->entries[14];
		}
		this->frame_overlay1 = this->frame_walk;
		AdvanceMotionFrame(this->overlay1, &this->frame_walk, 0.5f, FALSE);
		return;
	}
	this->overlay1 = NULL;
}

// Address: 0x000D9A90
// Status: matching
// Animation state 0: stands (animation 16) and fades the blend out; moves on
// to state 1 when the owner has moved.
void CFireKaijin::PlayStand() {
	if (this->animationPhase == 0) {
		PoseTreeAtTime(this->models[0]->meshes, (Motion *)this->pose3, 0, (Motion *)this->pose1, 0.0f);
		this->animation = this->file->entries[16];
		this->blendLeft = 0.8f;
		this->weight_blend = 0.8f;
		this->frame_animation = 0;
		this->frame_blend = 0;
		this->blend = (Motion *)this->pose3;
		this->animationPhase++;
		return;
	}
	if (this->blendLeft <= 0.0f) {
		this->blend = NULL;
		AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, FALSE);
	} else {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->weight_blend = this->blendLeft;
	}
	if ((this->owner->position.x - this->lastOwnerPosition.x) * (this->owner->position.z - this->lastOwnerPosition.z) != 0.0f) {
		this->animationState = 1;
	}
}

// Address: 0x000D9BA0
// Status: matching
// Animation state 1: the walk (animation 22), blended in from the pose that
// the previous state left; back to state 0 when the owner stops.
void CFireKaijin::PlayWalk() {
	if (this->animationPhase == 0) {
		PoseTreeAtTime(this->models[0]->meshes, (Motion *)this->pose3, 0, (Motion *)this->pose1, 0.0f);
		this->animation = this->file->entries[22];
		AdvanceMotionFrame(this->animation, &this->frame_walk, 0.5f, FALSE);
		this->frame_animation = this->frame_walk;
		this->blendLeft = 0.8f;
		this->weight_blend = 0.8f;
		this->frame_blend = 0;
		this->walkBlend = 0;
		this->blend = (Motion *)this->pose3;
		this->animationPhase++;
		return;
	}
	if (this->owner->speed == 0.0f) {
		this->animationState = 0;
		return;
	}
	if (this->blendLeft > 0.0f) {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->weight_blend = this->blendLeft;
		this->walkBlend = 0;
		AdvanceMotionFrame(this->animation, &this->frame_walk, 0.35f, FALSE);
		return;
	}
	this->UpdateWalk();
}

// Address: 0x000D9CD0
// Status: matching
// Animation state 2 (animation 7, plays once and then holds); the pitch of the aim (0x54) adds an overlay (10 when it is negative, 13 when it is positive).
void CFireKaijin::PlayRaise() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[7];
		this->frame_animation = 0;
		this->frame_walk = 0;
		this->animationPhase = 1;
		int pitch = this->aimPitch;
		if (pitch < 0) {
			this->overlay2 = this->file->entries[10];
			pitch = -pitch;
			float pitchFrame = (float)pitch * 0.00012207031f;
			this->frame_overlay2 = pitchFrame;
			if (pitchFrame > 1.0f) {
				this->frame_overlay2 = 1.0f;
			}
		} else if (pitch > 0) {
			this->overlay2 = this->file->entries[13];
			float pitchFrame = (float)pitch * 6.1035156e-05f;
			this->frame_overlay2 = pitchFrame;
			if (pitchFrame > 1.0f) {
				this->frame_overlay2 = 1.0f;
			}
		}
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
	this->SetTurnOverlay();
}

// Address: 0x000D9DA0
// Status: matching
// Animation state 3, as state 2 with animation 8 that plays on.
void CFireKaijin::PlaySpray() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[8];
		this->frame_animation = 0;
		this->frame_walk = 0;
		this->animationPhase = 1;
		int pitch = this->aimPitch;
		if (pitch < 0) {
			this->overlay2 = this->file->entries[10];
			pitch = -pitch;
			float pitchFrame = (float)pitch * 0.00012207031f;
			this->frame_overlay2 = pitchFrame;
			if (pitchFrame > 1.0f) {
				this->frame_overlay2 = 1.0f;
			}
		} else if (pitch > 0) {
			this->overlay2 = this->file->entries[13];
			float pitchFrame = (float)pitch * 6.1035156e-05f;
			this->frame_overlay2 = pitchFrame;
			if (pitchFrame > 1.0f) {
				this->frame_overlay2 = 1.0f;
			}
		}
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, FALSE);
	this->SetTurnOverlay();
}

// Address: 0x000D9E60
// Status: matching
// Animation state 4 (animation 9, plays once).
void CFireKaijin::PlayLower() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[9];
		this->frame_animation = 0;
		this->frame_walk = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
	this->SetTurnOverlay();
}

// Address: 0x000D9ED0
// Status: matching
// Animation state 5 (animation 5, plays once and returns to state 0).
void CFireKaijin::PlayGetUpLeft() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[5];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D9F30
// Status: matching
// Animation state 6 (animation 4, plays once and returns to state 0).
void CFireKaijin::PlayGetUpRight() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[4];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D9F90
// Status: matching
// Animation state 7 (animation 18, plays once and holds).
void CFireKaijin::PlayFlyRight() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[18];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D9FF0
// Status: matching
// Animation state 8 (animation 19, plays once and goes on to state 6).
void CFireKaijin::PlayLandRight() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[19];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationState = 6;
	}
}

// Address: 0x000DA050
// Status: matching
// Animation state 9 (animation 20, plays once and holds).
void CFireKaijin::PlayFlyLeft() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[20];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000DA0B0
// Status: matching
// Animation state 10 (animation 21, plays once and goes on to state 5).
void CFireKaijin::PlayLandLeft() {
	if (this->animationPhase == 0) {
		this->animation = this->file->entries[21];
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationState = 5;
	}
}

// Address: 0x000DA110
// Status: matching
// Animation state 11: swaps the animation for the one that g_fireKaijinTaggedAnimations gives
// for it, plays that once and goes on to state 12.
void CFireKaijin::PlayTagged() {
	if (this->animationPhase == 0) {
		for (UINT i = 0; i < 0x17; i++) {
			if (this->animation == this->file->entries[i]) {
				this->animation = this->file->entries[g_fireKaijinTaggedAnimations[i]];
				break;
			}
		}
		this->frame_animation = 0;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame_animation, 0.5f, TRUE)) {
		this->animationState = 12;
	}
}

// Address: 0x000DA1A0
// Status: matching
// Animation state 12 (table only): holds the last frame.
void CFireKaijin::HoldLastFrame() {
	if (this->animationPhase == 0) {
		int frames = this->animation->frames;
		this->animationPhase = 1;
		this->frame_animation = (float)frames - 1.0f;
	}
}

// Address: 0x00217454
DWORD g_animationIndex[11] = {
	0, 0, 0x11, 1, 1, 0x11, 0x11, 1, 0x11, 1, 0x11
};

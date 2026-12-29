/* JSRF Decompilation: JSRF/Core/AnimationMachine.cpp
The animation states of CAkumu, and PoseModel, which runs them.
*/

#include "../Actor/CAkumu.hpp"
#include "KeyframeAnimation.hpp"

typedef void (CAkumu::*AkumuAnimationState)();

// By CAkumu::animationState
// Address: 0x00216730
static AkumuAnimationState g_akumuAnimationStates[21] = {
	&CAkumu::PlayStand,
	&CAkumu::PlayWalk,
	&CAkumu::PlayPunch,
	&CAkumu::PlayStartTrail,
	&CAkumu::PlayChargeTrail,
	&CAkumu::PlayFireTrail,
	&CAkumu::PlayEndTrail,
	&CAkumu::PlayStartBlast,
	&CAkumu::PlayChargeBlast,
	&CAkumu::PlayFireBlast,
	&CAkumu::PlayRest,
	&CAkumu::PlayGetUpBackward,
	&CAkumu::PlayGetUpForward,
	&CAkumu::PlayFlyBackward,
	&CAkumu::PlayLandBackward,
	&CAkumu::PlayFlyForward,
	&CAkumu::PlayLandForward,
	&CAkumu::PlayFlyRight,
	&CAkumu::PlayLandRight,
	&CAkumu::PlayFlyLeft,
	&CAkumu::PlayLandLeft
};

// Address: 0x000D0A80
// Status: matching
// Runs the animation state and poses the model: the current animation, blended with blend, and overlay on
// top. With usePose2 the pose drawn, pose1, goes a quarter of the way to the new one every frame.
void CAkumu::PoseModel() {
	if (!(this->owner->flags & (eOBJECTFLAG_HIDDEN | eOBJECTFLAG_OVER))) {
		int state = this->animationState;
		if (state != this->previousAnimationState) {
			this->animationPhase = eANIMATIONPHASE_START;
			this->previousAnimationState = state;
			this->blendFrame = 0.0f;
			this->frame = 0.0f;
			this->blend = NULL;
			this->overlay = NULL;
			this->usePose2 = 1;
			this->blendWeight = 0.0f;
		}
		(this->*g_akumuAnimationStates[state])();
		void * pose = this->usePose2 ? this->pose2 : this->pose1;
		if (this->blend != NULL) {
			PoseTreeBlend(this->models[0]->meshes, (Motion *)pose, 0, this->currentAnimation, this->frame, (Motion *)this->blend, this->blendFrame, this->blendWeight);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, (Motion *)pose, 0, this->currentAnimation, this->frame);
		}
		if (this->overlay != NULL) {
			PoseTreeOverlaid(this->models[0]->meshes, (Motion *)pose, 0, (Motion *)pose, 0, (Motion *)this->overlay, this->overlayFrame);
		}
		if (this->usePose2) {
			PoseTreeBlend(this->models[0]->meshes, this->pose1, 0, this->pose1, 0.0f, this->pose2, 0.0f, 0.25f);
		}
	}
}

// Address: 0x000D0BA0
// Status: matching
void CAkumu::PlayStand() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		if (this->owner->flags & FLAG_OTHER_STANCE) {
			this->currentAnimation = this->animations[1];
			this->face = this->models[5];
		} else {
			this->currentAnimation = this->animations[0];
			this->face = this->models[4];
		}
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0C10
// Status: matching
void CAkumu::PlayWalk() {
	float dist = DistanceXZ(&this->owner->position, &this->ownerPosition);
	if (this->animationPhase == eANIMATIONPHASE_START) {
		if (this->owner->flags & FLAG_OTHER_STANCE) {
			this->face = this->models[5];
		} else {
			this->face = this->models[4];
		}
		this->frame = 0.0f;
		this->approachFrame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
	}
	if (dist == 0.0f) {
		if (this->owner->flags & FLAG_OTHER_STANCE) {
			this->currentAnimation = this->animations[1];
		} else {
			this->currentAnimation = this->animations[0];
		}
		this->blend = NULL;
		AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
		return;
	}
	if (this->owner->flags & FLAG_OTHER_STANCE) {
		this->currentAnimation = this->animations[5];
		this->blend = this->animations[4];
	} else {
		this->currentAnimation = this->animations[3];
		this->blend = this->animations[2];
	}
	AdvanceMotionFrame(this->currentAnimation, &this->approachFrame, 0.5f, FALSE);
	this->frame = this->blendFrame = this->approachFrame;
	if (dist < 0.9259259f) {
		this->blendWeight = 1.0f - dist * 1.08f;
	} else {
		this->blend = NULL;
	}
}

// Address: 0x000D0D40
// Status: matching
void CAkumu::PlayPunch() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[6];
		this->face = this->models[6];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0DA0
// Status: matching
void CAkumu::PlayStartTrail() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[11];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0E00
// Status: matching
void CAkumu::PlayChargeTrail() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[12];
		this->face = this->models[7];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0E60
// Status: matching
void CAkumu::PlayFireTrail() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[13];
		this->face = this->models[7];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0EB0
// Status: matching
void CAkumu::PlayEndTrail() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[14];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0F10
// Status: matching
void CAkumu::PlayStartBlast() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[7];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0F70
// Status: matching
void CAkumu::PlayChargeBlast() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[8];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D0FD0
// Status: matching
void CAkumu::PlayFireBlast() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[9];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D1020
// Status: matching
void CAkumu::PlayRest() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[10];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D1080
// Status: matching
void CAkumu::PlayGetUpBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[15];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_STAND;
	}
}

// Address: 0x000D10E0
// Status: matching
void CAkumu::PlayGetUpForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[16];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = ANIMATION_STAND;
	}
}

// Address: 0x000D1140
// Status: matching
void CAkumu::PlayFlyBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[19];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D11A0
// Status: matching
void CAkumu::PlayLandBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[20];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D1200
// Status: matching
void CAkumu::PlayFlyForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[17];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D1260
// Status: matching
void CAkumu::PlayLandForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[18];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D12C0
// Status: matching
void CAkumu::PlayFlyRight() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[23];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D1320
// Status: matching
void CAkumu::PlayLandRight() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[24];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D1380
// Status: matching
void CAkumu::PlayFlyLeft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[21];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000D13E0
// Status: matching
void CAkumu::PlayLandLeft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->currentAnimation = this->animations[22];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

/* JSRF Decompilation: JSRF/Core/AnimationMachine.cpp
Object 0x000D0A80-0x000D143F: the animation state machine of CAkumu
(PoseModel, which its Update calls every frame) and its 21 animation states.
*/

#include "../Actor/CAkumu.hpp"
#include "KeyframeAnimation.hpp"

typedef void (CAkumu::*AkumuAnimationState)();

// The state functions by state number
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
// Runs the state function and poses the model: the pose of the current
// animation, the blend with a second one and the overlay.
void CAkumu::PoseModel() {
	if (!(this->owner->flags & 0x120)) {
		int state = this->animationState;
		if (state != this->previousAnimationState) {
			this->animationPhase = 0;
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
	if (this->animationPhase == 0) {
		if (this->owner->flags & 0x2000000) {
			this->currentAnimation = this->animation->entries[1];
			this->face = this->models[5];
		} else {
			this->currentAnimation = this->animation->entries[0];
			this->face = this->models[4];
		}
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0C10
// Status: matching
void CAkumu::PlayWalk() {
	float dist = DistanceXZ(&this->owner->position.x, &this->position.x);
	if (this->animationPhase == 0) {
		if (this->owner->flags & 0x2000000) {
			this->face = this->models[5];
		} else {
			this->face = this->models[4];
		}
		this->frame = 0.0f;
		this->approachFrame = 0.0f;
		this->animationPhase = 1;
	}
	if (dist == 0.0f) {
		if (this->owner->flags & 0x2000000) {
			this->currentAnimation = this->animation->entries[1];
		} else {
			this->currentAnimation = this->animation->entries[0];
		}
		this->blend = NULL;
		AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
		return;
	}
	if (this->owner->flags & 0x2000000) {
		this->currentAnimation = this->animation->entries[5];
		this->blend = this->animation->entries[4];
	} else {
		this->currentAnimation = this->animation->entries[3];
		this->blend = this->animation->entries[2];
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
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[6];
		this->face = this->models[6];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0DA0
// Status: matching
void CAkumu::PlayStartTrail() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[11];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0E00
// Status: matching
void CAkumu::PlayChargeTrail() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[12];
		this->face = this->models[7];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0E60
// Status: matching
void CAkumu::PlayFireTrail() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[13];
		this->face = this->models[7];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0EB0
// Status: matching
void CAkumu::PlayEndTrail() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[14];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0F10
// Status: matching
void CAkumu::PlayStartBlast() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[7];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0F70
// Status: matching
void CAkumu::PlayChargeBlast() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[8];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0FD0
// Status: matching
void CAkumu::PlayFireBlast() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[9];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D1020
// Status: matching
void CAkumu::PlayRest() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[10];
		this->face = this->models[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1080
// Status: matching
void CAkumu::PlayGetUpBackward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[15];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D10E0
// Status: matching
void CAkumu::PlayGetUpForward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[16];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D1140
// Status: matching
void CAkumu::PlayFlyBackward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[19];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D11A0
// Status: matching
void CAkumu::PlayLandBackward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[20];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1200
// Status: matching
void CAkumu::PlayFlyForward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[17];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1260
// Status: matching
void CAkumu::PlayLandForward() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[18];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D12C0
// Status: matching
void CAkumu::PlayFlyRight() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[23];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1320
// Status: matching
void CAkumu::PlayLandRight() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[24];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1380
// Status: matching
void CAkumu::PlayFlyLeft() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[21];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D13E0
// Status: matching
void CAkumu::PlayLandLeft() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[22];
		this->face = this->models[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (AdvanceMotionFrame(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x00216788
float g_armKaijinMark[42] = {
	-30.0f, -39.999996f, -30.0f, 30.0f, -39.999996f, -30.0f,
	30.0f, -39.999996f, 30.0f, -30.0f, -39.999996f, 30.0f,
	30.0f, -39.999996f, -30.0f, -30.0f, 40.000004f, -30.0f,
	-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
	1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 27.02425f, 0.018336f, 0.0f, 17.02425f, 0.018336f
};

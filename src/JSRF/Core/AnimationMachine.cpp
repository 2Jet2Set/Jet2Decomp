/* JSRF Decompilation: JSRF/Core/AnimationMachine.cpp
Object 0x000D0A80-0x000D143F: the animation state machine of CChaseWalker_MAYBE
(PoseModel, which its Update calls every frame) and its 21 animation states.
*/

#include "../Actor/CChaseWalker_MAYBE.hpp"
#include "KeyframeAnimation.hpp"

typedef void (CChaseWalker_MAYBE::*ChaseWalkerAnimationState)();

// The state functions by state number
// Address: 0x00216730
static ChaseWalkerAnimationState g_stateHandlers[21] = {
	&CChaseWalker_MAYBE::AnimationState0,
	&CChaseWalker_MAYBE::AnimationState1,
	&CChaseWalker_MAYBE::AnimationState2,
	&CChaseWalker_MAYBE::AnimationState3,
	&CChaseWalker_MAYBE::AnimationState4,
	&CChaseWalker_MAYBE::AnimationState5,
	&CChaseWalker_MAYBE::AnimationState6,
	&CChaseWalker_MAYBE::AnimationState7,
	&CChaseWalker_MAYBE::AnimationState8,
	&CChaseWalker_MAYBE::AnimationState9,
	&CChaseWalker_MAYBE::AnimationState10,
	&CChaseWalker_MAYBE::AnimationState11,
	&CChaseWalker_MAYBE::AnimationState12,
	&CChaseWalker_MAYBE::AnimationState13,
	&CChaseWalker_MAYBE::AnimationState14,
	&CChaseWalker_MAYBE::AnimationState15,
	&CChaseWalker_MAYBE::AnimationState16,
	&CChaseWalker_MAYBE::AnimationState17,
	&CChaseWalker_MAYBE::AnimationState18,
	&CChaseWalker_MAYBE::AnimationState19,
	&CChaseWalker_MAYBE::AnimationState20
};

// Address: 0x000D0A80
// Status: matching
// Runs the state function and poses the model: the pose of the current
// animation, the blend with a second one and the overlay.
void CChaseWalker_MAYBE::PoseModel() {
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
		(this->*g_stateHandlers[state])();
		void * pose = this->usePose2 ? this->pose2 : this->pose1;
		if (this->blend != NULL) {
			PoseTreeBlend(this->parts[0]->meshes, (Motion *)pose, 0, this->currentAnimation, this->frame, (Motion *)this->blend, this->blendFrame, this->blendWeight);
		} else {
			PoseTreeAtTime(this->parts[0]->meshes, (Motion *)pose, 0, this->currentAnimation, this->frame);
		}
		if (this->overlay != NULL) {
			PoseTree(this->parts[0]->meshes, (Motion *)pose, 0, (Motion *)pose, 0, (Motion *)this->overlay, this->overlayFrame);
		}
		if (this->usePose2) {
			PoseTreeBlend(this->parts[0]->meshes, this->pose1, 0, this->pose1, 0.0f, this->pose2, 0.0f, 0.25f);
		}
	}
}

// Address: 0x000D0BA0
// Status: matching
void CChaseWalker_MAYBE::AnimationState0() {
	if (this->animationPhase == 0) {
		if (this->owner->flags & 0x2000000) {
			this->currentAnimation = this->animation->entries[1];
			this->overlayPart_MAYBE = this->parts[5];
		} else {
			this->currentAnimation = this->animation->entries[0];
			this->overlayPart_MAYBE = this->parts[4];
		}
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	addModOrClamp(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0C10
// Status: matching
void CChaseWalker_MAYBE::AnimationState1() {
	float dist = DistanceXZ(&this->owner->position.x, &this->position.x);
	if (this->animationPhase == 0) {
		if (this->owner->flags & 0x2000000) {
			this->overlayPart_MAYBE = this->parts[5];
		} else {
			this->overlayPart_MAYBE = this->parts[4];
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
		addModOrClamp(this->currentAnimation, &this->frame, 0.5f, FALSE);
		return;
	}
	if (this->owner->flags & 0x2000000) {
		this->currentAnimation = this->animation->entries[5];
		this->blend = this->animation->entries[4];
	} else {
		this->currentAnimation = this->animation->entries[3];
		this->blend = this->animation->entries[2];
	}
	addModOrClamp(this->currentAnimation, &this->approachFrame, 0.5f, FALSE);
	this->frame = this->blendFrame = this->approachFrame;
	if (dist < 0.9259259f) {
		this->blendWeight = 1.0f - dist * 1.08f;
	} else {
		this->blend = NULL;
	}
}

// Address: 0x000D0D40
// Status: matching
void CChaseWalker_MAYBE::AnimationState2() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[6];
		this->overlayPart_MAYBE = this->parts[6];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0DA0
// Status: matching
void CChaseWalker_MAYBE::AnimationState3() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[11];
		this->overlayPart_MAYBE = this->parts[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0E00
// Status: matching
void CChaseWalker_MAYBE::AnimationState4() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[12];
		this->overlayPart_MAYBE = this->parts[7];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0E60
// Status: matching
void CChaseWalker_MAYBE::AnimationState5() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[13];
		this->overlayPart_MAYBE = this->parts[7];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	addModOrClamp(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D0EB0
// Status: matching
void CChaseWalker_MAYBE::AnimationState6() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[14];
		this->overlayPart_MAYBE = this->parts[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0F10
// Status: matching
void CChaseWalker_MAYBE::AnimationState7() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[7];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0F70
// Status: matching
void CChaseWalker_MAYBE::AnimationState8() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[8];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D0FD0
// Status: matching
void CChaseWalker_MAYBE::AnimationState9() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[9];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	addModOrClamp(this->currentAnimation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000D1020
// Status: matching
void CChaseWalker_MAYBE::AnimationState10() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[10];
		this->overlayPart_MAYBE = this->parts[4];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1080
// Status: matching
void CChaseWalker_MAYBE::AnimationState11() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[15];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D10E0
// Status: matching
void CChaseWalker_MAYBE::AnimationState12() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[16];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationState = 0;
	}
}

// Address: 0x000D1140
// Status: matching
void CChaseWalker_MAYBE::AnimationState13() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[19];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D11A0
// Status: matching
void CChaseWalker_MAYBE::AnimationState14() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[20];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1200
// Status: matching
void CChaseWalker_MAYBE::AnimationState15() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[17];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1260
// Status: matching
void CChaseWalker_MAYBE::AnimationState16() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[18];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D12C0
// Status: matching
void CChaseWalker_MAYBE::AnimationState17() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[23];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1320
// Status: matching
void CChaseWalker_MAYBE::AnimationState18() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[24];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D1380
// Status: matching
void CChaseWalker_MAYBE::AnimationState19() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[21];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x000D13E0
// Status: matching
void CChaseWalker_MAYBE::AnimationState20() {
	if (this->animationPhase == 0) {
		this->currentAnimation = this->animation->entries[22];
		this->overlayPart_MAYBE = this->parts[5];
		this->frame = 0.0f;
		this->animationPhase = 1;
		return;
	}
	if (addModOrClamp(this->currentAnimation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = 2;
	}
}

// Address: 0x00216788
float g_tagMark_MAYBE[42] = {
	-30.0f, -39.999996f, -30.0f, 30.0f, -39.999996f, -30.0f,
	30.0f, -39.999996f, 30.0f, -30.0f, -39.999996f, 30.0f,
	30.0f, -39.999996f, -30.0f, -30.0f, 40.000004f, -30.0f,
	-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
	1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 27.02425f, 0.018336f, 0.0f, 17.02425f, 0.018336f
};

/* JSRF Decompilation: JSRF/Actor/HeliAnimation.cpp
A separate object: functions of CHeli call forward into it, and a function never lies below a callee of its own object.
*/

#include <string.h>
#include "CHeli.hpp"
#include "../Core/KeyframeAnimation.hpp"


// Address: 0x000E19A0
// Status: matching
// Plays the animation of the model: the point's animation (or the rest) blended
// in, the shot layered over it and the gun turned by the angle at 0x98.
void CHeli::PlayAnimation() {
	if (!(this->owner->flags & eOBJECTFLAG_HIDDEN)) {
		float * frame = &this->restFrame;
		if (this->pointAnimation == NULL) {
			PoseTreeAtTime(this->models[0]->meshes, this->blend, 0, this->animations[0], *frame);
		} else {
			PoseTreeOverlaid(this->models[0]->meshes, this->blend, 0, this->pointAnimation, this->animationFrame, this->animations[0], *frame);
		}
		AdvanceMotionFrame(this->animations[0], frame, 0.5f, FALSE);
		if (this->owner->flags & FLAG_SHOOTS) {
			PoseTreeOverlaid(this->models[0]->meshes, this->blend, 0, this->blend, 0, this->animations[1], this->fireFrame);
			AdvanceMotionFrame(this->animations[1], &this->fireFrame, 0.5f, FALSE);
		}
		int hold = this->gunPitch;
		if (hold > 0) {
			float pitchFrame = (float)hold * 0.0001220703125f;
			if (pitchFrame > 1.0f) {
				pitchFrame = 1.0f;
			}
			PoseTreeOverlaid(this->models[0]->meshes, this->blend, 0, this->blend, 0, this->animations[2], pitchFrame);
		}
	}
}

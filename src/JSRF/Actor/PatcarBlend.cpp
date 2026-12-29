/* JSRF Decompilation: JSRF/Actor/PatcarBlend.cpp
The object after CPatcar: the order the compiler emits CPatcar in ends there.
*/

#include <string.h>
#include <math.h>
#include "CPatcar.hpp"
#include "../Core/KeyframeAnimation.hpp"


// Address: 0x000E93C0
// Status: matching
// The step is a float local, as in CBenz::UpdateAnimations: written into
// the call, it leaves lea edi, [esi+0xF4] below the fstp.
// Plays the animations of the walk and the turn, blended by how fast the
// object speeds up and turns; it is CBenz::UpdateAnimations without the
// test of the state and with one more frame at 0x100.
void CPatcar::BlendAnimations() {
	if (this->owner->flags & 0x100) {
		return;
	}
	float step = this->owner->speed * 0.16f;
	AdvanceMotionFrame(this->animations[0], &this->frame, step, FALSE);
	PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->animations[0], this->frame);
	float change = this->owner->speed - this->lastSpeed;
	if (change != 0.0f || this->accelFrame != 1.0f) {
		if (change > 0.11111111f) {
			change = 0.11111111f;
		} else if (change < -0.11111111f) {
			change = -0.11111111f;
		}
		float target = change * 9.0f + 1.0f;
		if (FAbs(target - 1.0f) < 0.1f) {
			target = 1.0f;
		}
		if (this->accelFrame < target) {
			this->accelFrame = this->accelFrame + 0.16666667f;
			if (this->accelFrame > 2.0f) {
				this->accelFrame = 2.0f;
			}
		} else if (this->accelFrame > target) {
			this->accelFrame = this->accelFrame - 0.16666667f;
			if (this->accelFrame < 0.0f) {
				this->accelFrame = 0.0f;
			}
		}
		PoseTreeAdded(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->animations[1], this->accelFrame);
	}
	int turn = g_missionGeometry->AngleDifference(this->owner->angles.y, this->lastYaw);
	if (turn != 0 || this->turnFrame != 1.0f) {
		int limit = this->params->maxTurn >> 1;
		if (turn > limit || turn < -limit) {
			turn = (turn > limit) ? limit : -limit;
		}
		float ratio = (float)turn / (float)limit + 1.0f;
		float target = ratio;
		if (FAbs(ratio - 1.0f) < 0.1f) {
			target = 1.0f;
		}
		if (this->turnFrame < target) {
			this->turnFrame = this->turnFrame + 0.16666667f;
			if (this->turnFrame > 2.0f) {
				this->turnFrame = 2.0f;
			}
		} else if (this->turnFrame > target) {
			this->turnFrame = this->turnFrame - 0.16666667f;
			if (this->turnFrame < 0.0f) {
				this->turnFrame = 0.0f;
			}
		}
		PoseTreeAdded(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->animations[2], this->turnFrame);
		PoseTreeAdded(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->animations[3], ratio);
	}
	AdvanceMotionFrame(this->animations[4], &this->lightFrame, 0.5f, FALSE);
}

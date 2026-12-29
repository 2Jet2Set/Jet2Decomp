/* JSRF Decompilation: JSRF/Actor/TankPose.cpp
A separate object: functions of CTank call forward into it, and a function never lies below a callee of its own object.
*/

#include <string.h>
#include "CTank.hpp"
#include "../Core/KeyframeAnimation.hpp"


// Address: 0x000F0690
// Status: matching
// The step is a float local, as in CBenz::UpdateAnimations: written into
// the call, it leaves lea edi, [esi+0x100] below the fstp.
// Poses the tank: the walk or the attack animation of the fight, the
// turn and the lean blended over it, and the animation of the second tag.
void CTank::PoseTank() {
	UINT flags = this->owner->flags;
	if (!(flags & 0x100)) {
		if (flags == 0x2000000) {
			PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->animations->entries[5], this->walkFrame);
			AdvanceMotionFrame(this->animations->entries[5], &this->walkFrame, 0.5f, TRUE);
		} else if (this->frames[1] < 0.0f) {
			float step = this->owner->speed * 0.16f;
			AdvanceMotionFrame(this->animations->entries[0], &this->walkFrame, step, FALSE);
			PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->animations->entries[0], this->walkFrame);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->animations->entries[2], this->frames[1]);
		}
		if (this->turretYaw != this->owner->angles.y) {
			float yawFrame = (float)this->turretYaw * 3.0517578e-05f + 1.0f;
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->animations->entries[3], yawFrame);
		}
		if (this->turretPitch != 0) {
			float pitchFrame;
			if (this->turretPitch < 0) {
				pitchFrame = (float)this->turretPitch * 0.0014471779f + 1.0f;
				if (pitchFrame < 0.0f) {
					pitchFrame = 0.0f;
				}
			} else {
				pitchFrame = (float)this->turretPitch * 0.00036630037f + 1.0f;
				if (pitchFrame > 2.0f) {
					pitchFrame = 2.0f;
				}
			}
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->animations->entries[4], pitchFrame);
		}
		if (this->frames[2] >= 0.0f) {
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->animations->entries[1], this->frames[2]);
			AdvanceMotionFrame(this->animations->entries[1], &this->frames[2], 0.5f, TRUE);
		}
	}
}

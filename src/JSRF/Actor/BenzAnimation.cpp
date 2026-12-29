/* JSRF Decompilation: JSRF/Actor/BenzAnimation.cpp
Object 0x000D62C0-0x000D7CEA: the sound helper of the owner and the mission
object CBenz (vtable 0x001CE5F0, 0x2E0 bytes) that walks a list of
points and bounces off the stage, derived from CPointWalker.
*/

#include <string.h>
#include "CBenz.hpp"
#include "../Core/KeyframeAnimation.hpp"

void PoseTreeAdded(struct ModelMesh * root, struct Motion * dst, int frame, struct Motion * a, float timeA, struct Motion * b, float timeB);
// The mark of the tag (an absolute pointer to it is in the tag) and the tag
// of the object
// Address: 0x00216F18
static TagMarkSource g_benzTagMark = {
	{ {
		{ -39.370567f, -40.0f, -61.56768f },
		{ 39.370567f, -40.0f, -61.56768f },
		{ 39.370567f, -40.0f, 61.56768f },
		{ -39.370567f, -40.0f, 61.56768f },
		{ 39.370567f, -40.0f, -61.56768f },
		{ -39.370567f, 50.0f, -61.56768f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 22.762514f, 0.0f },
	{ 0.0f, 10.134233f, 0.0f }
};

// Address: 0x00216FC0
TagData g_benzTag = {
	{ {
		{ -39.370567f, -40.0f, -61.56768f },
		{ 39.370567f, -40.0f, -61.56768f },
		{ 39.370567f, -40.0f, 61.56768f },
		{ -39.370567f, -40.0f, 61.56768f },
		{ 39.370567f, -40.0f, -61.56768f },
		{ -39.370567f, 50.0f, -61.56768f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 22.762514f, 0.0f },
	{ { &g_benzTagMark }, 1 },
	eTAGTYPE_SS, 0, { 0 }, { 0 }, { 0 }
};

// The parameters of the walk
// Address: 0x00217078
CarWalkParams g_benzParams = {
	0.055555556f, 2.3148148f, 0.027777778f, 100.0f, 300.0f, 700.0f, 10.0f, 0x222, 1.3333334f, 0x10, 100.0f, 0
};

// The three spheres of the collider and the collider itself
// Address: 0x002170A8
static ColliderSpherePart g_benzColliderParts[3] = {
	{ { -10.0f, 3.0f, -20.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, 4, 9 },
	{ { 0.0f, 3.0f, -20.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, 4, 9 },
	{ { 10.0f, 3.0f, -20.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, 4, 9 }
};
// Address: 0x00217114
ColliderSphere g_benzCollider = { g_benzColliderParts, 3, { 0.0f, 3.0f, -20.0f, 13.0f } };

// The corners of the boxes that are tested against the stage, above (0x0021712C)
// and below (0x0021715C) the object
// Address: 0x0021712C
D3DVECTOR g_benzBoxTops[4] = {
	{ -6.0f, 5.0f, -18.0f },
	{ 6.0f, 5.0f, -18.0f },
	{ -6.0f, 5.0f, 18.0f },
	{ 6.0f, 5.0f, 18.0f }
};
// Address: 0x0021715C
D3DVECTOR g_benzFeet[4] = {
	{ -6.0f, 0.0f, -18.0f },
	{ 6.0f, 0.0f, -18.0f },
	{ -6.0f, 0.0f, 18.0f },
	{ 6.0f, 0.0f, 18.0f }
};

// State tables in the original data (not defined here).
extern PointWalkerState g_benzStates[];

// Address: 0x000D79E0
// Status: matching
// The step is a float local: written into the call, it leaves lea edi,
// [esi+0xF8] below the fstp. The constants (0.16, 9.0, +-0.111) are at
// 0x001CE628-0x001CE638, after -2.3148148 of SettleOnFloor at 0x001CE624.
// The comparisons are written member-first (+0xFC < target): with the
// target first VC7 keeps it on the x87 stack instead of in its stack slot.
// Plays the animations of the walk and the turn, blended by how fast the
// object speeds up and turns.
void CBenz::UpdateAnimations() {
	if (this->owner->flags & 0x100) {
		return;
	}
	float step = this->owner->speed * 0.16f;
	AdvanceMotionFrame(this->animations[0], &this->walkFrame, step, FALSE);
	PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->animations[0], this->walkFrame);
	if (this->state == 4) {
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
	} else {
		this->accelFrame = 1.0f;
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
}

// Address: 0x0021718C
PointWalkerState g_benzStates[11] = {
	&CPointWalker::PlaceAtStart,
	&CPointWalker::WaitForPlayer,
	&CPointWalker::Patrol,
	(PointWalkerState)&CBenz::ChasePlayer,
	(PointWalkerState)&CBenz::SlideAway,
	&CPointWalker::Nop0Arg,
	(PointWalkerState)&CBenz::StopTagged,
	(PointWalkerState)&CBenz::BecomeWreck,
	(PointWalkerState)&CBenz::BlowUp,
	(PointWalkerState)&CBenz::Remove,
	0
};

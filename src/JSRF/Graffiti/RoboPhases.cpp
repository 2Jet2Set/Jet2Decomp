/* JSRF Decompilation: JSRF/Graffiti/RoboPhases.cpp
The phases of CRobo's animation: walk, blend, attack, drop and wreck.
*/

#include "CRobo.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x000ED010
// Status: matching
// Runs the phase and poses the model with its animations, but for the wreck's.
void CRobo::RunPhase() {
	int phase = this->phase;
	if (phase != this->lastPhase) {
		this->phaseStep = 0;
		this->lastPhase = phase;
		this->blendMotion = NULL;
	}
	(this->*g_roboPhases[phase])();
	if (this->phase != PHASE_POSE_WRECK) {
		if (this->blendMotion != 0) {
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->motion, this->motionFrame, this->blendMotion, this->blendFrame, this->blendWeight);
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->animations[6], this->idleFrame);
		} else {
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->motion, this->motionFrame, this->animations[6], this->idleFrame);
		}
		if (this->overlayMotion != 0) {
			PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->overlayMotion, this->overlayFrame);
		}
		AdvanceMotionFrame(this->animations[6], &this->idleFrame, 0.5f, FALSE);
		AdvanceMotionFrame(this->animations[0x13], &this->glowFrame, 0.5f, FALSE);
	}
}

// Address: 0x000ED190
// Status: matching
// Phase 0: walks, from the start of the animation.
void CRobo::PlayWalk() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[0x12];
		this->motionFrame = 0.0f;
		this->phaseStep = 1;
	} else {
		AdvanceMotionFrame(this->motion, &this->motionFrame, 0.5f, FALSE);
	}
}

// Address: 0x000ED1E0
// Status: matching
// Phase 1: walks on.
void CRobo::KeepWalking() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[0x12];
		this->phaseStep = 1;
	} else {
		AdvanceMotionFrame(this->motion, &this->motionFrame, 0.5f, FALSE);
	}
}

// Address: 0x000ED230
// Status: matching
// Phase 2: blends from the walk to the attack in a second.
void CRobo::BlendToAttack() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[0x12];
		this->blendMotion = this->animations[0x11];
		this->blendFrame = 0.0f;
		this->blendWeight = 0.0f;
		this->phaseStep = 1;
	} else {
		this->blendWeight += (1.0f / 60.0f);
		if (this->blendWeight >= 1.0f) {
			this->phase = PHASE_ATTACK;
		}
	}
}

// Address: 0x000ED2A0
// Status: matching
// Phase 3: attacks.
void CRobo::PlayAttack() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[0x11];
		this->motionFrame = 0.0f;
		this->phaseStep = 1;
	} else {
		AdvanceMotionFrame(this->motion, &this->motionFrame, 0.5f, FALSE);
	}
}

// Address: 0x000ED2F0
// Status: matching
// Phase 4: blends from the attack to the walk in a second.
void CRobo::BlendToWalk() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[0x11];
		this->blendMotion = this->animations[0x12];
		this->blendFrame = 0.0f;
		this->blendWeight = 0.0f;
		this->phaseStep = 1;
	} else {
		this->blendWeight += (1.0f / 60.0f);
		if (this->blendWeight >= 1.0f) {
			this->phase = PHASE_WALK;
		}
	}
}

// Address: 0x000ED360
// Status: matching
// Phase 5: drops a ring, then attacks on.
void CRobo::PlayRingDrop() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[1];
		this->motionFrame = 0.0f;
		this->phaseStep = 1;
	} else if (AdvanceMotionFrame(this->motion, &this->motionFrame, 0.5f, TRUE)) {
		this->phase = PHASE_ATTACK;
	}
}

// Address: 0x000ED3C0
// Status: matching
// Phase 6: stands as the wreck.
void CRobo::PoseWreck() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[5];
		this->motionFrame = 49.0f;
		PoseTreeAtTime(this->model->meshes, this->pose, 0, this->motion, 49.0f);
		this->phaseStep++;
	}
}

// Address: 0x0018C150
// Status: matching
// Symbol: _$E1
// Address: 0x00258560
RoboState g_roboPhases[7] = {
	&CRobo::PlayWalk, &CRobo::KeepWalking, &CRobo::BlendToAttack,
	&CRobo::PlayAttack, &CRobo::BlendToWalk, &CRobo::PlayRingDrop,
	&CRobo::PoseWreck
};

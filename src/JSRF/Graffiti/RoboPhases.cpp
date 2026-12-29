/* JSRF Decompilation: JSRF/Graffiti/RoboPhases.cpp
Object 0x000ED010-0x000ED417: the phases of the component CRobo
(CRobo): the method that runs the phase and poses the model with the
animations of the phase (0x000ED010), and the seven phase functions that the
second entry of the dynamic initializer (0x0018C150) lists in the table
g_roboPhases (8-byte entries, 7 phases).
*/

#include "CRobo.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x000ED010
// Status: matching
// Runs the phase; unless it is the last poses the model with the animations
// of the phase (blended with the second one when there is one) and moves
// the frames of the two that the draw plays.
void CRobo::RunPhase() {
	int phase = this->phase;
	if (phase != this->lastPhase) {
		this->phaseStep = 0;
		this->lastPhase = phase;
		this->blendMotion = NULL;
	}
	(this->*g_roboPhases[phase])();
	if (this->phase != 6) {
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
// Phase 0: plays the animation 18 from its start.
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
// Phase 1: plays the animation 18, from where it is.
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
// Phase 2: blends from the animation 18 to the animation 17 for a second.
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
			this->phase = 3;
		}
	}
}

// Address: 0x000ED2A0
// Status: matching
// Phase 3: plays the animation 17 from its start.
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
// Phase 4: blends from the animation 17 back to the animation 18 for a
// second, then returns to the phase 0.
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
			this->phase = 0;
		}
	}
}

// Address: 0x000ED360
// Status: matching
// Phase 5: plays the animation 1 once, then the phase 3.
void CRobo::PlayRingDrop() {
	if (this->phaseStep == 0) {
		this->motion = this->animations[1];
		this->motionFrame = 0.0f;
		this->phaseStep = 1;
	} else if (AdvanceMotionFrame(this->motion, &this->motionFrame, 0.5f, TRUE)) {
		this->phase = 3;
	}
}

// Address: 0x000ED3C0
// Status: matching
// Phase 6: poses the model once with the animation 5 at its frame 49.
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

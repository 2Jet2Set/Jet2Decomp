/* JSRF Decompilation: JSRF/Actor/PlacedEnemyAnimations.cpp
The animations of CPlacedEnemy, an object of its own, and the data of the class.
*/

#include "CPlacedEnemy.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x0021B628
static TagMarkSource g_placedEnemyTagMark = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.0551662f, 0.0f },
	{ 0.0f, 14.1257563f, 0.0f }
};

// Address: 0x0021B6D0
TagData g_placedEnemyTagData = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.0551662f, 0.0f },
	&g_placedEnemyTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// Address: 0x0021B788
PlacedEnemyConfig g_placedEnemyConfig = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.05f, 1.3888888f, 80.0f, 0x30, DEG(30), 0x111, 0, 0xB4
};
// Address: 0x0021B7E4
PlacedEnemyDelays g_placedEnemyDelays = { 120, 1, 100.0f, 6, 6, 1, 30, 90, 0 };

// Address: 0x0021B808
static ColliderSpherePart g_placedEnemyColliderParts[2] = {
	{ { { 0.0f, 14.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eMISSIONOBJECTKIND_PLACEDZAKO },
	{ { { 0.0f, 4.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eMISSIONOBJECTKIND_PLACEDZAKO }
};
// Address: 0x0021B850
ColliderSphere g_placedEnemyCollider = { g_placedEnemyColliderParts, 2, { { 0.0f, 9.0f, 0.0f }, 9.0f } };

// Address: 0x0021B868
D3DVECTOR g_muzzlePlace = { 0.055f, -5.0f, -1.18f };

// Nothing reads it.
// Address: 0x0021B874
static D3DVECTOR g_otherMuzzlePlace = { 0.055f, -6.0f, -1.18f };

// What PlayTagged plays for each animation of the file
// Address: 0x0021B880
static int g_placedEnemyTaggedAnimations[0x33] = {
	0, 1, 32, 32, 32, 32, 0, 1, 32, 32, 0, 0, 1, 1, 32, 32, 32, 32, 32, 32, 1, 1, 32, 0, 0, 32,
	1, 32, 1, 1, 32, 0, 32, 32, 1, 32, 1, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32
};

// Address: 0x000F6A30
// Status: matching
// Restarts when the animation has changed. With useSecondPose a third of the new pose goes
// into the one that is drawn.
void CPlacedEnemy::UpdateAnimation() {
	if (this->flags & eMEMBERFLAG_HIDDEN) {
		return;
	}
	int animation = this->animState;
	if (animation != this->lastAnimState) {
		this->animPhase = eANIMATIONPHASE_START;
		this->lastAnimState = animation;
		this->blendFrom = NULL;
		this->turnAnim = NULL;
		this->useSecondPose = 1;
	}
	(this->*g_placedEnemyAnimationTable[animation])();
	Motion * pose;
	if (this->useSecondPose) {
		pose = this->secondPose;
	} else {
		pose = this->currentPose;
	}
	if (this->blendFrom != NULL) {
		PoseTreeBlend(this->model->meshes, pose, 0, this->animation, this->frame, this->blendFrom,
			this->blendFromFrame, this->blendWeight);
	} else {
		PoseTreeAtTime(this->model->meshes, pose, 0, this->animation, this->frame);
	}
	if (this->turnAnim != NULL) {
		PoseTreeOverlaid(this->model->meshes, pose, 0, pose, 0, this->turnAnim, this->turnPoseTime);
	}
	if (this->useSecondPose) {
		PoseTreeBlend(this->model->meshes, this->currentPose, 0, this->currentPose, 0.0f, this->secondPose, 0.0f, 0.33f);
	}
}

// Address: 0x000F6B70
// Status: matching
void CPlacedEnemy::PlayStand() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		PoseTreeAtTime(this->model->meshes, this->savedPose, 0, this->currentPose, 0.0f);
		this->animation = this->animations[15];
		this->frame = 0.0f;
		this->animPhase++;
	} else {
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	}
}

// Address: 0x000F6BF0
// Status: matching
void CPlacedEnemy::PlayRaiseGun() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[41];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
	}
}

// Address: 0x000F6C40
// Status: matching
void CPlacedEnemy::PlayShoot() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[44];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	}
}

// Address: 0x000F6C90
// Status: matching
// The step of a turn is laid over it.
void CPlacedEnemy::PlayShootTurning() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[42];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	int turn = g_missionGeometry->AngleDifference(this->turnStartHeading, this->angles.y);
	if (turn != 0) {
		if (turn >= 0) {
			this->turnAnim = this->animations[50];
		} else {
			this->turnAnim = this->animations[49];
		}
		this->turnPoseTime = this->turnFrame;
		AdvanceMotionFrame(this->turnAnim, &this->turnFrame, 0.5f, FALSE);
	} else {
		this->turnAnim = NULL;
	}
}

// Address: 0x000F6D60
// Status: matching
void CPlacedEnemy::PlayLowerGun() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[43];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animState = ANIMATION_STAND;
		}
	}
}

// Address: 0x000F6DD0
// Status: matching
void CPlacedEnemy::PlayGetUpForward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[7];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animState = ANIMATION_STAND;
		}
	}
}

// Address: 0x000F6E30
// Status: matching
void CPlacedEnemy::PlayGetUpBackward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[6];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animState = ANIMATION_STAND;
		}
	}
}

// Address: 0x000F6E90
// Status: matching
void CPlacedEnemy::PlayFlyRight() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[33];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animPhase = eANIMATIONPHASE_OVER;
		}
	}
}

// Address: 0x000F6F00
// Status: matching
void CPlacedEnemy::PlayLandRight() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[34];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animPhase = eANIMATIONPHASE_OVER;
		}
	}
}

// Address: 0x000F6F70
// Status: matching
void CPlacedEnemy::PlayFlyLeft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[35];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animPhase = eANIMATIONPHASE_OVER;
		}
	}
}

// Address: 0x000F6FE0
// Status: matching
void CPlacedEnemy::PlayLandLeft() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[36];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animPhase = eANIMATIONPHASE_OVER;
		}
	}
}

// Address: 0x000F7050
// Status: matching
// Plays what g_placedEnemyTaggedAnimations gives for the current animation.
void CPlacedEnemy::PlayTagged() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		for (UINT i = 0; i < 0x33; i++) {
			if (this->animation == this->animations[i]) {
				this->animation = this->animations[g_placedEnemyTaggedAnimations[i]];
				break;
			}
		}
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
	} else {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->animState = ANIMATION_HOLD_LAST_FRAME;
		}
	}
}

// Address: 0x000F70E0
// Status: matching
void CPlacedEnemy::HoldLastFrame() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		int length = this->animation->frames;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		this->frame = (float)length - 1.0f;
	}
}

// Address: 0x000F7120
// Status: matching
// Until FatalFall sets eANIMATIONPHASE_OVER
void CPlacedEnemy::PlayFallForward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[12];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animPhase == eANIMATIONPHASE_OVER) {
		this->animState = ANIMATION_FALL_FORWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000F7180
// Status: matching
void CPlacedEnemy::PlayFallForwardLanding() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[13];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000F71D0
// Status: matching
// Until FatalFall sets eANIMATIONPHASE_OVER
void CPlacedEnemy::PlayFallBackward() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[10];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animPhase == eANIMATIONPHASE_OVER) {
		this->animState = ANIMATION_FALL_BACKWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000F7230
// Status: matching
void CPlacedEnemy::PlayFallBackwardLanding() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[11];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

/* JSRF Decompilation: JSRF/Actor/PlacedEnemyAnimations.cpp
Object 0x000F6A30-0x000F727B: the rest of CPlacedEnemy (CPlacedEnemy.hpp), the
animation step 0x000F6A30 and the animation functions, slots 36 to 52
(0x000F6B70-0x000F727B), in the order of the vtable. Exec0Default (0x000F61D0,
CPlacedEnemy) calls the step forward, so this is another object; the next one
starts at 0x000F7280 (BallMarker). The data of the class, 0x0021B628-0x0021B87F
(the mark and the tag, the numbers, the collider, two vectors of effects and the
table g_placedEnemyTaggedAnimations of 51 words that slot 47 reads), is defined here.
*/

#include "CPlacedEnemy.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The mark of the tag and the tag that the object registers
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

// The numbers of the object
// Address: 0x0021B788
PlacedEnemyConfig g_placedEnemyConfig = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.05f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x111, 0, 0xB4
};
// Address: 0x0021B7E4
PlacedEnemyDelays g_placedEnemyDelays = { 120, 1, 100.0f, 6, 6, 1, 30, 90, 0 };

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x0021B808
static ColliderSpherePart g_placedEnemyColliderParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, 24 },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, 24 }
};
// Address: 0x0021B850
ColliderSphere g_placedEnemyCollider = { g_placedEnemyColliderParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

// The place of the effect that Shoot makes (0x0021B874 is the next
// vector, for the other effect)
// Address: 0x0021B868
D3DVECTOR g_muzzlePlace = { 0.055f, -5.0f, -1.18f };

// The place of the other effect (nothing in this object reads it)
// Address: 0x0021B874
static D3DVECTOR g_otherMuzzlePlace = { 0.055f, -6.0f, -1.18f };

// Read by PlayTagged: for each of the first 51 animations of the file
// the index of the one that stands in for it
// Address: 0x0021B880
static int g_placedEnemyTaggedAnimations[0x33] = {
	0, 1, 32, 32, 32, 32, 0, 1, 32, 32, 0, 0, 1, 1, 32, 32, 32, 32, 32, 32, 1, 1, 32, 0, 0, 32,
	1, 32, 1, 1, 32, 0, 32, 32, 1, 32, 1, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32
};

// Address: 0x000F6A30
// Status: matching
// Runs the function of the animation (restarting it when the animation
// changed) and poses the model: the animation alone or blended with the one
// it comes from, then the second animation and, while the second pose is in use,
// moves the first a third of the way to it.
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
// Slot 36: the animation 0 (from the pose of the third buffer).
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
// Slot 37: the animation 41, once.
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
// Slot 38: the animation 44, looped.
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
// Slot 39: the animation 42, with a second one (49 or 50) laid over it when
// the heading of the object turns.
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
// Slot 40: the animation 43, then back to the animation 0.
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
// Slot 41: the animation 7, then back to the animation 0.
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
// Slot 42: the animation 6, then back to the animation 0.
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
// Slot 43: the animation 33, once; the state functions wait for the 2.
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
// Slot 44: the animation 34, once.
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
// Slot 45: the animation 35, once.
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
// Slot 46: the animation 36, once.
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
// Slot 47: the animation that the table g_placedEnemyTaggedAnimations gives for the one that
// runs (when it is one of the first 51 of the file), once.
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
// Slot 48: starts on the last frame of the animation.
void CPlacedEnemy::HoldLastFrame() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		int length = this->animation->frames;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		this->frame = (float)length - 1.0f;
	}
}

// Address: 0x000F7120
// Status: matching
// Slot 49: the animation 12, looped; the animation 0xE follows it.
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
// Slot 50: the animation 13, once.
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
// Slot 51: the animation 10, looped; the animation 0x10 follows it.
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
// Slot 52: the animation 11, once.
void CPlacedEnemy::PlayFallBackwardLanding() {
	if (this->animPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[11];
		this->frame = 0.0f;
		this->animPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

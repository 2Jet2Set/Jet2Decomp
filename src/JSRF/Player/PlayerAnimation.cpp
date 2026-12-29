/* JSRF Decompilation: JSRF/Player/PlayerAnimation.cpp
The poses of the player: loading the character's models and animations, a pose function for each poseKind of
an animation, and UpdatePose, which blends them every frame. Also the sorting of CPointSprite.
*/

#include "PlayerItems.hpp"
#include "../Event/PlayerCameraModes.hpp" // TurnAngle
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

void __stdcall UpdatePointSprite(int point);

// Address: 0x0009CBE0
// Status: matching
void CPointSprite::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_DEPTH2: {
		PushMatrix();
		D3DVECTOR4 position;
		TranslateCoord(&g_pointRegistry.FindPoint(this->point)->position.x);
		TransformVertex(&position.x, NULL);
		this->m_fZ = position.z;
		PopMatrix();
		break;
	}
	case eDRAWPHASE_SORTED2:
		UpdatePointSprite(this->point);
		break;
	}
}

// Takes the character's models, animations and camera animations from its file, makes a CClothGrid of each of
// its parts and the poses, which start as the first frame of the animation 0xD8, or 0xDA without one.
// Address: 0x0009CC40
// Status: matching
void CPlayer::LoadCharacterFiles(UINT charId) {
	UINT i = 0;
	CLayeredModel ** file = this->models;
	do {
		*file = (CLayeredModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_MODEL, i);
		i++;
		file++;
	} while (i < 13);
	this->gizaModel = (CGizaModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_GIZAMODEL, 0);
	this->shadowModel = (CShadowModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_SHADOWMODEL, 0);
	for (UINT part = 0; part < 10; part++) {
		CModel * model = (CModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_CLOTHMODEL, part);
		if (model != NULL) {
			this->partObjects[part] = new CClothGrid(model);
			if (this->partObjects[part] != NULL) {
				this->partObjects[part]->MakeGrid();
				// with a pointer to the part it compiles differently
				if (this->parts[part].shown != 0) {
					this->partObjects[part]->gravity = this->parts[part].gravity;
					this->partObjects[part]->velocityScale = this->parts[part].velocityScale;
					this->partObjects[part]->anchorPull = this->parts[part].anchorPull;
					this->partObjects[part]->windStrength = this->parts[part].windStrength;
					this->partObjects[part]->winds[0][0] = this->parts[part].firstWind[0];
					this->partObjects[part]->winds[0][1] = this->parts[part].firstWind[1];
					this->partObjects[part]->winds[0][2] = this->parts[part].firstWind[2];
					this->partObjects[part]->winds[0][3] = 0.0f;
					this->partObjects[part]->winds[1][0] = this->parts[part].lastWind[0];
					this->partObjects[part]->winds[1][1] = this->parts[part].lastWind[1];
					this->partObjects[part]->winds[1][2] = this->parts[part].lastWind[2];
					this->partObjects[part]->winds[1][3] = 0.0f;
					this->partObjects[part]->wobbleStrength = this->parts[part].wobbleStrength;
					model->outlineDepth = this->parts[part].modelOutlineDepth;
					this->partObjects[part]->PlaceNodesOnMeshes();
				}
			}
		} else {
			this->partObjects[part] = NULL;
		}
	}
	i = 0;
	Motion * * many = this->animationFiles;
	do {
		*many = (Motion *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_MOTION, i);
		i++;
		many++;
	} while (i < 0x149);
	i = 0;
	CameraAnim ** also = this->cameraAnimations;
	do {
		*also = (CameraAnim *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, ePLAYERDATA_CAMERAMOTION, i);
		i++;
		also++;
	} while (i < 4);
	Motion * animation = EntryAnimation(ePLAYERMOTION_STAND, 1);
	if (animation == NULL) {
		animation = EntryAnimation(ePLAYERMOTION_LONGIDLE, 1);
	}
	this->pose = NewAnimation(animation, 1);
	this->currentPose = NewAnimation(animation, 1);
	this->previousPose = NewAnimation(animation, 1);
	this->scratchPoseA = NewAnimation(animation, 1);
	this->scratchPoseB = NewAnimation(animation, 1);
	this->slowSkatePose = NewAnimation(animation, 1);
	this->fastSkatePose = NewAnimation(animation, 1);
	this->scratchPoseC = NewAnimation(animation, 1);
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, animation, 0.0f);
	PoseTreeAtTime(this->models[0]->meshes, this->previousPose, 0, animation, 0.0f);
	PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, animation, 0.0f);
	this->scratchPoseD = NewAnimation(animation, 1);
	PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseD, 0, animation, 0.0f);
}

// Frees the poses that LoadCharacterFiles made.

// Address: 0x0009CF70
// Status: matching
void CPlayer::FreePoses() {
	FreeAnimation(this->pose);
	FreeAnimation(this->currentPose);
	FreeAnimation(this->previousPose);
	FreeAnimation(this->scratchPoseA);
	FreeAnimation(this->scratchPoseB);
	FreeAnimation(this->slowSkatePose);
	FreeAnimation(this->fastSkatePose);
	FreeAnimation(this->scratchPoseC);
	FreeAnimation(this->scratchPoseD);
}

// Blinks: every 60 frames the eyes are shut for the frames 0-5 and 21-25.
// Address: 0x0009CFF0
// Status: matching
void CPlayer::Blink() {
	if (this->partModels[0] == ePLAYERMODEL_FACE) {
		UINT phase = this->frameCounter % 0x3C;
		if (phase <= 5) {
			this->partModels[0] = ePLAYERMODEL_FACESHUTEYES;
		}
		if (phase >= 0x15 && phase <= 0x19) {
			this->partModels[0] = ePLAYERMODEL_FACESHUTEYES;
		}
	}
}

// Address: 0x0009D030
// Status: matching
void CPlayer::PoseTableAnimation() {
	int animation = GetStateEntry(this->currentAnimation)->firstAnimation;
	float * frame = &this->animationFrame;
	AdvanceMotionFrame(EntryAnimation(animation, 0), frame, GetStateEntry(this->currentAnimation)->firstStep, FALSE);
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(animation, 0), *frame);
	this->poseAnimation = animation;
	this->animationFlags = GetAnimationFlags(animation);
}

// Address: 0x0009D0C0
// Status: matching
void CPlayer::PoseSlopeBlend() {
	if (this->facingBackwards != 0) {
		AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_ROLLBACKWARDS, 0), &this->animationFrame, GetStateEntry(this->currentAnimation)->firstStep, FALSE);
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_ROLLBACKWARDS, 0), this->animationFrame);
		this->poseAnimation = ePLAYERMOTION_ROLLBACKWARDS;
		this->animationFlags = 0;
		return;
	}
	int speed = this->slopeAngle < 0 ? -this->slopeAngle : this->slopeAngle;
	float target;
	if (speed < 0x18E3) {
		target = (float)speed * 0.00015696124f;
	} else {
		target = 1.0f;
	}
	if (target > this->slopeBlend) {
		this->slopeBlend = this->slopeBlend + 0.06f;
	}
	if (target < this->slopeBlend) {
		this->slopeBlend = this->slopeBlend - 0.06f;
	}
	float difference = this->slopeBlend - target;
	if (difference < 0.0f) {
		difference = -difference;
	}
	if (difference <= 0.06) {
		this->slopeBlend = target;
	}
	AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_ROLL, 0), &this->animationFrame, GetStateEntry(this->currentAnimation)->firstStep, FALSE);
	PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_ROLL, 0), this->animationFrame, EntryAnimation(ePLAYERMOTION_ROLLSLOPE, 0), this->animationFrame, this->slopeBlend);
	this->poseAnimation = ePLAYERMOTION_ROLL;
	this->animationFlags = 0;
}

// Address: 0x0009D260
// Status: matching
void CPlayer::PoseSkating() {
	if (this->facingBackwards != 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->slowSkatePose, 0, EntryAnimation(ePLAYERMOTION_SKATEBACKWARDS, 0), this->animationFrame);
		this->animationFlags = 0;
		this->poseAnimation = ePLAYERMOTION_SKATEBACKWARDS;
		return;
	}
	if (this->speedForwards < 0.46296296f) {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(ePLAYERMOTION_LEANRIGHTSLOW, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(ePLAYERMOTION_LEANLEFTSLOW, 0), this->animationFrame);
	} else if (this->speedForwards < 0.9259259f) {
		float blend = (this->speedForwards - 0.46296296f) * 2.16f;
		PoseTreeBlend(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(ePLAYERMOTION_LEANRIGHTSLOW, 0), this->animationFrame, EntryAnimation(ePLAYERMOTION_LEANRIGHT, 0), this->animationFrame, blend);
		PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(ePLAYERMOTION_LEANLEFTSLOW, 0), this->animationFrame, EntryAnimation(ePLAYERMOTION_LEANLEFT, 0), this->animationFrame, blend);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(ePLAYERMOTION_LEANRIGHT, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(ePLAYERMOTION_LEANLEFT, 0), this->animationFrame);
	}
	this->poseAnimation = ePLAYERMOTION_SKATE4;
	int lower;
	int upper;
	float blend;
	if (this->speedForwards < 0.23148148f) {
		lower = ePLAYERMOTION_SKATE1;
		upper = ePLAYERMOTION_SKATE1;
		this->poseAnimation = ePLAYERMOTION_SKATE1;
		blend = 0.0f;
	} else if (this->speedForwards < 0.46296296f) {
		blend = (this->speedForwards - 0.23148148f) * 4.32f;
		lower = ePLAYERMOTION_SKATE1;
		upper = ePLAYERMOTION_SKATE2;
		this->poseAnimation = ePLAYERMOTION_SKATE1;
	} else if (this->speedForwards < 0.9259259f) {
		blend = (this->speedForwards - 0.46296296f) * 2.16f;
		lower = ePLAYERMOTION_SKATE2;
		upper = ePLAYERMOTION_SKATE3;
	} else if (this->speedForwards < 1.1574074f) {
		blend = (this->speedForwards - 0.9259259f) * 4.32f;
		lower = ePLAYERMOTION_SKATE3;
		upper = ePLAYERMOTION_SKATE4;
	} else {
		lower = ePLAYERMOTION_SKATE4;
		upper = ePLAYERMOTION_SKATE4;
		blend = 0.0f;
	}
	PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, EntryAnimation(lower, 0), this->animationFrame, EntryAnimation(upper, 0), this->animationFrame, blend);
	if (this->boostPoseWeight > 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, EntryAnimation(ePLAYERMOTION_BOOST, 0), this->animationFrame, this->boostPoseWeight);
		this->poseAnimation = ePLAYERMOTION_BOOST;
	}
	if (this->stickLean >= 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, this->scratchPoseA, 0.0f, this->stickLean);
	} else if (this->stickLean < 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, this->scratchPoseB, 0.0f, -this->stickLean);
	}
	this->animationFlags = 0;
}

// Poses fast skating: backwards one animation; forwards two blended by the speed, then the boost pose and the
// lean to either side by the stick.
// Address: 0x0009D5E0
// Status: matching
void CPlayer::PoseSkatingFast() {
	if (this->facingBackwards != 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->fastSkatePose, 0, EntryAnimation(ePLAYERMOTION_SKATEBACKWARDS, 0), this->animationFrame);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(ePLAYERMOTION_LEANRIGHT, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(ePLAYERMOTION_LEANLEFT, 0), this->animationFrame);
		int lower;
		int upper;
		float blend;
		if (this->speedForwards < 0.46296296f) {
			lower = ePLAYERMOTION_SKATE3;
			upper = ePLAYERMOTION_SKATE3;
			blend = 0.0f;
		} else if (this->speedForwards < 1.1574074f) {
			blend = (this->speedForwards - 0.46296296f) * 1.44f;
			lower = ePLAYERMOTION_SKATE3;
			upper = ePLAYERMOTION_SKATE4;
		} else {
			lower = ePLAYERMOTION_SKATE4;
			upper = ePLAYERMOTION_SKATE4;
			blend = 0.0f;
		}
		PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, EntryAnimation(lower, 0), this->animationFrame, EntryAnimation(upper, 0), this->animationFrame, blend);
		if (this->boostPoseWeight > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, this->fastSkatePose, 0.0f, EntryAnimation(ePLAYERMOTION_BOOST, 0), this->animationFrame, this->boostPoseWeight);
		}
		if (this->stickLean >= 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, this->fastSkatePose, 0.0f, this->scratchPoseA, 0.0f, this->stickLean);
		} else if (this->stickLean < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, this->fastSkatePose, 0.0f, this->scratchPoseB, 0.0f, -this->stickLean);
		}
	}
	this->animationFlags = 0;
}

// Address: 0x0009D7E0
// Status: matching
void CPlayer::PoseFirstFrame() {
	if (this->facingBackwards != 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x4D, 0), 0.0f);
		this->poseAnimation = 0x4D;
		this->animationFlags = 0;
		return;
	}
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x12, 0), 0.0f);
	this->poseAnimation = 0x12;
	this->animationFlags = 0;
}

// Address: 0x0009D870
// Status: matching
void CPlayer::PoseBySlope() {
	if (this->facingBackwards != 0) {
		if (this->slopeAngle < 0) {
			PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_HALFPIPEDOWNBACKWARDS, 0), this->slopeRatio);
			this->animationFlags = 0;
			this->poseAnimation = ePLAYERMOTION_HALFPIPEDOWNBACKWARDS;
			return;
		}
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_HALFPIPEUPBACKWARDS, 0), this->slopeRatio);
		this->animationFlags = 0;
		this->poseAnimation = ePLAYERMOTION_HALFPIPEUPBACKWARDS;
		return;
	}
	if (this->slopeAngle < 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_HALFPIPEDOWN, 0), this->slopeRatio);
		this->animationFlags = 0;
		this->poseAnimation = ePLAYERMOTION_HALFPIPEDOWN;
		return;
	}
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_HALFPIPEUP, 0), this->slopeRatio);
	this->animationFlags = 0;
	this->poseAnimation = ePLAYERMOTION_HALFPIPEUP;
}

// Address: 0x0009D990
// Status: matching
void CPlayer::PoseSlideSlopeUp() {
	int turn = ABS(AngleDiff(this->angles[1], this->downHeading));
	float rate;
	if (this->speedForwards < 0.23148148f) {
		rate = 0.5f;
	} else {
		rate = this->speedForwards * 2.16f;
	}
	if (turn < 0x4000) {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_SKATE1, 0), this->animationFrame);
		this->poseAnimation = ePLAYERMOTION_SKATE1;
	} else if (turn < 0x6AAA) {
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_SKATE1, 0), this->animationFrame, EntryAnimation(ePLAYERMOTION_SLIPUP, 0), this->animationFrame, (float)(turn - 0x4000) * 9.155832e-05f);
		this->poseAnimation = turn < 0x5555 ? ePLAYERMOTION_SKATE1 : ePLAYERMOTION_SLIPUP;
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_SLIPUP, 0), this->animationFrame);
		this->poseAnimation = ePLAYERMOTION_SLIPUP;
	}
	AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_SKATE1, 0), &this->animationFrame, rate, FALSE);
	this->animationFlags = 0;
}

// Address: 0x0009DB30
// Status: matching
void CPlayer::PoseSlideSlopeDown() {
	float rate;
	if (this->speedForwards < 0.23148148f) {
		rate = 0.5f;
	} else {
		rate = this->speedForwards * 2.16f;
	}
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(ePLAYERMOTION_SLIPDOWN, 0), this->animationFrame);
	AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_SLIPDOWN, 0), &this->animationFrame, rate, FALSE);
	this->poseAnimation = ePLAYERMOTION_SLIPDOWN;
	this->animationFlags = 0;
}

// Poses the motion an event has set and moves it on by half a frame; animationDone at its end, or without
// one.
// Address: 0x0009DBD0
// Status: matching
void CPlayer::PoseEventMotion() {
	if (this->eventPose != 0) {
		float * frame = &this->eventFrame;
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, this->eventPose, *frame);
		if (AdvanceMotionFrame(this->eventPose, frame, 0.5f, TRUE) == 0) {
			this->poseAnimation = -1;
			this->animationFlags = 0;
		} else {
			this->poseAnimation = -1;
			this->animationFlags = 0;
			this->animationDone = 1;
		}
	} else {
		this->poseAnimation = -1;
		this->animationFlags = 0;
		this->animationDone = 1;
	}
}

// The entry of the player's current animation
#define STATE_ENTRY(player) ((player)->GetStateEntry((player)->currentAnimation))

// Plays the entry's first animation and goes on into its follow-up. blendPhase: 0 the first plays, 1 it blends
// into the follow-up, 2 the follow-up plays. blend is left unset when followBlendKind is none of 0, 1 or 2.
// Address: 0x0009DC60
// Status: matching
void CPlayer::PoseFirstThenFollow() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case BLENDPHASE_FOLLOWS: {
		float * frame = &this->animationFrame;
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(next, 0), *frame);
		if (IsAnimationOnce(next) == 0) {
			AdvanceMotionFrame(EntryAnimation(next, 0), frame, STATE_ENTRY(this)->followStep, FALSE);
		} else {
			this->animationDone = AdvanceMotionFrame(EntryAnimation(next, 0), frame, STATE_ENTRY(this)->followStep, TRUE);
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		return;
	}
	case BLENDPHASE_BLENDS: {
		__declspec(align(16)) D3DVECTOR4 point;
		float blend;
		switch (STATE_ENTRY(this)->followBlendKind) {
		case PlayerStateEntry::BLEND_LINEAR:
		case 1:
			blend = this->blendProgress;
			break;
		case PlayerStateEntry::BLEND_CURVE:
			this->blendCurve->GetPoint(&point, this->blendProgress);
			blend = point.y;
			break;
		}
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(anim, 0), this->blendFromFrame, EntryAnimation(next, 0), 0.0f, blend);
		this->animationFlags = GetAnimationFlags(anim);
		this->blendProgress = STATE_ENTRY(this)->followBlendStep + this->blendProgress;
		if (this->blendProgress >= 1.0f) {
			this->blendPhase = BLENDPHASE_FOLLOWS;
			this->blendProgress = 1.0f;
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		return;
	}
	case BLENDPHASE_FIRST: {
		float * frame = &this->animationFrame;
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(anim, 0), *frame);
		this->animationProgress = *frame / (float)EntryAnimation(anim, 0)->frames;
		if (IsAnimationOnce(anim) == 0) {
			AdvanceMotionFrame(EntryAnimation(anim, 0), frame, STATE_ENTRY(this)->firstStep, FALSE);
		} else if (AdvanceMotionFrame(EntryAnimation(anim, 0), frame, STATE_ENTRY(this)->firstStep, TRUE)) {
			if (next >= 0) {
				this->blendFromFrame = *frame;
				this->blendProgress = STATE_ENTRY(this)->followBlendStep;
				this->blendPhase = BLENDPHASE_BLENDS;
				*frame = 0.0f;
			} else {
				this->animationDone = 1;
			}
		}
		this->poseAnimation = anim;
		this->animationFlags = GetAnimationFlags(anim);
		return;
	}
	}
}

// As PoseFirstThenFollow, with each pose blended towards its uphill or downhill variant by slopeFactor, which
// follows SlopeFactor smoothly.
// Address: 0x0009DF80
// Status: matching
void CPlayer::PoseFirstThenFollowSlope() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case BLENDPHASE_FIRST:
		if (this->slopeFactor > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(anim, 0), this->animationFrame, EntryAnimationVariant(anim, 1), this->animationFrame, this->slopeFactor);
		} else if (this->slopeFactor < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(anim, 0), this->animationFrame, EntryAnimationVariant(anim, 2), this->animationFrame, -this->slopeFactor);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(anim, 0), this->animationFrame);
		}
		this->animationProgress = this->animationFrame / (float)EntryAnimation(anim, 0)->frames;
		if (IsAnimationOnce(anim) == 0) {
			AdvanceMotionFrame(EntryAnimation(anim, 0), &this->animationFrame, STATE_ENTRY(this)->firstStep, FALSE);
		} else if (AdvanceMotionFrame(EntryAnimation(anim, 0), &this->animationFrame, STATE_ENTRY(this)->firstStep, TRUE)) {
			if (next >= 0) {
				this->blendFromFrame = this->animationFrame;
				this->blendProgress = STATE_ENTRY(this)->followBlendStep;
				this->blendPhase = BLENDPHASE_BLENDS;
				this->animationFrame = 0.0f;
			} else {
				this->animationDone = 1;
			}
		}
		this->poseAnimation = anim;
		this->animationFlags = GetAnimationFlags(anim);
		break;
	case BLENDPHASE_BLENDS: {
		__declspec(align(16)) D3DVECTOR4 point;
		float blend;
		switch (STATE_ENTRY(this)->followBlendKind) {
		case PlayerStateEntry::BLEND_LINEAR:
		case 1:
			blend = this->blendProgress;
			break;
		case PlayerStateEntry::BLEND_CURVE:
			this->blendCurve->GetPoint(&point, this->blendProgress);
			blend = point.y;
			break;
		}
		if (this->slopeFactor > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimationVariant(anim, 0), this->blendFromFrame, EntryAnimationVariant(anim, 1), this->blendFromFrame, this->slopeFactor);
		} else if (this->slopeFactor < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimationVariant(anim, 0), this->blendFromFrame, EntryAnimationVariant(anim, 2), this->blendFromFrame, -this->slopeFactor);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimationVariant(anim, 0), this->blendFromFrame);
		}
		if (this->slopeFactor > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f, EntryAnimationVariant(next, 1), 0.0f, this->slopeFactor);
		} else if (this->slopeFactor < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f, EntryAnimationVariant(next, 2), 0.0f, -this->slopeFactor);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f);
		}
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, this->scratchPoseA, 0.0f, this->scratchPoseB, 0.0f, blend);
		this->animationFlags = GetAnimationFlags(anim);
		this->blendProgress = STATE_ENTRY(this)->followBlendStep + this->blendProgress;
		if (this->blendProgress >= 1.0f) {
			this->blendPhase = BLENDPHASE_FOLLOWS;
			this->blendProgress = 1.0f;
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		break;
	}
	case BLENDPHASE_FOLLOWS:
		if (this->slopeFactor > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(next, 0), this->animationFrame, EntryAnimationVariant(next, 1), this->animationFrame, this->slopeFactor);
		} else if (this->slopeFactor < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(next, 0), this->animationFrame, EntryAnimationVariant(next, 2), this->animationFrame, -this->slopeFactor);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(next, 0), this->animationFrame);
		}
		if (IsAnimationOnce(next) == 0) {
			AdvanceMotionFrame(EntryAnimation(next, 0), &this->animationFrame, STATE_ENTRY(this)->followStep, FALSE);
		} else {
			this->animationDone = AdvanceMotionFrame(EntryAnimation(next, 0), &this->animationFrame, STATE_ENTRY(this)->followStep, TRUE);
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		break;
	}
	float target = this->SlopeFactor();
	if (target > this->slopeFactor) {
		this->slopeFactor = this->slopeFactor + 0.05f;
		if (this->slopeFactor > target) {
			this->slopeFactor = target;
		}
	} else if (target < this->slopeFactor) {
		this->slopeFactor = this->slopeFactor - 0.05f;
		if (this->slopeFactor < target) {
			this->slopeFactor = target;
		}
	}
}

// The same with the lean of the slide: skateLean blends the follow-up with its variant for the side.
// Address: 0x0009E5A0
// Status: matching
void CPlayer::PoseFirstThenFollowLean() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case BLENDPHASE_FIRST: {
		float * frame = &this->animationFrame;
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(anim, 0), *frame);
		if (this->skateLean > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f, EntryAnimationVariant(next, 1), 0.0f, this->skateLean);
		} else if (this->skateLean < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f, EntryAnimationVariant(next, 2), 0.0f, -this->skateLean);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimationVariant(next, 0), 0.0f);
		}
		float ratio = *frame / (float)EntryAnimation(anim, 0)->frames;
		this->animationProgress = ratio;
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, this->scratchPoseA, 0.0f, this->scratchPoseB, 0.0f, ratio);
		if (AdvanceMotionFrame(EntryAnimation(anim, 0), frame, STATE_ENTRY(this)->firstStep, TRUE)) {
			if (next >= 0) {
				this->blendPhase = BLENDPHASE_BLENDS;
				*frame = 0.0f;
			} else {
				this->animationDone = 1;
			}
		}
		this->poseAnimation = anim;
		this->animationFlags = GetAnimationFlags(anim);
		return;
	}
	case BLENDPHASE_BLENDS: {
		float * frame = &this->animationFrame;
		if (this->skateLean > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(next, 0), *frame, EntryAnimationVariant(next, 1), *frame, this->skateLean);
		} else if (this->skateLean < 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(next, 0), *frame, EntryAnimationVariant(next, 2), *frame, -this->skateLean);
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimationVariant(next, 0), *frame);
		}
		if (IsAnimationOnce(next) == 0) {
			AdvanceMotionFrame(EntryAnimation(next, 0), frame, STATE_ENTRY(this)->followStep, FALSE);
			this->poseAnimation = next;
			this->animationFlags = GetAnimationFlags(next);
			return;
		}
		this->animationDone = AdvanceMotionFrame(EntryAnimation(next, 0), frame, STATE_ENTRY(this)->followStep, TRUE);
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		return;
	}
	}
}

// Address: 0x0009E8E0
// Status: matching
void CPlayer::SetLayerAnimation(int clip, int frameCount) {
	this->layerAnimation = clip;
	this->layerFramesLeft = frameCount;
	this->layerFrame = 0.0f;
	this->layerWeight = 0;
}

// The entry of the movement table for a state
#define STATE_AT(player, id) ((player)->GetStateEntry(id))

// A graphics setting of the trail of the player
#define GIZA(x) g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_##x)

// Makes the player's pose for this frame: takes over a newly requested animation, poses it by its poseKind
// and blends it with the old pose, then lays the action, spray, layer, hold and carry animations over it
// with weights that rise and fall. The drawn angles, the looping sounds and the points of the body, the
// trail and the parts follow.
// Address: 0x0009E910
// Status: matching
void CPlayer::UpdatePose() {
	float oldFrame = this->animationFrame;
	this->animationFlags = 0;
	if (this->requestedAnimation != this->currentAnimation) {
		PoseTreeAtTime(this->models[0]->meshes, this->previousPose, 0, this->pose, 0.0f);
		BOOL keepFrame = (STATE_AT(this, this->currentAnimation)->flags & PlayerStateEntry::KEEPS_FRAME) && this->requestedAnimation == ePLAYERANIMATION_TURNROUND;
		if ((STATE_AT(this, this->currentAnimation)->flags & PlayerStateEntry::TURNS_AFTER) && !keepFrame && STATE_AT(this, this->requestedAnimation)->poseKind != 8) {
			if (this->facingBackwards != 0) {
				short * bone = (short *)this->previousPose->keys->arrays.rotation;
				if (bone != 0) {
					UINT angle = bone[1] + 0x8000 + this->angles[1];
					this->angles[1] = angle;
					this->drawAngles[1] = angle;
					bone[1] = (short)0x8000;
				}
			} else {
				short * bone = (short *)this->previousPose->keys->arrays.rotation;
				if (bone != 0) {
					UINT angle = bone[1] + this->angles[1];
					this->angles[1] = angle;
					this->drawAngles[1] = angle;
					bone[1] = 0;
				}
			}
		}
		if (STATE_AT(this, this->requestedAnimation)->flags & PlayerStateEntry::TURNS_ROUND) {
			short * bone = (short *)this->previousPose->keys->arrays.rotation;
			if (bone != 0) {
				UINT angle = bone[1] + this->angles[1];
				this->angles[1] = angle;
				this->drawAngles[1] = angle;
				bone[1] = 0;
			}
			this->speedForwards *= -1.0f;
			this->deceleration *= -1.0f;
		}
		this->blendWeight = STATE_AT(this, this->requestedAnimation)->blendStep;
		int previous = this->currentAnimation;
		if ((this->currentAnimation == ePLAYERANIMATION_SKATE && this->requestedAnimation == ePLAYERANIMATION_SKATEFAST) || (this->currentAnimation == ePLAYERANIMATION_SKATEFAST && this->requestedAnimation == ePLAYERANIMATION_SKATE)) {
			this->blendWeight = 1.0f;
		} else {
			if (!keepFrame) {
				this->animationFrame = 0.0f;
			}
			if (this->requestedAnimation == ePLAYERANIMATION_SKATEFAST) {
				this->fastSkateBlend = 1.0f;
			}
			if (this->requestedAnimation == ePLAYERANIMATION_SKATE) {
				this->fastSkateBlend = 0.0f;
			}
		}
		this->blendPhase = BLENDPHASE_FIRST;
		if (this->requestedAnimation == ePLAYERANIMATION_ROLL) {
			int speed = ABS(this->slopeAngle);
			if (speed < 0x18E3) {
				this->slopeBlend = (float)speed * 0.00015696124f;
			} else {
				this->slopeBlend = 1.0f;
			}
		}
		if (this->requestedAnimation != ePLAYERANIMATION_JUMPTURN) {
			if (STATE_AT(this, previous)->flags & PlayerStateEntry::BACKWARDS_AFTER) {
				this->facingBackwards = 1;
			} else if (STATE_AT(this, this->currentAnimation)->flags & PlayerStateEntry::FORWARDS_AFTER) {
				this->facingBackwards = 0;
			}
			if (STATE_AT(this, this->requestedAnimation)->flags & PlayerStateEntry::BACKWARDS) {
				this->facingBackwards = 1;
			} else if (STATE_AT(this, this->requestedAnimation)->flags & PlayerStateEntry::FORWARDS) {
				this->facingBackwards = 0;
			}
		}
	}
	this->animationDone = 0;
	this->currentAnimation = this->requestedAnimation;
	this->poseAnimation = -1;
	BYTE keyA;
	BYTE keyB;
	float blend;
	switch (STATE_AT(this, this->requestedAnimation)->poseKind) {
	case PlayerStateEntry::POSE_TABLE:
		this->PoseTableAnimation();
		break;
	case PlayerStateEntry::POSE_SLOPE_BLEND:
		this->PoseSlopeBlend();
		break;
	case PlayerStateEntry::POSE_SKATE:
	case PlayerStateEntry::POSE_SKATE_FAST:
		if (((this->dashTimer > 0 || this->boostTimer > 0) && this->ramTimer == 0 && this->tiredTimer == 0)) {
			this->boostPoseWeight += 0.083333336f;
			if (this->boostPoseWeight > 1.0f) {
				this->boostPoseWeight = 1.0f;
			}
		} else {
			this->boostPoseWeight -= 0.083333336f;
			if (this->boostPoseWeight < 0.0f) {
				this->boostPoseWeight = 0.0f;
			}
		}
		this->PoseSkating();
		this->PoseSkatingFast();
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, this->slowSkatePose, 0.0f, this->fastSkatePose, 0.0f, this->fastSkateBlend);
		if (this->boostPoseWeight > 0.0f && this->facingBackwards == 0) {
			this->animationFlags |= eANIMFLAG_HEADWIND;
		}
		if (this->speedForwards < 0.9259259f) {
			this->fastSkateBlend -= 0.083333336f;
			if (this->fastSkateBlend < 0.0f) {
				this->fastSkateBlend = 0.0f;
			}
			PlayerStateEntry * entry = STATE_AT(this, this->currentAnimation);
			float speed = this->animationSpeed;
			blend = (speed * entry->firstStep);
		} else {
			this->fastSkateBlend += 0.083333336f;
			if (this->fastSkateBlend > 1.0f) {
				this->fastSkateBlend = 1.0f;
			}
			if (ABS(this->stickLean) < 0.1f) {
				PlayerStateEntry * entry = STATE_AT(this, this->currentAnimation);
				float speed = this->animationSpeed;
				blend = (speed * entry->firstStep);
			} else {
				float speed = ABS(this->stickLean) + 1.0f;
				PlayerStateEntry * entry = STATE_AT(this, this->currentAnimation);
				blend = (speed * entry->firstStep);
			}
		}
		if (this->boostTimer > 0) {
			blend = 0.8f;
		} else if (this->dashTimer > 0) {
			blend = 0.65f;
		} else if (this->CountHolders() != 0 || blend > 1.0f) {
			blend = 1.0f;
		}
		keyA = g_skateSoundFramesA[(int)this->animationFrame];
		keyB = g_skateSoundFramesB[(int)this->animationFrame];
		AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_SKATE1, 0), &this->animationFrame, blend, FALSE);
		{
			int frame = (int)this->animationFrame;
			BYTE nextB = g_skateSoundFramesB[frame];
			if ((keyA == 0 && g_skateSoundFramesA[frame] == 1) || (keyB == 0 && nextB == 1)) {
				this->PlaySkateSound(0);
			}
		}
		break;
	case PlayerStateEntry::POSE_FIRST_FRAME:
		this->PoseFirstFrame();
		break;
	case PlayerStateEntry::POSE_BY_SLOPE:
		this->PoseBySlope();
		break;
	case PlayerStateEntry::POSE_SLIDE_SLOPE_UP:
		keyA = g_slideSlopeUpSoundFramesA[(int)this->animationFrame];
		keyB = g_slideSlopeUpSoundFramesB[(int)this->animationFrame];
		this->PoseSlideSlopeUp();
		{
			int frame = (int)this->animationFrame;
			BYTE nextB = g_slideSlopeUpSoundFramesB[frame];
			if ((keyA == 0 && g_slideSlopeUpSoundFramesA[frame] == 1) || (keyB == 0 && nextB == 1)) {
				this->PlaySkateSound(1);
			}
		}
		break;
	case PlayerStateEntry::POSE_SLIDE_SLOPE_DOWN:
		keyA = g_slideSlopeDownSoundFrames[(int)this->animationFrame];
		this->PoseSlideSlopeDown();
		if (keyA == 0 && g_slideSlopeDownSoundFrames[(int)this->animationFrame] == 1) {
			this->PlaySkateSound(1);
		}
		break;
	case PlayerStateEntry::POSE_EVENT:
		this->PoseEventMotion();
		break;
	case PlayerStateEntry::POSE_FIRST_THEN_FOLLOW:
		this->PoseFirstThenFollow();
		break;
	case PlayerStateEntry::POSE_FIRST_THEN_FOLLOW_SLOPE:
		this->PoseFirstThenFollowSlope();
		break;
	case PlayerStateEntry::POSE_FIRST_THEN_FOLLOW_LEAN:
		this->PoseFirstThenFollowLean();
		break;
	case PlayerStateEntry::POSE_SKATE_THEN_FOLLOW:
		keyA = g_skateSoundFramesA[(int)this->animationFrame];
		keyB = g_skateSoundFramesB[(int)this->animationFrame];
		this->PoseFirstThenFollow();
		{
			int frame = (int)this->animationFrame;
			BYTE nextB = g_skateSoundFramesB[frame];
			if ((keyA == 0 && g_skateSoundFramesA[frame] == 1) || (keyB == 0 && nextB == 1)) {
				this->PlaySkateSound(0);
			}
		}
		break;
	}

	if (this->currentAnimation == ePLAYERANIMATION_EVENT) {
		if (this->transitionWeight < 1.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->previousPose, 0.0f, this->currentPose, 0.0f, this->transitionWeight);
			this->transitionWeight = 1.0f / (this->transitionSeconds * 60.0f) + this->transitionWeight;
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->currentPose, 0.0f);
		}
	} else {
		if (this->blendWeight < 1.0f) {
			__declspec(align(16)) D3DVECTOR4 point;
			float weight;
			switch (STATE_AT(this, this->currentAnimation)->blendKind) {
			case PlayerStateEntry::BLEND_LINEAR:
			case 1:
				weight = this->blendWeight;
				break;
			case PlayerStateEntry::BLEND_CURVE:
				this->blendCurve->GetPoint(&point, this->blendWeight);
				weight = point.y;
				break;
			}
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->previousPose, 0.0f, this->currentPose, 0.0f, weight);
			this->blendWeight = STATE_AT(this, this->currentAnimation)->blendStep + this->blendWeight;
		} else {
			PoseTreeAtTime(this->models[0]->meshes, this->pose, 0, this->currentPose, 0.0f);
		}
	}

	// The model values and flags of the animation
	int animation = this->poseAnimation;
	if (animation >= 0) {
		AnimationPartRecord * frameFlags = &this->animationParts[animation];
		this->partModels[0] = frameFlags->models[0];
		this->partModels[1] = frameFlags->models[1];
		this->partModels[2] = frameFlags->models[2];
		this->animationFlags |= frameFlags->flags;
	} else {
		this->partModels[0] = ePLAYERMODEL_FACE;
		this->partModels[1] = ePLAYERMODEL_LEFTHAND;
		this->partModels[2] = ePLAYERMODEL_RIGHTHAND;
	}
	int sequence = this->EntryAnimationIndex(animation);
	for (UINT i = 0; i < this->frameFlagLists->count; i++) {
		PlayerFlagList * list = &this->frameFlagLists->lists[i];
		if (list->animation == sequence) {
			UINT frame = (UINT)this->animationFrame;
			if (frame < list->count) {
				this->partModels[0] = list->flags[frame * 4];
				this->partModels[1] = list->flags[frame * 4 + 1];
				this->partModels[2] = list->flags[frame * 4 + 2];
				this->animationFlags |= list->flags[frame * 4 + 3];
			}
		}
	}
	if (this->movementState == MOVESTATE_TALKTURN) {
		DWORD value = g_lpActMan->GetGlobal(eGLOBAL_TALKPARTMODEL0);
		if (value != 0xFFFFFFFF) {
			this->partModels[0] = g_partModel0Variants[value];
		}
		value = g_lpActMan->GetGlobal(eGLOBAL_TALKPARTMODEL1);
		if (value != 0xFFFFFFFF) {
			this->partModels[1] = g_partModel1Variants[value];
		}
		value = g_lpActMan->GetGlobal(eGLOBAL_TALKPARTMODEL2);
		if (value != 0xFFFFFFFF) {
			this->partModels[2] = g_partModel2Variants[value];
		}
	}

	// Layers of other animations, each with a weight that rises while it plays and falls after
	if (this->layersDisabled == 0) {
		int modelA = ePLAYERMODEL_FACE;
		int modelB = ePLAYERMODEL_LEFTHAND;
		int modelC = ePLAYERMODEL_RIGHTHAND;
		UINT flags = 0;
		if (this->actionFramesLeft > 0) {
			this->actionWeight += 1.0f;
			if (this->actionWeight > 1.0f) {
				this->actionWeight = 1.0f;
			}
			this->actionFramesLeft -= 1;
		} else if (this->actionWeight > 0.0f) {
			this->actionWeight -= 1.0f;
			if (this->actionWeight < 0.0f) {
				this->actionWeight = 0.0f;
			}
		}
		if (this->actionWeight > 0.0f) {
			AnimationPartRecord * frameFlags = &this->animationParts[this->actionAnimation];
			if (frameFlags->models[0] != ePLAYERMODEL_FACE) {
				modelA = frameFlags->models[0];
			}
			if (frameFlags->models[1] != ePLAYERMODEL_LEFTHAND) {
				modelB = frameFlags->models[1];
			}
			if (frameFlags->models[2] != ePLAYERMODEL_RIGHTHAND) {
				modelC = frameFlags->models[2];
			}
			flags = frameFlags->flags;
			if (IsAnimationOnce(this->actionAnimation) == 0) {
				AdvanceMotionFrame(EntryAnimation(this->actionAnimation, 0), &this->actionFrame, 0.5f, FALSE);
			} else {
				AdvanceMotionFrame(EntryAnimation(this->actionAnimation, 0), &this->actionFrame, 0.5f, TRUE);
			}
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(this->actionAnimation, 0), this->actionFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->actionWeight);
		}
		if (this->sprayPlaying != 0 || this->sprayWeight > 0.0f) {
			if (this->sprayPlaying != 0) {
				AnimationPartRecord * frameFlags = &this->animationParts[this->sprayAnimation];
				if (frameFlags->models[0] != ePLAYERMODEL_FACE) {
					modelA = frameFlags->models[0];
				}
				if (frameFlags->models[1] != ePLAYERMODEL_LEFTHAND) {
					modelB = frameFlags->models[1];
				}
				if (frameFlags->models[2] != ePLAYERMODEL_RIGHTHAND) {
					modelC = frameFlags->models[2];
				}
				flags |= frameFlags->flags;
				if (this->sprayingTag != 0) {
					this->animationFlags |= eANIMFLAG_SPRAYTAG;
				} else {
					this->animationFlags |= eANIMFLAG_SPRAYAIR;
				}
				this->sprayWeight += 0.083333336f;
				if (this->sprayWeight > 1.0f) {
					this->sprayWeight = 1.0f;
				}
				if (AdvanceMotionFrame(EntryAnimation(this->sprayAnimation, 0), &this->sprayFrame, 0.5f, TRUE)) {
					this->sprayingTag = 0;
					this->sprayPlaying = 0;
					this->tagOutline = 0;
				}
			} else {
				this->sprayWeight -= 0.083333336f;
				if (this->sprayWeight < 0.0f) {
					this->sprayWeight = 0.0f;
				}
			}
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(this->sprayAnimation, 0), this->sprayFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->sprayWeight);
		}
		if (this->layerFramesLeft > 0) {
			this->layerWeight += 0.083333336f;
			if (this->layerWeight > 1.0f) {
				this->layerWeight = 1.0f;
			}
			this->layerFramesLeft -= 1;
		} else if (this->layerWeight > 0.0f) {
			this->layerWeight -= 0.083333336f;
			if (this->layerWeight < 0.0f) {
				this->layerWeight = 0.0f;
			}
		}
		if (this->layerWeight > 0.0f) {
			AnimationPartRecord * frameFlags = &this->animationParts[this->layerAnimation];
			if (frameFlags->models[0] != ePLAYERMODEL_FACE) {
				modelA = frameFlags->models[0];
			}
			if (frameFlags->models[1] != ePLAYERMODEL_LEFTHAND) {
				modelB = frameFlags->models[1];
			}
			if (frameFlags->models[2] != ePLAYERMODEL_RIGHTHAND) {
				modelC = frameFlags->models[2];
			}
			flags |= frameFlags->flags;
			if (IsAnimationOnce(this->layerAnimation) == 0) {
				AdvanceMotionFrame(EntryAnimation(this->layerAnimation, 0), &this->layerFrame, 0.5f, FALSE);
			} else {
				AdvanceMotionFrame(EntryAnimation(this->layerAnimation, 0), &this->layerFrame, 0.5f, TRUE);
			}
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(this->layerAnimation, 0), this->layerFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->layerWeight);
		}
		if (this->CountHolders() != 0) {
			this->holdLayerWeight += 0.083333336f;
			if (this->holdLayerWeight > 1.0f) {
				this->holdLayerWeight = 1.0f;
			}
		} else {
			this->holdLayerWeight -= 0.083333336f;
			if (this->holdLayerWeight < 0.0f) {
				this->holdLayerWeight = 0.0f;
			}
		}
		if (this->holdLayerWeight > 0.0f) {
			if (this->animationParts[ePLAYERMOTION_HOLD].models[0] != ePLAYERMODEL_FACE) {
				modelA = this->animationParts[ePLAYERMOTION_HOLD].models[0];
			}
			if (this->animationParts[ePLAYERMOTION_HOLD].models[1] != ePLAYERMODEL_LEFTHAND) {
				modelB = this->animationParts[ePLAYERMOTION_HOLD].models[1];
			}
			if (this->animationParts[ePLAYERMOTION_HOLD].models[2] != ePLAYERMODEL_RIGHTHAND) {
				modelC = this->animationParts[ePLAYERMOTION_HOLD].models[2];
			}
			flags |= this->animationParts[ePLAYERMOTION_HOLD].flags;
			AdvanceMotionFrame(EntryAnimation(ePLAYERMOTION_HOLD, 0), &this->holdLayerFrame, 0.5f, FALSE);
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(ePLAYERMOTION_HOLD, 0), this->holdLayerFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->holdLayerWeight);
		}
		if (this->carryAnimation > 0) {
			switch (this->currentAnimation) {
			case ePLAYERANIMATION_STANDWITHBALL:
			case ePLAYERANIMATION_IDLEWITHBALL:
			case ePLAYERANIMATION_CATCHBALL1:
			case ePLAYERANIMATION_CATCHBALL2:
			case ePLAYERANIMATION_TAKEBALL:
				break;
			default: {
				AnimationPartRecord * frameFlags = &this->animationParts[this->carryAnimation];
				if (frameFlags->models[0] != ePLAYERMODEL_FACE) {
					modelA = frameFlags->models[0];
				}
				if (frameFlags->models[1] != ePLAYERMODEL_LEFTHAND) {
					modelB = frameFlags->models[1];
				}
				if (frameFlags->models[2] != ePLAYERMODEL_RIGHTHAND) {
					modelC = frameFlags->models[2];
				}
				flags |= frameFlags->flags;
				if (IsAnimationOnce(this->carryAnimation) == 0) {
					AdvanceMotionFrame(EntryAnimation(this->carryAnimation, 0), &this->carryFrame, 0.5f, FALSE);
				} else if (AdvanceMotionFrame(EntryAnimation(this->carryAnimation, 0), &this->carryFrame, 0.5f, TRUE)) {
					this->carryAnimation = ePLAYERMOTION_CARRYBALL;
					this->carryFrame = 0.0f;
				}
				PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, EntryAnimation(this->carryAnimation, 0), this->carryFrame);
				break;
			}
			}
		}
		if (modelA != ePLAYERMODEL_FACE) {
			this->partModels[0] = modelA;
		}
		if (modelB != ePLAYERMODEL_LEFTHAND) {
			this->partModels[1] = modelB;
		}
		if (modelC != ePLAYERMODEL_RIGHTHAND) {
			this->partModels[2] = modelC;
		}
		this->animationFlags |= flags;
	}

	// The angles follow their targets
	this->drawAngles[0] = TurnAngle(this->drawAngles[0], this->angles[0], ABS(AngleDiff(this->drawAngles[0], this->angles[0])) / 5);
	this->drawAngles[1] = TurnAngle(this->drawAngles[1], this->angles[1], 0x71C);
	this->drawAngles[2] = TurnAngle(this->drawAngles[2], this->angles[2], ABS(AngleDiff(this->drawAngles[2], this->angles[2])) / 5);

	// The sounds of the movement flags
	if (this->animationFlags & (eANIMFLAG_GRIND1 | eANIMFLAG_GRIND0)) {
		UINT id = (UINT)this->railFlags >> 16;
		if (this->grindLoopSound < 0) {
			this->grindLoopSound = this->StartGrindLoop(id);
			this->grindLoopKind = id;
		} else if (this->grindLoopKind != id) {
			StopSound(this->grindLoopSound);
			this->grindLoopSound = this->StartGrindLoop(id);
			this->grindLoopKind = id;
		} else if (IsSoundPlaying(this->grindLoopSound) != 0) {
			SetSoundPosition3D(this->grindLoopSound, &this->position);
		} else {
			this->grindLoopSound = this->StartGrindLoop(this->grindLoopKind);
		}
	} else if (this->grindLoopSound >= 0) {
		StopSound(this->grindLoopSound);
		this->grindLoopSound = -1;
	}
	this->FollowFallVoice();
	if ((this->animationFlags & eANIMFLAG_TIRED) && this->stamina < this->stats->tiredStamina) {
		if (this->tiredLoopSound < 0) {
			this->tiredLoopSound = this->StartTiredLoop();
		} else if (IsSoundPlaying(this->tiredLoopSound) != 0) {
			SetSoundPosition3D(this->tiredLoopSound, &this->position);
		} else {
			this->tiredLoopSound = this->StartTiredLoop();
		}
	} else if (this->tiredLoopSound >= 0) {
		StopSound(this->tiredLoopSound);
		this->tiredLoopSound = -1;
	}
	if ((this->animationFlags & eANIMFLAG_VOICE) && oldFrame < this->stats->voiceSeconds * 30.0f && this->stats->voiceSeconds * 30.0f <= this->animationFrame) {
		this->PlayAnimationVoice();
	}
	if (this->animationLocked != 0 && this->animationDone != 0) {
		this->animationLocked = 0;
	}

	// The pose is drawn once to place the bones, then the points of the player follow them
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateX(this->drawAngles[0]);
	RotateZ(this->drawAngles[2]);
	RotateY(this->drawAngles[1] + 0x8000);
	this->models[0]->Animate(this->pose, 0.0f);
	PopMatrix();
	for (UINT i = 0; i < 0x15; i++) {
		PushIdentityMatrix();
		UINT mesh = this->attachPoints[i].mesh;
		this->models[0]->LoadMeshMatrix(mesh);
		TransformVertex(&this->attachPointsWorld[i].x, &this->attachPoints[i].position.x);
		if (i == 0xB) {
			D3DVECTOR up;
			up.x = 0.0f;
			up.y = 1.0f;
			up.z = 0.0f;
			TransformNormal(&this->upDirection.x, &up.x);
		}
		PopMatrix();
	}

	// The trail: its direction and length from the last position, and the shape that follows the speed
	float giza = 0.0f;
	float shrink = 1.0f;
	float growth = 1.0f;
	vDiff(&this->moveVector, &this->position, &this->lastPosition);
	this->moveLength = vNorm(&this->moveVector);
	if (this->moveLength > 0.0f) {
		vNormalized(&this->moveVector, &this->moveVector);
	} else {
		this->moveVector.x = 0.0f;
		this->moveVector.y = 0.0f;
		this->moveVector.z = 0.0f;
	}
	switch (STATE_AT(this, this->currentAnimation)->trailKind) {
	case PlayerStateEntry::TRAIL_NO:
		giza = 0.0f;
		shrink = GIZA(NO_T);
		break;
	case PlayerStateEntry::TRAIL_SPEED:
		if (this->speedForwards < this->stats->move[0].trickJumpThresh) {
			giza = 0.0f;
		} else {
			giza = GIZA(SPEED_R) * this->moveLength * this->moveLength;
		}
		shrink = GIZA(SPEED_S);
		growth = GIZA(SPEED_T);
		break;
	case PlayerStateEntry::TRAIL_GRIND:
		if (this->speedForwards < this->stats->move[0].trickJumpThresh) {
			giza = 0.0f;
		} else {
			giza = GIZA(GRIND_R) * this->moveLength * this->moveLength;
		}
		shrink = GIZA(GRIND_S);
		growth = GIZA(GRIND_T);
		break;
	case PlayerStateEntry::TRAIL_NORMAL:
		giza = GIZA(NORMAL_R) * this->moveLength * this->moveLength;
		shrink = GIZA(NORMAL_S);
		growth = GIZA(NORMAL_T);
		break;
	case PlayerStateEntry::TRAIL_SDASH:
		giza = GIZA(SDASH_R) * this->moveLength * this->moveLength;
		shrink = GIZA(SDASH_S);
		growth = GIZA(SDASH_T);
		break;
	}
	if (this->streakIntensity > giza) {
		this->streakIntensity -= shrink;
		if (this->streakIntensity < giza) {
			this->streakIntensity = giza;
		}
	}
	if (this->streakIntensity < giza) {
		this->streakIntensity = growth + this->streakIntensity;
		if (this->streakIntensity > giza) {
			this->streakIntensity = giza;
		}
	}

	// Places the parts of parts on their owners (eight points, then the node of the part)
	PushMatrix();
	for (UINT part = 0; part < 10; part++) {
		if (this->partObjects[part] != 0 && this->parts[part].shown != 0) {
			for (UINT bone = 0; bone < 8; bone++) {
				if (this->parts[part].bones[bone].enabled != 0) {
					D3DVECTOR4 vertex;
					this->models[this->modelIndex]->LoadMeshMatrix(this->parts[part].bones[bone].node);
					TransformVertex(&vertex.x, this->parts[part].bones[bone].position);
					vertex.w = this->parts[part].bones[bone].radius;
					this->partObjects[part]->AddSphere(&vertex.x);
				}
			}
			this->models[this->modelIndex]->LoadMeshMatrix(this->parts[part].node);
			this->partObjects[part]->StepNodes();
		}
	}
	PopMatrix();

	// The tag outline, light and wetness values for the model
	this->backTagOwner = 1.75f;
	this->modelShaderValue3 = 1.75f;
	this->backTagFade = 0.0f;
	this->modelShaderValue1 = 0.0f;
	if (this->hasBackTag != 0) {
		CSysTagManagerChild * tag = g_lpTagManager.FindTag(this->backTagId);
		if (tag != 0) {
			this->backTagFade = 1.0f - tag->stamina / tag->maxStamina;
			this->backTagOwner = (float)(tag->frontTagState & 7) * 0.25f;
		}
	}
	this->region = g_stageRegions.FindRegion(&this->position, this->region);
	this->lightValue = g_stageRegions.GetLightValue(&this->position, this->region);
}

// Address: 0x0020E740
BYTE g_skateSoundFramesA[0x1C] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// Address: 0x0020E75C
BYTE g_skateSoundFramesB[0x1C] = { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

// Address: 0x0020E778
BYTE g_slideSlopeUpSoundFramesA[0x1C] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// Address: 0x0020E794
BYTE g_slideSlopeUpSoundFramesB[0x1C] = { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

// Address: 0x0020E7B0
BYTE g_slideSlopeDownSoundFrames[0x1C] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

// The points of two curves from 0 to 1, one that slows down and one that speeds up; nothing reads them
// Address: 0x0020E7D0
float g_unusedEaseOutPoints[11][3] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.184f, 0.0f, 0.0f }, { 0.35f, 0.0f, 0.0f }, { 0.5f, 0.0f, 0.0f },
	{ 0.629f, 0.0f, 0.0f }, { 0.741f, 0.0f, 0.0f }, { 0.833f, 0.0f, 0.0f }, { 0.905f, 0.0f, 0.0f },
	{ 0.958f, 0.0f, 0.0f }, { 0.99f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }
};

// Address: 0x0020E858
float g_unusedEaseInPoints[11][3] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.01f, 0.0f, 0.0f }, { 0.027f, 0.0f, 0.0f }, { 0.064f, 0.0f, 0.0f },
	{ 0.121f, 0.0f, 0.0f }, { 0.199f, 0.0f, 0.0f }, { 0.301f, 0.0f, 0.0f }, { 0.43f, 0.0f, 0.0f },
	{ 0.588f, 0.0f, 0.0f }, { 0.777f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }
};

// Address: 0x0020E8DC
UINT g_partModel0Variants[4] = {
	ePLAYERMODEL_FACE, ePLAYERMODEL_FACESHUTEYES, ePLAYERMODEL_FACESMILE, ePLAYERMODEL_FACEGRIMACE
};

// Address: 0x0020E8EC
UINT g_partModel1Variants[4] = {
	ePLAYERMODEL_LEFTHAND, ePLAYERMODEL_LEFTHANDOPEN, ePLAYERMODEL_LEFTHANDFIST, 8
};

// Address: 0x0020E8FC
UINT g_partModel2Variants[4] = {
	ePLAYERMODEL_RIGHTHAND, ePLAYERMODEL_RIGHTHANDOPEN, ePLAYERMODEL_RIGHTHANDFIST, ePLAYERMODEL_RIGHTHANDCAN
};

/* JSRF Decompilation: JSRF/Player/PlayerAnimation.cpp
The object after PlayerItems: the order the compiler emits PlayerItems in ends there.
*/

#include "PlayerItems.hpp"
#include "../Event/PlayerCameraModes.hpp" // TurnAngle
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))
void __stdcall UpdatePointSprite(int point);

// Draw phase 7 gets the distance (z) of the point for the sort, phase 8 marks
// the point as drawn.
// Address: 0x0009CBE0
// Status: matching
void CPointSprite::DrawListDefault(unsigned phase) {
	switch (phase) {
	case 7: {
		PushMatrix();
		D3DVECTOR4 position;
		TranslateCoord(&g_pointRegistry.FindPoint(this->point)->position.x);
		TransformVertex(&position.x, NULL);
		this->m_fZ = position.z;
		PopMatrix();
		break;
	}
	case 8:
		UpdatePointSprite(this->point);
		break;
	}
}

// Gets the files of the character from the current player file: the 13 models
// (0), the giza model (2), the shadow model (1), the ten models of the parts (3,
// each made a CClothGrid and given the settings of its part), the 329 files
// of type 4 and the four of type 8; then makes the poses of the animation
// 0xD8 (0xDA when the character has none) that the skating states play
// (pose, currentPose, previousPose and the scratch poses up to 0x9BC) and puts the first of
// them on the model.
// Address: 0x0009CC40
// Status: matching
// Each field reads the part through this->parts again: the stores into the grid can alias
// the player's part pointer, so parts is reloaded after each store.
void CPlayer::LoadCharacterFiles(UINT charId) {
	UINT i = 0;
	CLayeredModel ** file = this->models;
	do {
		*file = (CLayeredModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 0, i);
		i++;
		file++;
	} while (i < 13);
	this->gizaModel = (CGizaModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 2, 0);
	this->shadowModel = (CShadowModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 1, 0);
	for (UINT part = 0; part < 10; part++) {
		CModel * model = (CModel *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 3, part);
		if (model != NULL) {
			this->partObjects[part] = new CClothGrid(model);
			if (this->partObjects[part] != NULL) {
				this->partObjects[part]->MakeGrid();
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
		*many = (Motion *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 4, i);
		i++;
		many++;
	} while (i < 0x149);
	i = 0;
	CameraAnim ** also = this->cameraAnimations;
	do {
		*also = (CameraAnim *)FileGet(eFILETYPE_CURRENT_PLAYER, charId, 8, i);
		i++;
		also++;
	} while (i < 4);
	Motion * animation = EntryAnimation(0xD8, 1);
	if (animation == NULL) {
		animation = EntryAnimation(0xDA, 1);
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
#undef PART_AT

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

// Every 60 frames of frameCounter the first of the three values at 0xF8C falls
// back from 1 to 2 for the frames 0-5 and 21-25 of the second (a blink).
// Address: 0x0009CFF0
// Status: matching
void CPlayer::Blink() {
	if (this->partModels[0] == 1) {
		UINT phase = this->frameCounter % 0x3C;
		if (phase <= 5) {
			this->partModels[0] = 2;
		}
		if (phase >= 0x15 && phase <= 0x19) {
			this->partModels[0] = 2;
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
		AdvanceMotionFrame(EntryAnimation(0x4C, 0), &this->animationFrame, GetStateEntry(this->currentAnimation)->firstStep, FALSE);
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x4C, 0), this->animationFrame);
		this->poseAnimation = 0x4C;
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
	AdvanceMotionFrame(EntryAnimation(0xE, 0), &this->animationFrame, GetStateEntry(this->currentAnimation)->firstStep, FALSE);
	PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0xE, 0), this->animationFrame, EntryAnimation(0xF, 0), this->animationFrame, this->slopeBlend);
	this->poseAnimation = 0xE;
	this->animationFlags = 0;
}

// Address: 0x0009D260
// Status: matching
void CPlayer::PoseSkating() {
	if (this->facingBackwards != 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->slowSkatePose, 0, EntryAnimation(0x49, 0), this->animationFrame);
		this->animationFlags = 0;
		this->poseAnimation = 0x49;
		return;
	}
	if (this->speedForwards < 0.46296296f) {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(4, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(6, 0), this->animationFrame);
	} else if (this->speedForwards < 0.9259259f) {
		float blend = (this->speedForwards - 0.46296296f) * 2.16f;
		PoseTreeBlend(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(4, 0), this->animationFrame, EntryAnimation(5, 0), this->animationFrame, blend);
		PoseTreeBlend(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(6, 0), this->animationFrame, EntryAnimation(7, 0), this->animationFrame, blend);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(5, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(7, 0), this->animationFrame);
	}
	this->poseAnimation = 3;
	int lower;
	int upper;
	float blend;
	if (this->speedForwards < 0.23148148f) {
		lower = 0;
		upper = 0;
		this->poseAnimation = 0;
		blend = 0.0f;
	} else if (this->speedForwards < 0.46296296f) {
		blend = (this->speedForwards - 0.23148148f) * 4.32f;
		lower = 0;
		upper = 1;
		this->poseAnimation = 0;
	} else if (this->speedForwards < 0.9259259f) {
		blend = (this->speedForwards - 0.46296296f) * 2.16f;
		lower = 1;
		upper = 2;
	} else if (this->speedForwards < 1.1574074f) {
		blend = (this->speedForwards - 0.9259259f) * 4.32f;
		lower = 2;
		upper = 3;
	} else {
		lower = 3;
		upper = 3;
		blend = 0.0f;
	}
	PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, EntryAnimation(lower, 0), this->animationFrame, EntryAnimation(upper, 0), this->animationFrame, blend);
	if (this->boostPoseWeight > 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, EntryAnimation(8, 0), this->animationFrame, this->boostPoseWeight);
		this->poseAnimation = 8;
	}
	if (this->stickLean >= 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, this->scratchPoseA, 0.0f, this->stickLean);
	} else if (this->stickLean < 0.0f) {
		PoseTreeBlend(this->models[0]->meshes, this->slowSkatePose, 0, this->slowSkatePose, 0.0f, this->scratchPoseB, 0.0f, -this->stickLean);
	}
	this->animationFlags = 0;
}

// The animationFlags reset is written once after the if/else: VC7 duplicates it into
// both return paths and keeps the zero in ebx for the whole function (pushes of
// every 0 and 0.0f argument). Written in each path with an early return, every
// zero is an immediate instead.
// Address: 0x0009D5E0
// Status: matching
void CPlayer::PoseSkatingFast() {
	if (this->facingBackwards != 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->fastSkatePose, 0, EntryAnimation(0x49, 0), this->animationFrame);
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, EntryAnimation(5, 0), this->animationFrame);
		PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseB, 0, EntryAnimation(7, 0), this->animationFrame);
		int lower;
		int upper;
		float blend;
		if (this->speedForwards < 0.46296296f) {
			lower = 2;
			upper = 2;
			blend = 0.0f;
		} else if (this->speedForwards < 1.1574074f) {
			blend = (this->speedForwards - 0.46296296f) * 1.44f;
			lower = 2;
			upper = 3;
		} else {
			lower = 3;
			upper = 3;
			blend = 0.0f;
		}
		PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, EntryAnimation(lower, 0), this->animationFrame, EntryAnimation(upper, 0), this->animationFrame, blend);
		if (this->boostPoseWeight > 0.0f) {
			PoseTreeBlend(this->models[0]->meshes, this->fastSkatePose, 0, this->fastSkatePose, 0.0f, EntryAnimation(8, 0), this->animationFrame, this->boostPoseWeight);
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
			PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x70, 0), this->slopeRatio);
			this->animationFlags = 0;
			this->poseAnimation = 0x70;
			return;
		}
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x6F, 0), this->slopeRatio);
		this->animationFlags = 0;
		this->poseAnimation = 0x6F;
		return;
	}
	if (this->slopeAngle < 0) {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x41, 0), this->slopeRatio);
		this->animationFlags = 0;
		this->poseAnimation = 0x41;
		return;
	}
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x40, 0), this->slopeRatio);
	this->animationFlags = 0;
	this->poseAnimation = 0x40;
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
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0, 0), this->animationFrame);
		this->poseAnimation = 0;
	} else if (turn < 0x6AAA) {
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0, 0), this->animationFrame, EntryAnimation(0x78, 0), this->animationFrame, (float)(turn - 0x4000) * 9.155832e-05f);
		this->poseAnimation = turn < 0x5555 ? 0 : 0x78;
	} else {
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x78, 0), this->animationFrame);
		this->poseAnimation = 0x78;
	}
	AdvanceMotionFrame(EntryAnimation(0, 0), &this->animationFrame, rate, FALSE);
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
	PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(0x79, 0), this->animationFrame);
	AdvanceMotionFrame(EntryAnimation(0x79, 0), &this->animationFrame, rate, FALSE);
	this->poseAnimation = 0x79;
	this->animationFlags = 0;
}

// Each outcome sets all of its fields: VC7 hoists the pair common to both
// outcomes of AdvanceMotionFrame above the branch, emits it reversed, and pops edi
// before it.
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

// The phase of the entry of currentAnimation: 0 plays the first animation of the
// entry and starts the blend, 1 blends into the following one with the curve of blendCurve,
// 2 plays it. The original allocates edi to the first animation and ebx to the following
// one, and spills the latter to [esp + 0x1c] while the frame pointer takes its register in
// state 0. That needs state 2 written with one tail after its if/else: VC7 copies the tail
// into both paths itself but counts the uses of `next` once, so `next` weighs less than
// state 0's `frame`. With the tail written in each path ours kept `next` in a register.
// The 16-byte aligned point is why the original has a frame pointer. If the animation kind of
// the entry is neither 0, 1 nor 2 the blend is uninitialized (original defect).
// The curve kind is a switch (case 2 laid out before cases 0 and 1, as in the original),
// and `next >= 0` is the then-branch.
// Address: 0x0009DC60
// Status: matching
void CPlayer::PoseFirstThenFollow() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case 2: {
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
	case 1: {
		__declspec(align(16)) D3DVECTOR4 point;
		float blend;
		switch (STATE_ENTRY(this)->followBlendKind) {
		case 0:
		case 1:
			blend = this->blendProgress;
			break;
		case 2:
			this->blendCurve->GetPoint(&point, this->blendProgress);
			blend = point.y;
			break;
		}
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(anim, 0), this->blendFromFrame, EntryAnimation(next, 0), 0.0f, blend);
		this->animationFlags = GetAnimationFlags(anim);
		this->blendProgress = STATE_ENTRY(this)->followBlendStep + this->blendProgress;
		if (this->blendProgress >= 1.0f) {
			this->blendPhase = 2;
			this->blendProgress = 1.0f;
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		return;
	}
	case 0: {
		float * frame = &this->animationFrame;
		PoseTreeAtTime(this->models[0]->meshes, this->currentPose, 0, EntryAnimation(anim, 0), *frame);
		this->animationProgress = *frame / (float)EntryAnimation(anim, 0)->frames;
		if (IsAnimationOnce(anim) == 0) {
			AdvanceMotionFrame(EntryAnimation(anim, 0), frame, STATE_ENTRY(this)->firstStep, FALSE);
		} else if (AdvanceMotionFrame(EntryAnimation(anim, 0), frame, STATE_ENTRY(this)->firstStep, TRUE)) {
			if (next >= 0) {
				this->blendFromFrame = *frame;
				this->blendProgress = STATE_ENTRY(this)->followBlendStep;
				this->blendPhase = 1;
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

// PoseFirstThenFollow with the lean of the slope (slopeFactor, smoothed toward SlopeFactor at the end)
// blended into each pose by EntryAnimationVariant (1 uphill, 2 downhill).
// The animation frame is the member written at each use, not a `float * frame` local as in
// PoseFirstThenFollow. With the local, VC7 keeps next in a register through state 0 and addresses
// the frame as [esi + 0xE80]; with the member, &animationFrame takes edi in state 0 and next is
// spilled there (stored at [esp + 0x1c] before the switch), as in the original.
// Address: 0x0009DF80
// Status: matching
void CPlayer::PoseFirstThenFollowSlope() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case 0:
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
				this->blendPhase = 1;
				this->animationFrame = 0.0f;
			} else {
				this->animationDone = 1;
			}
		}
		this->poseAnimation = anim;
		this->animationFlags = GetAnimationFlags(anim);
		break;
	case 1: {
		__declspec(align(16)) D3DVECTOR4 point;
		float blend;
		switch (STATE_ENTRY(this)->followBlendKind) {
		case 0:
		case 1:
			blend = this->blendProgress;
			break;
		case 2:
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
			this->blendPhase = 2;
			this->blendProgress = 1.0f;
		}
		this->poseAnimation = next;
		this->animationFlags = GetAnimationFlags(next);
		break;
	}
	case 2:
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

// The same with the lean of the slide: skateLean is blended into the pose of the following
// animation (state 1) or into scratchPoseB (state 0), then both poses into currentPose.
// Address: 0x0009E5A0
// Status: matching
void CPlayer::PoseFirstThenFollowLean() {
	int anim = STATE_ENTRY(this)->firstAnimation;
	int next = STATE_ENTRY(this)->followAnimation;
	switch (this->blendPhase) {
	case 0: {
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
				this->blendPhase = 1;
				*frame = 0.0f;
			} else {
				this->animationDone = 1;
			}
		}
		this->poseAnimation = anim;
		this->animationFlags = GetAnimationFlags(anim);
		return;
	}
	case 1: {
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

// Graphics settings of the trail of the player (GST_GIZA_*, eGRAPHICSSETTINGTYPE)
#define GIZA(x) g_graphicsSettings.getGraphicsSetting((eGRAPHICSSETTINGTYPE)(x))

// Updates the player's pose each frame. First, when the state changes (requestedAnimation differs from
// the current currentAnimation): the bookkeeping of the turn (the root bone's angle moves into
// angleY, the speeds flip), the mirror of the state and the blend into the new state. Then
// the update function of the state (the first value of the table entry) runs: 3 and 4
// (skating, with the lean of speed and boost), 9, 10 and 13 check the frame
// tables at 0x0020E740-0x0020E7CB for a rise from 0 to 1 and start PlaySkateSound. Then the
// pose is made (the blend of the state's animation into the previous pose, the
// animation flags of the frame), the layers of other animations are added with weights
// that rise and fall (IsAnimationOnce: played once or looping; EntryAnimation: the animation for
// the tired or the fresh player): actionAnimation and actionFramesLeft, sprayPlaying (a tag spray, ends by
// itself), layerAnimation, the lean of CountHolders, carryAnimation. The three model values and the
// flags that the layers carry are applied last. The angles follow their targets, the sounds
// start and stop, the bones of the pose are copied into attachPointsWorld, the trail shape follows
// the speed (streakIntensity) and the parts of parts are placed on their owners.
// The original has a 16-byte aligned frame (the point of the curve at blendCurve, as in
// PoseFirstThenFollow), and keeps the default of the animation flags in locals (1, 5 and 9 mean none).
// The turn-around test reads currentAnimation itself in both halves: written on the local
// `previous`, VC7 knows the second half (previous == 7) fails after previous == 6 and
// threads that edge past it, which moves the second half and the store of 1.0 to the end
// of the block. The switch cases are in the original's layout order (2 after 3 and 4,
// 6, 7 and 12 after 11). In the two `animationSpeed * firstStep` paths of states 3 and 4 the
// table entry is a local taken before the product: each path keeps its own call of
// GetStateEntry and loads animationSpeed after it, and both jump into the fmul [eax + 4] of the
// lean path. The curve kind is a switch and the frame flags test has `animation >= 0`
// as the then-branch (the original's block order).
// The flag list loop is a `for` that indexes the lists of frameFlagLists in the body: VC7 reloads
// frameFlagLists for the bottom test and starts its pointer after the guard; a walking pointer
// in a do/while hoists &count instead, and that also cost the second half its ebx zero.
// The parts of parts are indexed, the owners walked by a
// pointer. Several tests are written in the original's block order (sprayingTag != 0, the
// sound handle cases, the stamina case written twice so VC7 cross-jumps the
// StartTiredLoop call, `speedForwards < thresh` first); the handle is reread from the member
// (one load before the branch), and the frame limit is written at both uses (kept on the FPU).
// The owners of the parts loop are indexed, not walked: the compiler's own pointer gets its
// zero between the lea and the spill, as the original. The point loop before it is a do/while
// with `offset` in the first expression only: those two set the base/index order of the point
// loop and the parts loop, which flip at different thresholds of one counter upstream.
// `(this->animationSpeed * 1.0f)` in the two plain blend paths emits no code: the constant folds
// away and leaves a pseudo-op (0x267, no bytes, inferred to be a float conversion). The paths
// merge before it, so the block starts with that pseudo-op and the fmul. Those two fill the
// cycle's issue slots, the load of the timer is issued alone, and only then does
// `mov eax,[esi+0xE60]; cmp eax,ebx` fold back into `cmp [esi+0xE60],ebx`. Without the factor the load pairs with the fmul and stays split.
// `(x + 0.0f)` and `(1.0f * x)` match too, while `x * 1.0f * k` and `1.0f * x * k` without the parentheses do not.
// Address: 0x0009E910
// Status: matching
// Quality: stand-in (the attach points reached by raw byte offsets, the carry frame set to 0 as an int, a factor of 1.0f and a declspec-aligned local that only schedule the code, and a goto into a case)
void CPlayer::UpdatePose() {
	float oldFrame = this->animationFrame;
	this->animationFlags = 0;
	if (this->requestedAnimation != this->currentAnimation) {
		PoseTreeAtTime(this->models[0]->meshes, this->previousPose, 0, this->pose, 0.0f);
		BOOL keepFrame = (STATE_AT(this, this->currentAnimation)->flags & 1) && this->requestedAnimation == 0x11;
		if ((STATE_AT(this, this->currentAnimation)->flags & 2) && !keepFrame && STATE_AT(this, this->requestedAnimation)->poseKind != 8) {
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
		if (STATE_AT(this, this->requestedAnimation)->flags & 0x40) {
			short * bone = (short *)this->previousPose->keys->arrays.rotation;
			if (bone != 0) {
				UINT angle = bone[1] + this->angles[1];
				this->angles[1] = angle;
				this->drawAngles[1] = angle;
				bone[1] = 0;
			}
			this->speedForwards = this->speedForwards * -1.0f;
			this->deceleration = this->deceleration * -1.0f;
		}
		this->blendWeight = STATE_AT(this, this->requestedAnimation)->blendStep;
		int previous = this->currentAnimation;
		if ((this->currentAnimation == 6 && this->requestedAnimation == 7) || (this->currentAnimation == 7 && this->requestedAnimation == 6)) {
			this->blendWeight = 1.0f;
		} else {
			if (!keepFrame) {
				this->animationFrame = 0.0f;
			}
			if (this->requestedAnimation == 7) {
				this->fastSkateBlend = 1.0f;
			}
			if (this->requestedAnimation == 6) {
				this->fastSkateBlend = 0.0f;
			}
		}
		this->blendPhase = 0;
		if (this->requestedAnimation == 4) {
			int speed = ABS(this->slopeAngle);
			if (speed < 0x18E3) {
				this->slopeBlend = (float)speed * 0.00015696124f;
			} else {
				this->slopeBlend = 1.0f;
			}
		}
		if (this->requestedAnimation != 0x13) {
			if (STATE_AT(this, previous)->flags & 8) {
				this->facingBackwards = 1;
			} else if (STATE_AT(this, this->currentAnimation)->flags & 0x20) {
				this->facingBackwards = 0;
			}
			if (STATE_AT(this, this->requestedAnimation)->flags & 4) {
				this->facingBackwards = 1;
			} else if (STATE_AT(this, this->requestedAnimation)->flags & 0x10) {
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
	case 0:
		this->PoseTableAnimation();
		break;
	case 1:
		this->PoseSlopeBlend();
		break;
	case 3:
	case 4:
		if (((this->dashTimer > 0 || this->boostTimer > 0) && this->ramTimer == 0 && this->tiredTimer == 0)) {
			this->boostPoseWeight = this->boostPoseWeight + 0.083333336f;
			if (this->boostPoseWeight > 1.0f) {
				this->boostPoseWeight = 1.0f;
			}
		} else {
			this->boostPoseWeight = this->boostPoseWeight - 0.083333336f;
			if (this->boostPoseWeight < 0.0f) {
				this->boostPoseWeight = 0.0f;
			}
		}
		this->PoseSkating();
		this->PoseSkatingFast();
		PoseTreeBlend(this->models[0]->meshes, this->currentPose, 0, this->slowSkatePose, 0.0f, this->fastSkatePose, 0.0f, this->fastSkateBlend);
		if (this->boostPoseWeight > 0.0f && this->facingBackwards == 0) {
			this->animationFlags = this->animationFlags | 0x4000;
		}
		if (this->speedForwards < 0.9259259f) {
			this->fastSkateBlend = this->fastSkateBlend - 0.083333336f;
			if (this->fastSkateBlend < 0.0f) {
				this->fastSkateBlend = 0.0f;
			}
			PlayerStateEntry * entry = STATE_AT(this, this->currentAnimation);
			blend = ((this->animationSpeed * 1.0f) * entry->firstStep);
		} else {
			this->fastSkateBlend = this->fastSkateBlend + 0.083333336f;
			if (this->fastSkateBlend > 1.0f) {
				this->fastSkateBlend = 1.0f;
			}
			if (ABS(this->stickLean) < 0.1f) {
				PlayerStateEntry * entry = STATE_AT(this, this->currentAnimation);
				blend = ((this->animationSpeed * 1.0f) * entry->firstStep);
			} else {
				float lean = ABS(this->stickLean);
				blend = ((lean + 1.0f) * STATE_AT(this, this->currentAnimation)->firstStep);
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
		AdvanceMotionFrame(EntryAnimation(0, 0), &this->animationFrame, blend, FALSE);
		goto checkKeys;
	case 2:
		this->PoseFirstFrame();
		break;
	case 5:
		this->PoseBySlope();
		break;
	case 9:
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
	case 10:
		keyA = g_slideSlopeDownSoundFrames[(int)this->animationFrame];
		this->PoseSlideSlopeDown();
		if (keyA == 0 && g_slideSlopeDownSoundFrames[(int)this->animationFrame] == 1) {
			this->PlaySkateSound(1);
		}
		break;
	case 11:
		this->PoseEventMotion();
		break;
	case 6:
		this->PoseFirstThenFollow();
		break;
	case 7:
		this->PoseFirstThenFollowSlope();
		break;
	case 12:
		this->PoseFirstThenFollowLean();
		break;
	case 13:
		keyA = g_skateSoundFramesA[(int)this->animationFrame];
		keyB = g_skateSoundFramesB[(int)this->animationFrame];
		this->PoseFirstThenFollow();
	checkKeys:
		{
			int frame = (int)this->animationFrame;
			BYTE nextB = g_skateSoundFramesB[frame];
			if ((keyA == 0 && g_skateSoundFramesA[frame] == 1) || (keyB == 0 && nextB == 1)) {
				this->PlaySkateSound(0);
			}
		}
		break;
	}

	// The pose from the blend of the state
	if (this->currentAnimation == 0xC3) {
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
			case 0:
			case 1:
				weight = this->blendWeight;
				break;
			case 2:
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
		this->animationFlags = this->animationFlags | frameFlags->flags;
	} else {
		this->partModels[0] = 1;
		this->partModels[1] = 5;
		this->partModels[2] = 9;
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
				this->animationFlags = this->animationFlags | list->flags[frame * 4 + 3];
			}
		}
	}
	if (this->movementState == 0x19) {
		DWORD value = g_lpActMan->GetGlobal((eGLOBAL)0x193);
		if (value != 0xFFFFFFFF) {
			this->partModels[0] = g_partModel0Variants[value];
		}
		value = g_lpActMan->GetGlobal((eGLOBAL)0x194);
		if (value != 0xFFFFFFFF) {
			this->partModels[1] = g_partModel1Variants[value];
		}
		value = g_lpActMan->GetGlobal((eGLOBAL)0x195);
		if (value != 0xFFFFFFFF) {
			this->partModels[2] = g_partModel2Variants[value];
		}
	}

	// Layers of other animations, each with a weight that rises while it plays and falls after
	if (this->layersDisabled == 0) {
		int modelA = 1;
		int modelB = 5;
		int modelC = 9;
		UINT flags = 0;
		if (this->actionFramesLeft > 0) {
			this->actionWeight = this->actionWeight + 1.0f;
			if (this->actionWeight > 1.0f) {
				this->actionWeight = 1.0f;
			}
			this->actionFramesLeft = this->actionFramesLeft - 1;
		} else if (this->actionWeight > 0.0f) {
			this->actionWeight = this->actionWeight - 1.0f;
			if (this->actionWeight < 0.0f) {
				this->actionWeight = 0.0f;
			}
		}
		if (this->actionWeight > 0.0f) {
			AnimationPartRecord * frameFlags = &this->animationParts[this->actionAnimation];
			if (frameFlags->models[0] != 1) {
				modelA = frameFlags->models[0];
			}
			if (frameFlags->models[1] != 5) {
				modelB = frameFlags->models[1];
			}
			if (frameFlags->models[2] != 9) {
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
				if (frameFlags->models[0] != 1) {
					modelA = frameFlags->models[0];
				}
				if (frameFlags->models[1] != 5) {
					modelB = frameFlags->models[1];
				}
				if (frameFlags->models[2] != 9) {
					modelC = frameFlags->models[2];
				}
				flags = flags | frameFlags->flags;
				if (this->sprayingTag != 0) {
					this->animationFlags = this->animationFlags | 0x40;
				} else {
					this->animationFlags = this->animationFlags | 0x20;
				}
				this->sprayWeight = this->sprayWeight + 0.083333336f;
				if (this->sprayWeight > 1.0f) {
					this->sprayWeight = 1.0f;
				}
				if (AdvanceMotionFrame(EntryAnimation(this->sprayAnimation, 0), &this->sprayFrame, 0.5f, TRUE)) {
					this->sprayingTag = 0;
					this->sprayPlaying = 0;
					this->tagOutline = 0;
				}
			} else {
				this->sprayWeight = this->sprayWeight - 0.083333336f;
				if (this->sprayWeight < 0.0f) {
					this->sprayWeight = 0.0f;
				}
			}
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(this->sprayAnimation, 0), this->sprayFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->sprayWeight);
		}
		if (this->layerFramesLeft > 0) {
			this->layerWeight = this->layerWeight + 0.083333336f;
			if (this->layerWeight > 1.0f) {
				this->layerWeight = 1.0f;
			}
			this->layerFramesLeft = this->layerFramesLeft - 1;
		} else if (this->layerWeight > 0.0f) {
			this->layerWeight = this->layerWeight - 0.083333336f;
			if (this->layerWeight < 0.0f) {
				this->layerWeight = 0.0f;
			}
		}
		if (this->layerWeight > 0.0f) {
			AnimationPartRecord * frameFlags = &this->animationParts[this->layerAnimation];
			if (frameFlags->models[0] != 1) {
				modelA = frameFlags->models[0];
			}
			if (frameFlags->models[1] != 5) {
				modelB = frameFlags->models[1];
			}
			if (frameFlags->models[2] != 9) {
				modelC = frameFlags->models[2];
			}
			flags = flags | frameFlags->flags;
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
			this->holdLayerWeight = this->holdLayerWeight + 0.083333336f;
			if (this->holdLayerWeight > 1.0f) {
				this->holdLayerWeight = 1.0f;
			}
		} else {
			this->holdLayerWeight = this->holdLayerWeight - 0.083333336f;
			if (this->holdLayerWeight < 0.0f) {
				this->holdLayerWeight = 0.0f;
			}
		}
		if (this->holdLayerWeight > 0.0f) {
			if (this->animationParts[0xEF].models[0] != 1) {
				modelA = this->animationParts[0xEF].models[0];
			}
			if (this->animationParts[0xEF].models[1] != 5) {
				modelB = this->animationParts[0xEF].models[1];
			}
			if (this->animationParts[0xEF].models[2] != 9) {
				modelC = this->animationParts[0xEF].models[2];
			}
			flags = flags | this->animationParts[0xEF].flags;
			AdvanceMotionFrame(EntryAnimation(0xEF, 0), &this->holdLayerFrame, 0.5f, FALSE);
			PoseTreeAtTime(this->models[0]->meshes, this->scratchPoseA, 0, this->pose, 0.0f);
			PoseTreeOverlaid(this->models[0]->meshes, this->scratchPoseA, 0, this->scratchPoseA, 0, EntryAnimation(0xEF, 0), this->holdLayerFrame);
			PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->pose, 0.0f, this->scratchPoseA, 0.0f, this->holdLayerWeight);
		}
		if (this->carryAnimation > 0) {
			switch (this->currentAnimation) {
			case 0xB9:
			case 0xBA:
			case 0xC4:
			case 0xC5:
			case 0xC6:
				break;
			default: {
				AnimationPartRecord * frameFlags = &this->animationParts[this->carryAnimation];
				if (frameFlags->models[0] != 1) {
					modelA = frameFlags->models[0];
				}
				if (frameFlags->models[1] != 5) {
					modelB = frameFlags->models[1];
				}
				if (frameFlags->models[2] != 9) {
					modelC = frameFlags->models[2];
				}
				flags = flags | frameFlags->flags;
				if (IsAnimationOnce(this->carryAnimation) == 0) {
					AdvanceMotionFrame(EntryAnimation(this->carryAnimation, 0), &this->carryFrame, 0.5f, FALSE);
				} else if (AdvanceMotionFrame(EntryAnimation(this->carryAnimation, 0), &this->carryFrame, 0.5f, TRUE)) {
					this->carryAnimation = 0x10F;
					*(int *)&this->carryFrame = 0;
				}
				PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, EntryAnimation(this->carryAnimation, 0), this->carryFrame);
				break;
			}
			}
		}
		if (modelA != 1) {
			this->partModels[0] = modelA;
		}
		if (modelB != 5) {
			this->partModels[1] = modelB;
		}
		if (modelC != 9) {
			this->partModels[2] = modelC;
		}
		this->animationFlags = this->animationFlags | flags;
	}

	// The angles follow their targets
	this->drawAngles[0] = TurnAngle(this->drawAngles[0], this->angles[0], ABS(AngleDiff(this->drawAngles[0], this->angles[0])) / 5);
	this->drawAngles[1] = TurnAngle(this->drawAngles[1], this->angles[1], 0x71C);
	this->drawAngles[2] = TurnAngle(this->drawAngles[2], this->angles[2], ABS(AngleDiff(this->drawAngles[2], this->angles[2])) / 5);

	// The sounds of the movement flags
	if (this->animationFlags & 3) {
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
	if ((this->animationFlags & 0x80) && this->stamina < this->stats->tiredStamina) {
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
	if ((this->animationFlags & 0x100) && oldFrame < this->stats->voiceSeconds * 30.0f && this->stats->voiceSeconds * 30.0f <= this->animationFrame) {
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
	UINT point = 0;
	do {
		PushIdentityMatrix();
		UINT offset = point * 16;
		this->models[0]->LoadMeshMatrix(*(UINT *)((BYTE *)this->attachPoints + offset + 0xC));
		TransformVertex((float *)&this->attachPointsWorld[point], (float *)((BYTE *)this->attachPoints + point * 16));
		if (point == 0xB) {
			float up[3];
			up[0] = 0.0f;
			up[1] = 1.0f;
			up[2] = 0.0f;
			TransformNormal(&this->upDirection.x, up);
		}
		PopMatrix();
		point++;
	} while (point < 0x15);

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
	case 0:
		giza = 0.0f;
		shrink = GIZA(0x28);
		break;
	case 1:
		if (this->speedForwards < this->stats->move[0].trickJumpThresh) {
			giza = 0.0f;
		} else {
			giza = GIZA(0x2A) * this->moveLength * this->moveLength;
		}
		shrink = GIZA(0x2C);
		growth = GIZA(0x2B);
		break;
	case 2:
		if (this->speedForwards < this->stats->move[0].trickJumpThresh) {
			giza = 0.0f;
		} else {
			giza = GIZA(0x2E) * this->moveLength * this->moveLength;
		}
		shrink = GIZA(0x30);
		growth = GIZA(0x2F);
		break;
	case 3:
		giza = GIZA(0x32) * this->moveLength * this->moveLength;
		shrink = GIZA(0x34);
		growth = GIZA(0x33);
		break;
	case 4:
		giza = GIZA(0x36) * this->moveLength * this->moveLength;
		shrink = GIZA(0x38);
		growth = GIZA(0x37);
		break;
	}
	if (this->streakIntensity > giza) {
		this->streakIntensity = this->streakIntensity - shrink;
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
					float vertex[4];
					this->models[this->modelIndex]->LoadMeshMatrix(this->parts[part].bones[bone].node);
					TransformVertex(vertex, this->parts[part].bones[bone].position);
					vertex[3] = this->parts[part].bones[bone].radius;
					this->partObjects[part]->AddSphere(vertex);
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
	1, 2, 3, 4
};

// Address: 0x0020E8EC
UINT g_partModel1Variants[4] = {
	5, 6, 7, 8
};

// Address: 0x0020E8FC
UINT g_partModel2Variants[4] = {
	9, 0xa, 0xb, 0xc
};

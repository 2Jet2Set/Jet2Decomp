/* JSRF Decompilation: JSRF/Player/HalfpipeSkate.cpp
A separate object: functions of PlayerGrindView call forward into it, and a function never lies below a callee of its own object.
*/

#include "PlayerGrindView.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Address: 0x000992D0
// Status: matching
void CPlayer::StartHalfpipeSkate(int fromLanding, int createEffect, int playLanding, float speed) {
	if (this->cameraMode != CAMMODE_LOCKON) {
		this->cameraMode = CAMMODE_DEFAULT;
	}
	int contact = this->slopeAngle;
	if (contact < 0) {
		this->contactRatio = (float)contact * -0.00006103515625f;
	} else {
		this->contactRatio = (float)contact * 0.00006103515625f;
	}
	this->contactRatio = fmin(this->contactRatio, 1.0f);
	SaveHandplantAngles();
	this->halfpipePushFrame = 0;
	this->requestedAnimation = 9;
	if (fromLanding != 0) {
		this->leavingHandplant = 0;
		this->halfpipeSpeed = this->speedForwards;
	}
	if (createEffect != 0) {
		CreateUpEffect();
	}
	if (playLanding != 0) {
		PlayLanding();
	}
	this->halfpipeBaseSpeed = speed;
	if (speed > 1.3888888f) {
		this->halfpipeBaseSpeed = 1.3888888f;
	}
	this->lastAngleFromUp = this->angleFromUp;
	SetPipeTurnLimit();
	this->skipRailSearch = 0;
	StopLoopSound();
	this->layersDisabled = 0;
	this->movementState = MOVESTATE_PIPESKATE;
}

// Chooses the skating action in the halfpipe by the angle to the wall
// (angleFromUp) against the thresholds of the stats row: beyond 0xE8 the player
// turns towards the pipe by 0xF0/60 per frame, beyond 0xD8 SteerTowardsPipe steers,
// else SteerHalfpipe. The store of 0x77 follows each inner if/else once: VC7
// copies it into both arms (after pop edi in the angle arm); written in each
// arm with a goto past the rest, the two SteerHalfpipe arms are merged into
// one block. The target angle in a local is what orders the loads.
// Address: 0x000993D0
// Status: matching
void CPlayer::ChooseHalfpipeAction() {
	if (this->lastAngleFromUp != this->angleFromUp) {
		SetPipeTurnLimit();
		this->lastAngleFromUp = this->angleFromUp;
	}
	if (this->angleFromUp > this->stats->move[this->invincible].sharpAngle) {
		if (!(this->speedForwards < this->stats->move[this->invincible].sharpMinSpeed) && StickMagnitude() != 0.0f) {
			SteerHalfpipe();
		} else {
			int target = this->downHeading;
			this->angleY = TurnAngle(this->angleY, target, this->stats->move[this->invincible].sharpTurnRate / 60);
		}
		this->halfpipePushFrame = 0x77;
	} else if (this->angleFromUp > this->stats->move[this->invincible].steerAngle) {
		if (!(this->speedForwards < this->stats->move[this->invincible].steerMinSpeed) && StickMagnitude() != 0.0f) {
			SteerHalfpipe();
		} else {
			SteerTowardsPipe(this->stats->move[this->invincible].steerRate);
		}
		this->halfpipePushFrame = 0x77;
	} else {
		SteerHalfpipe();
	}
	UpdateHalfpipeSpeed();
	if (this->halfpipePushFrame == 0) {
		this->requestedAnimation = 10;
		this->animationLocked = 1;
		this->lastAngleFromUp = this->angleFromUp;
		return;
	}
	this->lastAngleFromUp = this->angleFromUp;
}

// Address: 0x00099560
// Status: matching
void CPlayer::ContinueHalfpipeSkate() {
	if (this->animationLocked == 0) {
		this->requestedAnimation = 9;
	}
	useItem(1);
	ApproachContactRatio();
	SaveHandplantAngles();
}

// Address: 0x00099590
// Status: matching
void CPlayer::UpdateHandplant() {
	int first;
	int second;
	TakePickups();
	FollowTagStamina();
	FindPriorityContact(&first, &second);
	useItem(0);
	switch (this->handplantPhase) {
	case 0:
		if (this->animationDone != 0) {
			this->requestedAnimation = 0x79;
			this->handplantPhase = 1;
		}
		break;
	case 1: {
		UINT frames = this->handplantFrames - 1;
		this->handplantFrames = frames;
		if (frames == 0 || (this->handplantHeld == 0 && frames < 174.0)) {
			this->requestedAnimation = 0x7A;
			this->handplantPhase = 2;
		}
		break;
	}
	case 2:
		if (this->animationDone != 0) {
			this->angleY = this->handplantAngleY;
			this->leavingHandplant = 1;
			StartHalfpipeSkate(0, 0, 0, this->halfpipeBaseSpeed + 0.9259259f);
			this->handplantCount++;
		}
		break;
	}
}

// Address: 0x000996A0
// Status: matching
void CPlayer::halfpipeAir() {
	D3DVECTOR forward;
	D3DVECTOR velocity;
	if (this->cameraMode != CAMMODE_LOCKON) {
		this->cameraMode = CAMMODE_HALFPIPEAIR;
	}
	PlayerStats * s = this->stats;
	SetFallCurve(s->jumpDistance, (int)((float)s->jumpFrames * s->riseShare), (int)((1.0f - s->riseShare) * (float)s->jumpFrames));
	this->fallStep = this->fallStep * 0.6f;
	this->halfpipeMinRiseSpeed = this->fallStep * 30.0f;
	PushIdentityMatrix();
	RotateX(this->angleX);
	RotateZ(this->angleZ);
	RotateY(this->angleY);
	forward.z = this->speedForwards;
	forward.x = 0;
	forward.y = 0;
	TransformNormal(&velocity.x, &forward.x);
	PopMatrix();
	this->verticalSpeed = velocity.y * 1.2f;
	if (this->verticalSpeed > 3.0092592f) {
		this->verticalSpeed = 3.0092592f;
	}
	this->airTrickPlaying = 0;
	this->airComboOpen = 0;
	this->airComboTimer = 0;
	this->minAirComboTime = 0;
	this->maxAirComboTime = 0;
	if (this->verticalSpeed < this->halfpipeMinRiseSpeed) {
		this->verticalSpeed = this->halfpipeMinRiseSpeed;
		this->airAnim = 0x6A;
	} else if (this->verticalSpeed < this->stats->airTrickSpeed) {
		this->airAnim = 0x6A;
	} else {
		this->airTrickPlaying = 1;
		this->airAnim = NextJumpTrickAnimation();
		this->minAirComboTime = 0x2D;
		this->maxAirComboTime = 0x44;
		ShowAnimationPopup(this->airAnim);
		airScore(1);
		this->halfpipeAirCount++;
		this->airComboOpen = 1;
		if (this->maxAirSpeed < this->speedForwards) {
			this->maxAirSpeed = this->speedForwards;
		}
	}
	this->requestedAnimation = this->airAnim;
	this->halfpipeAirYaws[0] = this->angleY;
	this->halfpipeAirVelocity.x = velocity.x;
	this->halfpipeAirVelocity.y = 0;
	this->halfpipeAirVelocity.z = velocity.z;
	this->halfpipeAirYaws[1] = this->downHeading - AngleDiff(this->downHeading, this->angleY + 0x8000);
	this->speedForwards = FSqrt(this->halfpipeAirVelocity.z * this->halfpipeAirVelocity.z + this->halfpipeAirVelocity.x * this->halfpipeAirVelocity.x);
	int heading = ATan(this->groundPlane.normal.x, this->groundPlane.normal.z);
	int side = heading + 0x4000;
	D3DVECTOR across;
	across.x = Sin(side);
	across.y = 0;
	across.z = Cos(side);
	if (vDot(&across, &this->halfpipeAirVelocity) > 0.0f) {
		this->wallHeading = side;
	} else {
		this->wallHeading = heading - 0x4000;
	}
	this->takeoffY = this->position.y;
	this->triangleOffset = this->triangleMove;
	this->bodyPoint5 = this->position;
	this->bodyPoint6 = this->position;
	this->jumpHeld = 1;
	this->triangleOffset.y = 0;
	this->airTurnBlend = 0;
	this->wallQueryOn = 0;
	playLongVoice();
	this->layersDisabled = 0;
	this->movementState = MOVESTATE_PIPEAIR;
	this->comboList = &g_comboLists[playerRNG(g_comboListCount << 8) >> 8];
	this->comboIndex = 0;
	this->airState = 0;
	if (this->jumpCountDelay > 0) {
		this->jumpCount++;
	}
	this->airXTricks = 0;
	this->airYTricks = 0;
	this->airTricks = 0;
	this->jumpCountDelay = 0x1E;
}

// Address: 0x00099A50
// Status: matching
// Refreshes the jump button flag, then the
// air state handler and the shared per frame updates (no direct caller).
void CPlayer::UpdateHalfpipeAirFrame() {
	if (this->jumpHeld != 0) {
		this->jumpHeld = this->GetButtons() & 1;
	}
	this->UpdateAirTricks();
	this->AddStageQueries();
	this->UpdateTalkTrigger(0);
	this->QueueTagLookup();
	this->PlaceBackTag();
	this->SetupSphereQuery();
}

extern int g_comboValues2[2];

extern int g_comboValues4[3];

extern UINT g_comboListCount;

// Address: 0x00257C68
int g_comboValues0[1] = { 0 };

// Address: 0x00257C6C
int g_comboValues1[2] = { 0 };

// Address: 0x00257C74
int g_comboValues3[3] = { 0 };


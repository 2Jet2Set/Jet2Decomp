/* JSRF Decompilation: JSRF/Player/PlayerHalfpipe.cpp
The object after PlayerGrind: the order the compiler emits PlayerGrind in ends there.
*/

#include "PlayerGrind.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Address: 0x00098760
// Status: matching
void CPlayer::SteerDownhill(int turnRate) {
	int target = this->downHeading;
	this->angles[1] = TurnAngle(this->angles[1], target, turnRate / 60);
}

// Address: 0x000987A0
// Status: matching
void CPlayer::ApproachSlopeRatio() {
	float ratio = (float)this->slopeAngle;
	if (this->slopeAngle < 0) {
		ratio = ratio * -6.1035156e-05f;
	} else {
		ratio = ratio * 6.1035156e-05f;
	}
	ratio = fmin(ratio, 1.0f);
	this->slopeRatio = Approach(this->slopeRatio, ratio, (1.0f / 60.0f));
}

// Moves the rail speed (halfpipeSpeed) toward the target from the stick, the
// boost and the stats row of the movement block, and limits the speed by
// the boost speed or the top skate speed. The stats block is read as
// stats->move[invincible] in each expression: a pointer local to it gives
// lea of the block base, and a row view cast made VC7 hoist the shared
// index above the branch.
// Address: 0x00098800
// Status: matching
void CPlayer::UpdateHalfpipeSpeed() {
	float target = StickMagnitude();
	float limit;
	if (this->boostTimer > 0) {
		target = target * this->params->boostHalfpipeSpeedScale + this->params->boostHalfpipeSpeedBase;
		limit = this->stats->move[this->invincible].boostSpeed;
	} else {
		target = target * this->params->halfpipeSpeedScale + this->params->halfpipeSpeedBase;
		limit = this->stats->move[this->invincible].maxSkateSpeed;
	}
	float rail = (target - this->halfpipeSpeed) / this->stats->move[this->invincible].maxSkateSpeed * this->stats->move[this->invincible].skateAccel + this->halfpipeSpeed;
	this->halfpipeSpeed = rail;
	if (limit == 0.0f) {
		if (rail < 0.0f) {
			rail = -rail;
		}
		if (rail < this->stats->move[this->invincible].skateAccel) {
			this->halfpipeSpeed = 0;
		}
	}
	this->speedForwards = this->halfpipeBaseSpeed + this->halfpipeSpeed;
	if (this->boostTimer == 0) {
		if (this->speedForwards > limit) {
			this->speedForwards = limit;
		}
		if (this->speedForwards < -limit) {
			this->speedForwards = -limit;
		}
	}
}

// Address: 0x00098910
// Status: matching
void CPlayer::SaveHandplantAngles() {
	this->handplantAngleX = this->angles[0];
	this->handplantAngleZ = this->angles[2];
	this->handplantDownHeading = this->downHeading;
	this->handplantFacing = this->downHeading + 0x8000;
	this->handplantAngleY = this->downHeading - AngleDiff(this->downHeading, this->angles[1]);
}

// Address: 0x00098970
// Status: matching
void CPlayer::SetPipeTurnLimit() {
	this->pipeTurnSide = 0;
	if (this->angleFromUp > 0x1555) {
		int back = this->downHeading + 0x8000;
		this->pipeBackHeading = back;
		int diff = AngleDiff(this->angles[1], back);
		if (diff < -0x222) {
			this->pipeTurnSide = 1;
			return;
		}
		if (diff > 0x222) {
			this->pipeTurnSide = 2;
		}
	}
}

// Steers the halfpipe skating towards the heading of the slope by a turn that
// falls with the speed, and keeps the angle within 0x4000 of the pipe's.
// Address: 0x000989D0
// Status: matching
void CPlayer::SteerHalfpipe() {
	if (StickMagnitude() != 0.0f) {
		float turn;
		if (this->boostTimer > 0) {
			turn = (1.0f - ABS(this->speedForwards) / this->stats->move[this->invincible].boostSpeed) * this->stats->move[this->invincible].pipeBoostTurnSpread + this->stats->move[this->invincible].pipeBoostTurnBase;
		} else {
			turn = (1.0f - ABS(this->speedForwards) / this->stats->move[this->invincible].maxSkateSpeed) * this->stats->move[this->invincible].pipeTurnSpread + this->stats->move[this->invincible].pipeTurnBase;
		}
		int yaw = StickAngle();
		if (this->tagOutline != NULL) {
			yaw = FollowTagOutline(this->angles[1]);
		}
		float down[3];
		down[0] = Sin(yaw) * 10.0f;
		down[1] = 0.0f;
		down[2] = Cos(yaw) * 10.0f;
		D3DVECTOR heading;
		PushIdentityMatrix();
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		TransposeMatrix();
		TransformNormal((float *)&heading, down);
		PopMatrix();
		if (vNorm(&heading) > 0.1f) {
			int target = ATan(heading.x, heading.z);
			this->angles[1] = TurnAngle(this->angles[1], target, (int)(turn * 1820.0f));
		}
		int diff = AngleDiff(this->angles[1], this->downHeading);
		if (diff < 0) {
			diff = -AngleDiff(this->angles[1], this->downHeading);
		} else {
			diff = AngleDiff(this->angles[1], this->downHeading);
		}
		if (diff > 0x4000) {
			switch (this->pipeTurnSide) {
			case 1:
				if (AngleDiff(this->angles[1], this->pipeBackHeading) > 0) {
					this->angles[1] = this->pipeBackHeading + 0x222;
				}
				break;
			case 2:
				if (AngleDiff(this->angles[1], this->pipeBackHeading) < 0) {
					this->angles[1] = this->pipeBackHeading - 0x222;
				}
				break;
			}
		}
	}
	this->halfpipePushFrame = (UINT)(this->halfpipePushFrame + 1) % 0x78;
}

// Address: 0x00098C20
// Status: matching
void CPlayer::handplant() {
	this->cameraMode = CAMMODE_HANDPLANT;
	this->handplantFrames = 180;
	this->handplantPhase = 0;
	this->requestedAnimation = 120;
	this->leavingHandplant = 0;
	this->angles[0] = this->handplantAngleX;
	this->angles[2] = this->handplantAngleZ;
	this->angles[1] = this->handplantFacing;
	playLongVoice();
	ShowHandplantPopup();
	wallrideHandplantScore();
	this->handplantHeld = 1;
	this->layersDisabled = 0;
	this->movementState = MOVESTATE_HANDPLANT;
}

// Address: 0x00098CB0
// Status: matching
void CPlayer::UpdateHandplantFrame() {
	PlaceBackTag();
	UpdateTalkTrigger(0);
	SetupSphereQuery();
	if (this->handplantHeld != 0 && !(GetButtons() & 0x10)) {
		this->handplantHeld = 0;
	}
}

// Address: 0x00098CF0
// Status: matching
void CPlayer::UpdateHalfpipeAirState() {
	int first;
	int second;
	TakePickups();
	Spray();
	FollowTagStamina();
	int kind = FindPriorityContact(&first, &second);
	UINT buttons = (BYTE)GetButtons();
	int angle = 0;
	int result = MovePipeAir(&angle, buttons >> 4 & 1);
	if (g_halfpipeAirContactMethods[kind] != NULL && (this->*g_halfpipeAirContactMethods[kind])(first, second)) {
		return;
	}
	if (g_halfpipeAirMoveResultMethods[result] != NULL) {
		(this->*g_halfpipeAirMoveResultMethods[result])(angle);
	}
}

// Address: 0x00098D80
// Status: matching
void CPlayer::DispatchHalfpipeJumpInAir(int index) {
	(this->*g_halfpipeItemMethods[index])();
}

// Address: 0x00098D90
// Status: matching
void CPlayer::DispatchHalfpipeJumpOnGround(int index) {
	(this->*g_halfpipeLandingMethods[index])();
}

// Address: 0x00098DA0
// Status: matching
void CPlayer::DispatchHalfpipeJumpOnRail(int index) {
	(this->*g_halfpipeGrindMethods[index])();
}

// Address: 0x00098DB0
// Status: matching
void CPlayer::DispatchHalfpipeJumpOnWall(int index) {
	(this->*g_halfpipeWallrideMethods[index])();
}

// Address: 0x00098DC0
// Status: matching
int CPlayer::StartGrindAtVerticalSpeed() {
	this->speedForwards = this->verticalSpeed < 0.0f ? -this->verticalSpeed : this->verticalSpeed;
	grind(0);
	return 1;
}

// Air tricks of the halfpipe jump: the buttons come from the player or, for
// the computer player, from the scripted list in comboList. Two tricks may be
// chained in the window of airTrickFirst..airTrickLast frames; leaving the
// window ends the chance. The stage of the fall (airState) follows the
// height lost since airStartY.
// Address: 0x00098DF0
// Status: matching
void CPlayer::UpdateHalfpipeAir() {
	BOOL expired = FALSE;
	if (this->airTrickPlaying != 0 && this->animationDone != 0) {
		this->requestedAnimation = 0x7E;
	}
	BOOL yTrick = FALSE;
	BOOL xTrick = FALSE;
	if (this->comboList != NULL && IsComputerPlayer() && this->airComboTimer >= this->minAirComboTime) {
		ComboList * list = this->comboList;
		UINT index = this->comboIndex;
		if (index < list->count) {
			if (list->values[index] != 0) {
				yTrick = TRUE;
			} else {
				xTrick = TRUE;
			}
			this->comboIndex = index + 1;
		}
	}
	if (((GetButtons() & 0x100000) || xTrick) && this->airComboOpen != 0) {
		if (this->airComboTimer < this->minAirComboTime || this->airComboTimer > this->maxAirComboTime) {
			PlayTrickFail();
			this->airComboOpen = 0;
		} else {
			this->currentAnimation = this->airAnim;
			int node = NextXTrickAnimation();
			this->airAnim = node;
			this->requestedAnimation = node;
			ShowAirTrickPopup(node);
			airScore(2);
			new CAttachedEffect(this, (eACTID)-1, (eACTFLAG)0, 0xD, 0xB);
			playLongVoice();
			this->airComboTimer = 0;
			this->minAirComboTime = 0x2D;
			this->maxAirComboTime = 0x44;
			this->airAnim = 0x6A;
			this->airXTricks++;
			this->airTricks++;
		}
	}
	if (((GetButtons() & 0x80000) || yTrick) && this->airComboOpen != 0) {
		if (this->airComboTimer < this->minAirComboTime || this->airComboTimer > this->maxAirComboTime) {
			PlayTrickFail();
			this->airComboOpen = 0;
		} else {
			this->currentAnimation = this->airAnim;
			int node = NextYTrickAnimation();
			this->airAnim = node;
			this->requestedAnimation = node;
			ShowAirTrickPopup(node);
			airScore(3);
			playLongVoice();
			this->airComboTimer = 0;
			this->minAirComboTime = 0x3E;
			this->maxAirComboTime = 0x57;
			new CAttachedEffect(this, (eACTID)-1, (eACTFLAG)0, 0xD, 0xB);
			this->airAnim = 0x6A;
			this->airYTricks++;
			this->airTricks++;
		}
	}
	if (this->airTrickPlaying != 0 && ++this->airComboTimer > this->maxAirComboTime) {
		this->airTrickPlaying = 0;
		expired = TRUE;
	}
	switch (this->airState) {
	case 0:
		if (this->animationDone == 0 || this->airTrickPlaying != 0) {
			break;
		}
		if (!expired) {
			this->requestedAnimation = 0x7E;
		}
		this->airState = 1;
		this->airStartY = this->position.y;
		break;
	case 1:
		if (this->airStartY - this->position.y > 25.0f) {
			this->requestedAnimation = 0x7E;
			this->airStartY = this->position.y;
			this->airState = 2;
		}
		break;
	case 2:
		if (this->airStartY - this->position.y > 200.0f) {
			this->airStartY = this->position.y;
			this->requestedAnimation = 0x9C;
			this->airState = 3;
			StartFallVoice();
		}
		break;
	case 3:
		if (this->airStartY - this->position.y > 125.0f) {
			this->requestedAnimation = 0x80;
			this->airState = 4;
			this->airStartY = this->position.y;
		}
		break;
	}
	this->verticalSpeed = this->verticalSpeed - this->fallStep;
	float fastest = -this->stats->maxFallSpeed;
	if (this->verticalSpeed < fastest) {
		this->verticalSpeed = fastest;
	}
	if ((this->verticalSpeed < 0.0f ? -this->verticalSpeed : this->verticalSpeed) < this->halfpipeMinRiseSpeed) {
		int turn = AngleDiff(this->halfpipeAirYaws[0], this->halfpipeAirYaws[1]);
		this->angles[1] = (int)(turn * this->airTurnBlend) + this->halfpipeAirYaws[0];
		this->airTurnBlend = this->airTurnBlend + (1.0f / 60.0f);
		if (this->airTurnBlend > 1.0f) {
			this->airTurnBlend = 1.0f;
		}
	}
	fastest = -this->stats->maxFallSpeed;
	if (this->verticalSpeed < fastest) {
		this->verticalSpeed = fastest;
	}
	if (this->position.y > this->airTop) {
		this->airTop = this->position.y;
	}
}

// Address: 0x0020E524
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_halfpipeAirContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::AirPlayerContact,
	(PlayerContactMethod)&CPlayer::AirEnemyContact,
	(PlayerContactMethod)&CPlayer::AirEnemyContact,
	(PlayerContactMethod)&CPlayer::AirSlamContact,
	(PlayerContactMethod)&CPlayer::AirBarricadeContact,
	(PlayerContactMethod)&CPlayer::AirExplosionContact,
	(PlayerContactMethod)&CPlayer::FireContact,
	(PlayerContactMethod)&CPlayer::AirGunContact,
	(PlayerContactMethod)&CPlayer::ResetBoost,
	(PlayerContactMethod)&CPlayer::AirRammedContact,
	(PlayerContactMethod)&CPlayer::AirSlamContact
};

// Address: 0x0020E554
PlayerAngleMethod g_halfpipeAirMoveResultMethods[4] = {
	&CPlayer::DispatchHalfpipeJumpInAir,
	&CPlayer::DispatchHalfpipeJumpOnGround,
	&CPlayer::DispatchHalfpipeJumpOnRail,
	&CPlayer::DispatchHalfpipeJumpOnWall
};


// Address: 0x0020E564
PlayerMethod g_halfpipeItemMethods[8] = {
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton
};

// Address: 0x0020E584
PlayerMethod g_halfpipeLandingMethods[8] = {
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding,
	(PlayerMethod)&CPlayer::ResolveHalfpipeLanding
};

// Address: 0x0020E5A4
PlayerMethod g_halfpipeGrindMethods[8] = {
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed,
	(PlayerMethod)&CPlayer::StartGrindAtVerticalSpeed
};

// Address: 0x0020E5C4
PlayerMethod g_halfpipeWallrideMethods[8] = {
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton,
	(PlayerMethod)&CPlayer::UseItemWithoutButton
};

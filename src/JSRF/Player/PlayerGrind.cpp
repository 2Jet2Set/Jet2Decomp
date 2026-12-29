/* JSRF Decompilation: JSRF/Player/PlayerGrind.cpp
CPlayer methods 0x00097CB0-0x00099A97: the state handler of the grind
UpdateGrindState (movement state 3) and its dispatchers, two small handlers
that leave the rail, the change of the forward speed (UpdateGrindSpeed) and the
lean by the slope SlopeFactor, then grind, UpdateGrind, and the halfpipe: the
state handler UpdateHalfpipeAirState with its dispatchers, the air tricks
UpdateHalfpipeAir, the start of the halfpipe skating StartHalfpipeSkate, its
handlers (UpdateHalfpipeSkate, ContinueHalfpipeSkate, UpdateHandplant) and
halfpipeAir, the jump into the halfpipe air state.
Object edge: 0x97C90, the scalar deleting destructor of CAttachedEffect, closes
the object of the helper actions (PlayerEffects); the next function is a method
of CPlayer, whose floats (0x1CD460-0x1CD468) follow the last vtable (0x1CD420)
of the previous object. The object ends with halfpipeAir (0x996A0-0x99A45): the
next function, ResolveHalfpipeLanding, is the start of HalfpipeSkateState, and the floats
0x1CD470-0x1CD49C that these functions read continue those of 0x97CB0 in the
data order. UpdateHalfpipeAir calls the constructor 0x97190 of CAttachedEffect (a lower
address, so it is in the previous object) and StartHalfpipeSkate calls SaveHandplantAngles
and SetPipeTurnLimit of this object.
*/

#include "PlayerGrind.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Address: 0x00097CB0
// Status: matching
void CPlayer::UpdateGrindState() {
	int first;
	int second;
	TakePickups();
	Spray();
	FollowTagStamina();
	int kind = FindPriorityContact(&first, &second);
	int angle = 0;
	int result = AdvanceGrind(&angle);
	if (g_grindContactMethods[kind] != NULL && (this->*g_grindContactMethods[kind])(first, second)) {
		return;
	}
	if (g_grindMoveResultMethods[result] != NULL) {
		(this->*g_grindMoveResultMethods[result])(angle);
	}
}

// Address: 0x00097D30
// Status: matching
void CPlayer::DispatchGrindInAir(int index) {
	(this->*g_grindFallOffMethods[index])();
}

// Address: 0x00097D40
// Status: matching
void CPlayer::DispatchGrindOnGround(int index) {
	(this->*g_grindLandMethods[index])();
}

// Address: 0x00097D50
// Status: matching
void CPlayer::DispatchGrindOnRail(int index) {
	(this->*g_grindRunMethods[index])();
}

// Address: 0x00097D60
// Status: matching
void CPlayer::DispatchGrindOnWall(int index) {
	(this->*g_grindWallrideMethods[index])();
}

// Address: 0x00097D70
// Status: matching
int CPlayer::FallOffRail() {
	if (this->verticalGrind != 0) {
		Jump(3);
		return 1;
	}
	Jump(5);
	return 1;
}

// Address: 0x00097DA0
// Status: matching
int CPlayer::BumpOffRail() {
	this->slopeAngle = 0;
	Jump(9);
	return 1;
}

// Changes the forward speed by a step that depends on the boost and on the
// angle of the slope, slopeAngle (steps and limits from params):
// with a boost the step is six times downAccel towards the boost speed; below
// -slopeLimit and above slopeLimit the step grows with the angle up to
// downFullSlope and upFullSlope;
// in between it brakes towards 0. A speed is not allowed to change its sign
// in one step, nor to pass the limit. Then the speed is capped when
// autoskateSpraying is set, and autoGrindTricks follows it while the computer plays the player.
// The old speed is kept in a local first and the sum reads the member again:
// that order keeps the local in memory as the original does.
// Address: 0x00097DC0
// Status: matching
void CPlayer::UpdateGrindSpeed() {
	float limit;
	float step;
	if (this->boostTimer > 0) {
		step = this->params->downAccel * 6.0f;
		limit = this->stats->move[this->invincible].boostSpeed;
	} else {
		PlayerParams * params = this->params;
		int contact = this->slopeAngle;
		if (contact < -params->slopeLimit) {
			if (contact < -params->downFullSlope) {
				step = params->downAccel;
			} else {
				if (contact < 0) {
					contact = -contact;
				}
				step = (float)(contact - params->slopeLimit) * params->downAccel / (params->downFullSlope - params->slopeLimit);
			}
			limit = params->downSpeedLimit;
		} else if (contact > params->slopeLimit) {
			if (contact > params->upFullSlope) {
				step = -params->brakeStep - params->upBrake;
			} else {
				if (contact < 0) {
					contact = -contact;
				}
				step = -params->brakeStep - (float)(contact - params->slopeLimit) * params->upBrake / (params->upFullSlope - params->slopeLimit);
			}
			if (this->speedForwards < params->slowSpeed) {
				step = -params->brakeStep - params->slowStep;
			}
			limit = params->speedLimit;
		} else {
			if (this->speedForwards < 0.0f) {
				if (-params->slowSpeed < this->speedForwards) {
					step = params->slowStep;
				} else {
					step = params->brakeStep;
				}
			} else if (this->speedForwards > 0.0f) {
				if (this->speedForwards < params->slowSpeed) {
					step = -params->slowStep;
				} else {
					step = -params->brakeStep;
				}
			} else {
				step = 0.0f;
			}
			limit = params->speedLimit;
		}
	}
	float before = this->speedForwards;
	float speed = this->speedForwards + step;
	this->speedForwards = speed;
	if ((before > 0.0f && speed <= 0.0f) || (before < 0.0f && speed >= 0.0f)) {
		this->speedForwards = 0.0f;
	} else if (speed > limit) {
		this->speedForwards = limit;
	} else if (speed < -limit) {
		this->speedForwards = -limit;
	}
	if (this->autoskateSpraying != 0 && this->speedForwards > 1.3888888f) {
		this->speedForwards = 1.3888888f;
	}
	if (IsComputerPlayer()) {
		if (this->speedForwards < 1.1574074f) {
			this->autoGrindTricks = 1;
		}
		if (this->speedForwards > 1.8518518f) {
			this->autoGrindTricks = 0;
		}
	}
}

// The lean by the slope: -1 (down) and 1 (up) beyond +-0x4000, 0 within
// 0x38E of 0, and in proportion in between.
// Address: 0x00098090
// Status: matching
float CPlayer::SlopeFactor() {
	int slope = this->slopeAngle;
	if (slope < -0x38E) {
		if (slope < -0x4000) {
			return -1.0f;
		}
		return (float)(slope + 0x38E) * 6.462871e-05f;
	}
	if (slope > 0x38E) {
		if (slope > 0x4000) {
			return 1.0f;
		}
		return (float)(slope - 0x38E) * 6.462871e-05f;
	}
	return 0.0f;
}


// Starts the grind. The player dies (die(0x16)) when it is dead and not
// dancing, or when the tag it is bound to (hasBackTag, id backTagId) has no
// time left. The speed is scaled by grindWallrideStartSpeedMultiplier of the
// stats (the start speed multiplier of the grind) and kept at least 0.9259259 away from 0. The
// parameter is pushed by the callers and not used.
// Address: 0x00098100
// Status: matching
void CPlayer::grind(int unused) {
	CSysTagManagerChild * tag;
	if ((this->dead == 0 || this->willPlayVictoryDance != 0) &&
		(this->hasBackTag == 0 || (tag = g_lpTagManager.FindTag(this->backTagId)) == NULL ||
		!(tag->stamina <= 0.0f) || this->willPlayVictoryDance != 0)) {
		if (this->cameraMode != CAMMODE_LOCKON) {
			this->cameraMode = CAMMODE_GRIND;
		}
		this->lastWallPlane = 0;
		this->grindStopFrames = 12;
		this->speedForwards = this->stats->grindWallrideStartSpeedMultiplier * this->speedForwards;
		if (this->speedForwards < 0.9259259f && this->speedForwards >= 0.0f) {
			this->speedForwards = 0.9259259f;
		}
		if (this->speedForwards > -0.9259259f && this->speedForwards < 0.0f) {
			this->speedForwards = -0.9259259f;
		}
		int node = PickComboAnimation();
		this->requestedAnimation = node;
		this->slopeFactor = SlopeFactor();
		this->trickBoostStep = 0.0077160494f;
		this->trickBoostFrames = 0;
		this->trickLockout = 0;
		this->trickWindowStart = 0;
		this->trickWindowEnd = 0;
		this->trickWindowTimeout = 60;
		this->grindComboTimer = 60;
		this->sliding = 0;
		this->movementState = MOVESTATE_GRIND;
		ResetComboLevel();
		if (this->railSide != 0) {
			ShowGrindPopup(node, 1);
		} else {
			ShowGrindPopup(node, 0);
		}
		IncrementGrindScore(1);
		StopFallVoice();
		this->grindRun = 0;
		this->verticalGrindRun = 0;
		this->consecutiveGrindXTricks = 0;
		this->consecutiveGrindYTricks = 0;
		this->grindComboCount = 0;
		this->layersDisabled = 0;
		this->autoGrindTricks = 0;
		return;
	}
	die(0x16);
}

// The frame function of the grind (movement state 3); folded into the
// identical UpdateWallrideFrame (0x000A26D0).
void CPlayer::UpdateGrindFrame() {
	AddGroundStageQuery();
	UpdateTalkTrigger(0);
	QueueTagLookup();
	PlaceBackTag();
	SetupSphereQuery();
}

// The per-frame update of the grind: Jump(5) when the player is dead
// or its tag (hasBackTag, id backTagId) has no time left; counts the grind
// frames, changes the speed while ramTimer runs, starts jumps and the grind
// tricks from the buttons and the trick window (trickWindowStart-trickWindowEnd), and
// calls Jump(9) after 12 frames at speed 0.
// The two leave tests are separate ifs with their own copy of the block: VC7
// merges the copies into the one the original places after the tag test;
// written as one || condition the block goes to the end of the function.
// Address: 0x000982B0
// Status: matching
int CPlayer::UpdateGrind() {
	if (this->dead != 0) {
		this->skipRailSearch = 1;
		Jump(5);
		return 1;
	}
	if (this->hasBackTag != 0) {
		CSysTagManagerChild * tag = g_lpTagManager.FindTag(this->backTagId);
		if (tag != NULL && tag->stamina <= 0.0f) {
			this->skipRailSearch = 1;
			Jump(5);
			return 1;
		}
	}
	int count = ++this->grindRun;
	if (this->grindLongest < count) {
		this->grindLongest = count;
	}
	if (this->verticalGrind != 0) {
		count = ++this->verticalGrindRun;
		if (this->verticalGrindLongest < count) {
			this->verticalGrindLongest = count;
		}
	}
	if (this->ramTimer > 0) {
		if (this->ramTimer > 0x12) {
			this->speedForwards = this->speedForwards + 0.011022927f;
		} else {
			this->speedForwards = this->speedForwards - 0.025720164f;
		}
		if (this->speedForwards < this->ramSpeed) {
			this->ramTimer = 0;
		}
		return 1;
	}
	if (GetButtons() & 0x10000) {
		if (this->verticalGrind != 0) {
			Jump(3);
			return 1;
		}
		Jump(2);
		return 1;
	}
	if ((GetButtons() & 0x200000) && (this->railFlags & 2) && this->speedForwards > 0.0f && LandOnGrindSurface()) {
		StartHalfpipeSkate(1, 0, 0, 0.0f);
		return 1;
	}
	int turn = AngleDiff(StickAngle(), this->angles[1]);
	if (turn < 0) {
		turn = -turn;
	}
	if (turn > this->params->turnBrakeAngle && StickMagnitude() > 0.5f && this->speedForwards > 0.9259259f && IsAutoskating() == 0) {
		this->speedForwards -= this->params->turnBrakeStep;
		this->grindBraking = 1;
		this->grindBraked = 1;
		if (this->trickBoostFrames > 0) {
			this->trickBoostFrames = 0;
		}
	}
	if (this->trickBoostFrames > 0) {
		this->trickBoostFrames--;
		this->speedForwards = this->trickBoostStep + this->speedForwards;
	}
	UINT timer = ++this->grindComboTimer;
	if (timer > this->trickWindowTimeout && this->trickLockout != 0) {
		this->trickLockout = 0;
	}
	BOOL xTrick = FALSE;
	BOOL yTrick = FALSE;
	if (this->autoGrindTricks != 0 && timer > this->trickWindowStart) {
		if (playerRNG(10) < 5) {
			xTrick = TRUE;
		} else {
			yTrick = TRUE;
		}
	}
	if ((GetButtons() & 0x80000) || yTrick) {
		if (this->trickLockout == 0) {
			timer = this->grindComboTimer;
			if ((timer >= this->trickWindowStart && timer <= this->trickWindowEnd) || timer > this->trickWindowTimeout) {
				int node = TurnAroundAnimation();
				this->requestedAnimation = node;
				ShowGrindPopup(node, 2);
				IncrementGrindScore(3);
				this->trickBoostFrames += 30;
				this->trickWindowStart = 0x1A;
				this->trickWindowEnd = 0x30;
				PlayGrindTrick();
				playShortVoice();
				this->consecutiveGrindYTricks++;
				this->consecutiveGrindXTricks = 0;
				this->grindComboTimer = 0;
				IncrementGrindCombo();
				goto done;
			}
			this->trickLockout = 1;
		}
	} else {
		if (!(GetButtons() & 0x100000) && !xTrick) {
			goto done;
		}
		if (this->trickLockout == 0) {
			timer = this->grindComboTimer;
			if ((timer >= this->trickWindowStart && timer <= this->trickWindowEnd) || timer > this->trickWindowTimeout) {
				int node = AdvanceComboAnimation();
				this->requestedAnimation = node;
				ShowGrindPopup(node, 2);
				IncrementGrindScore(2);
				this->trickBoostFrames += 30;
				this->trickWindowStart = 0x14;
				this->trickWindowEnd = 0x29;
				PlayGrindTrick();
				playShortVoice();
				this->consecutiveGrindXTricks++;
				this->consecutiveGrindYTricks = 0;
				this->grindComboTimer = 0;
				IncrementGrindCombo();
				goto done;
			}
			this->trickLockout = 1;
		}
	}
	PlayTrickFail();
	ResetComboLevel();
	ResetComboCount();
	this->consecutiveGrindXTricks = 0;
	this->consecutiveGrindYTricks = 0;
	this->grindComboCount = 0;
	this->grindComboTimer = 0;
done:
	useItem(1);
	UpdateGrindSpeed();
	if (this->speedForwards < 1.3888888f) {
		ResetComboLevel();
	}
	if (this->speedForwards == 0.0f) {
		this->grindStopFrames--;
		if (this->grindStopFrames < 0) {
			this->slopeAngle = 0;
			this->skipRailSearch = 1;
			Jump(9);
		}
	} else {
		this->grindStopFrames = 12;
	}
	g_ChallengeRegionManager.SetMemberState(this->challengeRegionMember, &this->position, 1, this->speedForwards);
	return 1;
}

// Address: 0x0020E464
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_grindContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::GrindPlayerContact,
	0,
	0,
	0,
	(PlayerContactMethod)&CPlayer::AirBarricadeContact,
	(PlayerContactMethod)&CPlayer::AirExplosionContact,
	0,
	0,
	(PlayerContactMethod)&CPlayer::ResetBoost,
	(PlayerContactMethod)&CPlayer::GrindRammedContact,
	(PlayerContactMethod)&CPlayer::AirSlamContact
};

// Address: 0x0020E494
PlayerAngleMethod g_grindMoveResultMethods[4] = {
	&CPlayer::DispatchGrindInAir,
	&CPlayer::DispatchGrindOnGround,
	&CPlayer::DispatchGrindOnRail,
	&CPlayer::DispatchGrindOnWall
};


// Address: 0x0020E4A4
PlayerMethod g_grindFallOffMethods[8] = {
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail,
	(PlayerMethod)&CPlayer::FallOffRail
};

// Address: 0x0020E4C4
PlayerMethod g_grindLandMethods[8] = {
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround
};

// Address: 0x0020E4E4
PlayerMethod g_grindRunMethods[8] = {
	(PlayerMethod)&CPlayer::UpdateGrind,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail,
	(PlayerMethod)&CPlayer::BumpOffRail
};

// Address: 0x0020E504
PlayerMethod g_grindWallrideMethods[8] = {
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride,
	(PlayerMethod)&CPlayer::StartWallride
};

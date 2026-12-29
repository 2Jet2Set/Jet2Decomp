/* JSRF Decompilation: JSRF/Player/PlayerSkate.cpp
The object after PlayerStateTables: the order the compiler emits PlayerStateTables in ends there.
*/

#include "PlayerStateTables.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Address: 0x000A07C0
// Status: matching
void CPlayer::UpdateSkateState() {
	int first;
	int second;
	int angle;
	TakePickups();
	Spray();
	FollowTagStamina();
	Bump();
	int kind = FindPriorityContact(&first, &second);
	angle = 0;
	int result = MoveStep(&angle, NULL);
	if ((UINT)CountHolders() >= 3) {
		EnterDrop();
		return;
	}
	if (g_skateContactMethods[kind] != NULL && (this->*g_skateContactMethods[kind])(first, second)) {
		return;
	}
	if (g_skateMoveResultMethods[result] != NULL) {
		(this->*g_skateMoveResultMethods[result])(angle);
	}
}

// Address: 0x000A0860
// Status: matching
void CPlayer::DispatchSkateInAir(int angle) {
	(this->*g_skateInAirByDirection[angle])();
}

// Address: 0x000A0870
// Status: matching
void CPlayer::DispatchSkateOnGround(int angle) {
	(this->*g_skateOnGroundByDirection[angle])();
	SaveStart();
}

// Address: 0x000A0890
// Status: matching
void CPlayer::DispatchSkateOnRail(int angle) {
	(this->*g_skateOnRailByDirection[angle])();
}

// Address: 0x000A08A0
// Status: matching
void CPlayer::DispatchSkateOnWall(int angle) {
	(this->*g_skateOnWallByDirection[angle])();
}

// The skate state update before the speed is changed: the angle step, the falls that kill, the
// jump button, the item and the spray, and the countdown of the dash.
// Address: 0x000A08B0
// Status: matching
int CPlayer::UpdateSkateActions(int afterContact) {
	this->angles[1] += this->triangleTurn;
	if (this->dead != 0 && this->willPlayVictoryDance == 0) {
		die(0x16);
		return 1;
	}
	if (this->hasBackTag != 0) {
		CSysTagManagerChild * tag = g_lpTagManager.FindTag(this->backTagId);
		if (tag != NULL && tag->stamina <= 0.0f && this->willPlayVictoryDance == 0) {
			die(0x15);
			return 1;
		}
	}
	if (GetButtons() & 0x10000) {
		Jump(0);
		return 0;
	}
	if (IsOnHalfpipe()) {
		StartHalfpipeSkate(1, 0, 0, 0);
		return 0;
	}
	if (IsFacingBackwards() == 0 && (this->surfaceFlags & 0x10) == 0) {
		if (useItem(1)) {
			if (this->lockedOn != 0) {
				D3DVECTOR local;
				D3DVECTOR delta;
				delta.x = this->lockonCamPos.x - this->position.x;
				delta.y = this->lockonCamPos.y - this->position.y;
				delta.z = this->lockonCamPos.z - this->position.z;
				PushIdentityMatrix();
				RotateX(this->angles[0]);
				RotateZ(this->angles[2]);
				TransposeMatrix();
				TransformNormal(&local.x, &delta.x);
				PopMatrix();
				this->angles[1] = ATan(local.x, local.z);
			}
		} else if (this->stickFlicked != 0 && this->dashCooldown == 0) {
			this->dashTimer = this->params->dashTime;
			this->dashCooldown = this->params->dashTime;
		}
	} else {
		useItem(0);
	}
	if (this->boostTimer > 0) {
		this->requestedAnimation = 7;
		if (this->surfaceFlags & 0x10) {
			this->boostTimer = 0;
		}
		this->animationLocked = 0;
	} else if (this->dashTimer > 0) {
		if (StickMagnitude() == 1.0f && (this->surfaceFlags & 0x10) == 0) {
			this->dashTimer--;
		} else {
			this->dashTimer = 0;
		}
	}
	if (this->dashCooldown > 0) {
		this->dashCooldown--;
	}
	if (this->bumped != 0 && this->animationLocked == 0) {
		this->requestedAnimation = this->bumpAnimation;
	}
	return 0;
}

// Address: 0x000A0B20
// Status: matching
int CPlayer::SkateOffEdge() {
	Jump(5);
	return 1;
}

// Accelerates or brakes speedForwards towards the speed the stick asks for (the table of the
// movement block selected by invincible), scaled by the slope (slopeAngle), and keeps it
// within the limit; animationSpeed is the animation speed that follows.
// Address: 0x000A0B30
// Status: matching
// The speed is read into a local for animationSpeed: VC7 then recomputes target -
// speed there (fld st(1); fsub) instead of keeping the difference of the step
// in a stack slot.
void CPlayer::ApproachTargetSpeed() {
	float limit = StickMagnitude();
	float target;
	int fast = CountHolders();
	PlayerStats * stats = this->stats;
	if (fast != 0) {
		target = stats->heldTopSpeed;
	} else if (this->boostTimer > 0) {
		limit = 1.0f;
		target = MOVEROW(this)->boostSpeed;
	} else {
		target = MOVEROW(this)->flatSkateSpeed;
	}
	int slope = this->slopeAngle;
	UINT boost = this->boostTimer;
	if (boost > 0) {
		target = MOVEROW(this)->boostSpeed;
		limit = target;
	} else {
		if (slope > MOVEROW(this)->uphillStartSlope) {
			if (slope > MOVEROW(this)->uphillMaxSlope) {
				target = -MOVEROW(this)->uphillSpeedLoss;
			} else {
				target = target * limit - (float)(slope - MOVEROW(this)->uphillStartSlope) * MOVEROW(this)->uphillSpeedLoss / (float)(MOVEROW(this)->uphillMaxSlope - MOVEROW(this)->uphillStartSlope);
			}
		} else if (slope < -MOVEROW(this)->downhillStartSlope) {
			if (slope < 0) {
				slope = -slope;
			}
			if (slope > MOVEROW(this)->downhillMaxSlope) {
				target = target * limit + MOVEROW(this)->downhillSpeedGain;
			} else {
				target = (float)(slope - MOVEROW(this)->downhillStartSlope) * MOVEROW(this)->downhillSpeedGain / (float)(MOVEROW(this)->downhillMaxSlope - MOVEROW(this)->downhillStartSlope) + target * limit;
			}
		} else {
			target = target * limit;
		}
		limit = MOVEROW(this)->maxSkateSpeed;
	}
	float step = (target - this->speedForwards) / MOVEROW(this)->maxSkateSpeed * MOVEROW(this)->skateAccel;
	if (step >= 0.0f) {
		float current = this->speedForwards;
		this->animationSpeed = (target - current) / MOVEROW(this)->flatSkateSpeed + 1.0f;
	} else {
		this->animationSpeed = 1.0f;
	}
	if (this->hitRecoverFrames > 0) {
		step = step * 0.2f;
	} else if (boost > 0) {
		if (step > 0.0f) {
			step = step * g_boostAccelScale;
		}
	} else if (this->dashTimer > 0) {
		if (step > 0.0f) {
			step = step * this->params->dashAccelScale;
		}
	}
	float speed = step + this->speedForwards;
	this->speedForwards = speed;
	if (target == 0.0f) {
		if ((speed < 0.0f ? -speed : speed) < MOVEROW(this)->skateAccel) {
			this->speedForwards = 0.0f;
		}
	}
	if (boost == 0) {
		if (this->speedForwards > limit) {
			this->speedForwards = limit;
		}
		if (this->speedForwards < -limit) {
			this->speedForwards = -limit;
		}
	}
}

// Address: 0x000A0DA0
// Status: matching
void CPlayer::ApplyDeceleration() {
	float before = this->speedForwards;
	this->speedForwards = this->deceleration + this->speedForwards;
	if ((this->speedForwards <= 0.0f && before > 0.0f) || (this->speedForwards >= 0.0f && before < 0.0f)) {
		this->speedForwards = 0.0f;
		this->deceleration = 0.0f;
	}
}

// Address: 0x000A0E20
// Status: matching
void CPlayer::StartBraking() {
	this->turningAround = 0;
	this->brakeAnimationActive = 0;
	this->braking = 1;
	if (this->speedForwards <= 0.0f) {
		this->deceleration = -(this->speedForwards / this->params->brakeReverseDecelDivisor);
		this->requestedAnimation = 0x12;
		return;
	}
	PlayerParams * params = this->params;
	if (this->speedForwards < params->brakeSlowSpeed) {
		this->deceleration = -(this->speedForwards / params->brakeSlowDecelDivisor);
		this->requestedAnimation = 0xF;
		return;
	}
	if (this->speedForwards < params->brakeMidSpeed) {
		this->deceleration = -(this->speedForwards / params->brakeMidDecelDivisor);
		this->requestedAnimation = 0xE;
		return;
	}
	float quotient;
	if (this->speedForwards < params->brakeFastSpeed) {
		quotient = this->speedForwards / params->brakeFastDecelDivisor;
	} else {
		quotient = this->speedForwards / params->brakeDecelDivisor;
	}
	this->deceleration = -quotient;
	this->requestedAnimation = 0x10;
	PlaySlideSound();
}

// Address: 0x000A0EF0
// Status: matching
int CPlayer::SkateStep() {
	return UpdateSkateActions(0);
}

// Address: 0x000A0F00
// Status: matching
int CPlayer::SkateStepAfterContact() {
	return UpdateSkateActions(1);
}

// The skate state step: turns the player towards the lock-on target, the graffiti camera or
// the stick, brakes, starts the boost slide (sliding) and picks the animation (requestedAnimation).
// Layout notes (docs/compiler.md, tail merging): the branches are written in the
// original's block order (the else-if chain of the stick path and of the standing path,
// `!= 0` cases first); `idleTimer = 0` is written once after the boost and stick chains,
// and VC7 copies that one-store join block into every branch (the original's separate
// `idleTimer = 0; jmp` copies). The steer tail is written in both paths and VC7
// cross-jumps the stick path into the boost path's call. The spin test sets a
// flag in each arm, which VC7 threads into one `je` per test past the spin.
// Address: 0x000A0F10
// Status: matching
void CPlayer::UpdateSkate() {
	D3DVECTOR local;
	D3DVECTOR delta;
	float turn;
	int target;
	int difference;
	RegisteredPoint * point;
	if (this->victoryAnimationRequested != 0 && this->victoryAnimationStarted == 0) {
		this->requestedAnimation = 0xB8;
		this->animationLocked = 1;
		this->victoryAnimationStarted = 1;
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
		return;
	}
	point = g_pointRegistry.FindPoint(this->boostTargetPoint);
	if (this->boostTimer > 0 && point != NULL) {
		if (IsTurnOverLimit() && this->turningAround == 0 && !IsComputerPlayer()) {
			StartBraking();
			this->boostTimer = 0;
		} else {
			delta.x = point->position.x - this->position.x;
			delta.y = point->position.y - this->position.y;
			delta.z = point->position.z - this->position.z;
			PushIdentityMatrix();
			RotateX(this->angles[0]);
			RotateZ(this->angles[2]);
			TransposeMatrix();
			TransformNormal(&local.x, &delta.x);
			PopMatrix();
			target = ATan(local.x, local.z);
			difference = AngleDiff(target, this->angles[1]);
			SmoothStick(difference, (float)ABS(difference) / (float)MOVEROW(this)->angleLimit);
			this->angles[1] = TurnAngle(this->angles[1], target, 0x71C);
			if (!IsTurnOverLimit()) {
				this->turningAround = 0;
			}
			ApproachTargetSpeed();
			if (this->animationLocked == 0) {
				if (this->surfaceFlags & 0x10) {
					this->requestedAnimation = (ABS(AngleDiff(this->angles[1], this->downHeading)) < 0x4000) + 0xB;
				} else if (this->boostTimer == 0) {
					this->requestedAnimation = 7;
				}
			}
		}
		this->idleTimer = 0;
	} else if (this->sprayHeldLong != 0) {
		delta.x = this->graffitiCamPos.x - this->position.x;
		delta.y = this->graffitiCamPos.y - this->position.y;
		delta.z = this->graffitiCamPos.z - this->position.z;
		PushIdentityMatrix();
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		TransposeMatrix();
		TransformNormal(&local.x, &delta.x);
		PopMatrix();
		target = ATan(local.x, local.z);
		difference = AngleDiff(target, this->angles[1]);
		SmoothStick(difference, (float)ABS(difference) / (float)MOVEROW(this)->angleLimit);
		this->angles[1] = TurnAngle(this->angles[1], target, 0x71C);
		ApproachTargetSpeed();
		if (this->animationLocked == 0) {
			if (this->surfaceFlags & 0x10) {
				this->requestedAnimation = (ABS(AngleDiff(this->angles[1], this->downHeading)) < 0x4000) + 0xB;
			} else if (this->boostTimer == 0) {
				this->requestedAnimation = 7;
			}
		}
	} else if (StickMagnitude() > 0.0f) {
		if (this->boostTimer > 0) {
			turn = (1.0f - ABS(this->speedForwards) / MOVEROW(this)->boostSpeed) * MOVEROW(this)->boostTurnSpread + MOVEROW(this)->boostTurnBase;
		} else {
			turn = (1.0f - ABS(this->speedForwards) / MOVEROW(this)->maxSkateSpeed) * MOVEROW(this)->turnSpread + MOVEROW(this)->turnBase;
		}
		BOOL spin = FALSE;
		if (IsComputerPlayer()) {
			if (this->facingBackwards != 0 && this->animationLocked == 0 && this->currentAnimation != 0x11) {
				spin = TRUE;
			}
		} else {
			if (this->boostTimer == 0 && (GetButtons() & 0x80000)) {
				spin = TRUE;
			}
		}
		if (spin) {
			this->braking = 0;
			this->brakeAnimationActive = 0;
			this->turningAround = 1;
			if (this->currentAnimation != 0x11) {
				this->turnCount++;
			}
			this->requestedAnimation = 0x11;
			this->animationLocked = 1;
		}
		if (this->braking != 0) {
			if (!IsTurnOverLimit() && (this->brakeAnimationActive == 0 || this->animationDone != 0)) {
				this->braking = 0;
				this->brakeAnimationActive = 0;
				this->turningAround = 1;
				this->animationLocked = 0;
			} else {
				ApplyDeceleration();
				if (this->animationDone != 0) {
					this->braking = 0;
					this->requestedAnimation = (this->heldItem != ITEM_BALL) - 1 & 0xB9;
				}
			}
		} else if (this->sliding != 0) {
			if (this->animationLocked == 0) {
				this->requestedAnimation = 0x83;
			}
			UpdateStickReleased();
			ApplyDeceleration();
			if (IsStickRealigned() || IsSlideButtonPressed() || this->autoskateNoTag != 0) {
				this->sliding = 0;
				this->requestedAnimation = 0x84;
				this->animationLocked = 1;
			} else if (IsTurnOverLimit() && this->turningAround == 0) {
				StartBraking();
				this->boostTimer = 0;
				this->sliding = 0;
			} else {
				if (this->tagOutline != 0) {
					target = FollowTagOutline(this->angles[1]);
					difference = AngleDiff(target, this->angles[1]);
					if (difference > 0) {
						this->skateLean = this->skateLean + 0.1f;
						if (this->skateLean > 1.0f) {
							this->skateLean = 1.0f;
						}
					} else if (difference < 0) {
						this->skateLean = this->skateLean - 0.1f;
						if (this->skateLean < -1.0f) {
							this->skateLean = -1.0f;
						}
					}
					this->angles[1] = TurnAngle(this->angles[1], target, 0x111);
					this->stickReleased = 0;
				} else {
					if (LeanToStick()) {
						this->stickReleased = 0;
					} else {
						if (this->skateLean > 0.0f) {
							this->skateLean = this->skateLean - 0.1f;
							if (this->skateLean < 0.0f) {
								this->skateLean = 0.0f;
							}
						}
						if (this->skateLean < 0.0f) {
							this->skateLean = this->skateLean + 0.1f;
							if (this->skateLean > 0.0f) {
								this->skateLean = 0.0f;
							}
						}
					}
					this->angles[1] += (int)(this->skateLean * -182.0f);
				}
				if (this->speedForwards <= 0.23148148f) {
					this->sliding = 0;
				}
			}
		} else if ((IsSlideButtonPressed() != 0 || this->autoskateSpraying != 0) && this->speedForwards > this->params->slideMinSpeed) {
			this->boostTimer = 0;
			this->sliding = 1;
			this->stickReleased = 0;
			this->skateLean = 0.0f;
			this->speedForwards = this->speedForwards - this->params->slideSpeedLoss;
			this->deceleration = -(this->speedForwards / this->params->slideDecelDivisor);
			this->requestedAnimation = 0x83;
			this->animationLocked = 0;
			PlaySlideSound();
		} else if (IsTurnOverLimit() && this->turningAround == 0) {
			StartBraking();
			this->boostTimer = 0;
		} else {
			target = StickAngle();
			if (this->tagOutline != 0) {
				target = FollowTagOutline(this->angles[1]);
			}
			difference = AngleDiff(target, this->angles[1]);
			SmoothStick(difference, (float)ABS(difference) / (float)MOVEROW(this)->angleLimit);
			this->angles[1] = TurnAngle(this->angles[1], target, (int)(turn * 1820.0f));
			if (!IsTurnOverLimit()) {
				this->turningAround = 0;
			}
			ApproachTargetSpeed();
			if (this->animationLocked == 0) {
				if (this->surfaceFlags & 0x10) {
					this->requestedAnimation = (ABS(AngleDiff(this->angles[1], this->downHeading)) < 0x4000) + 0xB;
				} else if (this->boostTimer == 0) {
					this->requestedAnimation = 7;
				}
			}
		}
		this->idleTimer = 0;
	} else if (this->braking != 0) {
		ApplyDeceleration();
		if (this->animationDone != 0) {
			this->braking = 0;
			this->requestedAnimation = 0;
		}
	} else if (this->sliding != 0) {
		if (this->animationLocked == 0) {
			this->requestedAnimation = 0x83;
		}
		ApplyDeceleration();
		UpdateStickReleased();
		if (this->tagOutline != 0) {
			target = FollowTagOutline(this->angles[1]);
			difference = AngleDiff(target, this->angles[1]);
			if (difference > 0) {
				this->skateLean = this->skateLean + 0.1f;
				if (this->skateLean > 1.0f) {
					this->skateLean = 1.0f;
				}
			} else if (difference < 0) {
				this->skateLean = this->skateLean - 0.1f;
				if (this->skateLean < -1.0f) {
					this->skateLean = -1.0f;
				}
			}
			this->angles[1] = TurnAngle(this->angles[1], target, 0x111);
		} else {
			if (this->skateLean > 0.0f) {
				this->skateLean = this->skateLean - 0.1f;
				if (this->skateLean < 0.0f) {
					this->skateLean = 0.0f;
				}
			}
			if (this->skateLean < 0.0f) {
				this->skateLean = this->skateLean + 0.1f;
				if (this->skateLean > 0.0f) {
					this->skateLean = 0.0f;
				}
			}
			this->angles[1] += (int)(this->skateLean * -182.0f);
		}
		if (this->speedForwards <= 0.23148148f || IsSlideButtonPressed() != 0 || this->autoskateNoTag != 0) {
			this->sliding = 0;
		}
	} else if ((IsSlideButtonPressed() != 0 || this->autoskateSpraying != 0) && this->speedForwards > this->params->slideMinSpeed) {
		this->boostTimer = 0;
		this->sliding = 1;
		this->stickReleased = 0;
		this->skateLean = 0.0f;
		this->speedForwards = this->speedForwards - this->params->slideSpeedLoss;
		this->deceleration = -(this->speedForwards / this->params->slideDecelDivisor);
		this->requestedAnimation = 0x83;
		this->animationLocked = 0;
		PlaySlideSound();
	} else {
		if (this->boostTimer > 0) {
			SmoothStick(0, 0.0f);
		}
		ApproachTargetSpeed();
		if (this->speedForwards != 0.0f) {
			if (this->animationLocked == 0) {
				if (this->surfaceFlags & 0x10) {
					this->requestedAnimation = (ABS(AngleDiff(this->angles[1], this->downHeading)) < 0x4000) + 0xB;
				} else {
					this->requestedAnimation = 4;
				}
			}
		} else {
			if (CountHolders() != 0) {
				this->idleTimer = 0;
			} else {
				this->idleTimer++;
				if ((GetButtons() & 0x540004) == 0 && vNorm(&this->triangleMove) == 0.0f && vNorm((D3DVECTOR *)&this->stagePushX) == 0.0f) {
					this->standingIdle = 1;
				}
			}
			if (this->animationLocked == 0) {
				if (this->heldItem == ITEM_BALL) {
					this->requestedAnimation = this->idleTimer < (UINT)this->params->idleTime ? 0xB9 : 0xBA;
				} else if (this->idleTimer < (UINT)this->params->idleTime) {
					this->requestedAnimation = 0;
				} else {
					this->requestedAnimation = this->idleTimer < (UINT)this->params->longIdleTime ? 2 : 3;
				}
				PlayProfKLongIdle();
			}
		}
	}
	if (this->surfaceFlags & 0x10) {
		PlayerParams * params = this->params;
		float limit;
		if (this->slideSlopeAngle >= 0) {
			if (this->speedForwards > params->slideUpSpeedLimit) {
				this->speedForwards = params->slideUpSpeedLimit;
			}
			limit = params->slideUpSpeedLimit;
		} else {
			if (this->speedForwards > params->slideDownSpeedLimit) {
				this->speedForwards = params->slideDownSpeedLimit;
			}
			limit = params->slideDownSpeedLimit;
		}
		if (-limit > this->speedForwards) {
			this->speedForwards = -limit;
		}
	}
}

// The methods for the result of the move and what each does for the eight directions.

// Address: 0x00215200
// Layout: stand-in (member functions of other signatures cast into the type of the table)
PlayerContactMethod g_skateContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::GroundPlayerContact,
	(PlayerContactMethod)&CPlayer::GroundEnemyContact,
	(PlayerContactMethod)&CPlayer::GroundEnemyContact,
	(PlayerContactMethod)&CPlayer::SlamContact,
	(PlayerContactMethod)&CPlayer::BarricadeContact,
	(PlayerContactMethod)&CPlayer::ExplosionContact,
	(PlayerContactMethod)&CPlayer::FireContact,
	(PlayerContactMethod)&CPlayer::GunContact,
	(PlayerContactMethod)&CPlayer::ResetBoostToFlatSkate,
	(PlayerContactMethod)&CPlayer::GroundRammedContact,
	(PlayerContactMethod)&CPlayer::SlamContact
};

// Address: 0x00215230
PlayerAngleMethod g_skateMoveResultMethods[4] = {
	&CPlayer::DispatchSkateInAir, &CPlayer::DispatchSkateOnGround, &CPlayer::DispatchSkateOnRail, &CPlayer::DispatchSkateOnWall,
};

// Address: 0x00215240
PlayerMethod g_skateInAirByDirection[8] = {
	(PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge,
	(PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge, (PlayerMethod)&CPlayer::SkateOffEdge,
};

// Address: 0x00215260
PlayerMethod g_skateOnGroundByDirection[8] = {
	(PlayerMethod)&CPlayer::SkateStep, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact,
	(PlayerMethod)&CPlayer::SkateStep, (PlayerMethod)&CPlayer::SkateStep, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact,
};

// Address: 0x00215280
PlayerMethod g_skateOnRailByDirection[8] = {
	(PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind,
	(PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind,
};

// Address: 0x002152A0
PlayerMethod g_skateOnWallByDirection[8] = {
	(PlayerMethod)&CPlayer::SkateStep, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact,
	(PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact, (PlayerMethod)&CPlayer::SkateStepAfterContact,
};

// Address: 0x002152C0
float g_boostAccelScale = 6.0f;

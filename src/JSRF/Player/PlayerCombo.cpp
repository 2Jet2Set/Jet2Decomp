/* JSRF Decompilation: JSRF/Player/PlayerCombo.cpp
The throw of a bomb or the ball, the mine, the combo counter, Professor K's remarks on the player and the
popups of the tricks.
*/

#include "PlayerCombo.hpp"
#include "PlayerStateTables.hpp" // PlayerStateEntry
#include "../../MUSASHI/MMath.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Address: 0x0009B4D0
// Status: matching
void CPlayer::UpdateClearOverlay() {
	this->ClearOverlayState();
}

// Starts to throw a bomb, or the ball when isBall is set, at the player targetId, at the one locked on, or
// straight ahead when there is neither. Returns 0 while an earlier throw is under way.
// Address: 0x0009B4E0
// Status: matching
int CPlayer::ThrowBombOrBall(int isBall, int targetId) {
	if (this->throwPending != 0) {
		return 0;
	}
	this->throwsBall = isBall;
	D3DVECTOR vectors[2]; // [0] the target, [1] a scratch vector
	int direction;   // which of the eight throw animations
	if (this->lockOnPointId == -1 && targetId == -1) {
		if (isBall == 0) {
			this->projectileType = 2;
		} else {
			this->ballMode = 1;
		}
		this->projectileTarget = -1;
		this->ballTarget = -1;
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		vectors[1].x = 0.0f;
		vectors[1].y = 0.0f;
		vectors[1].z = 100.0f;
		TransformVertex(&vectors[0].x, &vectors[1].x);
		PopMatrix();
		direction = this->IsFacingBackwards() != 0 ? 7 : 0;
	} else {
		if (isBall == 0) {
			this->projectileType = 1;
		} else {
			this->ballMode = 0;
		}
		this->projectileTarget = targetId;
		RegisteredPoint * point = g_pointRegistry.FindPoint(this->lockOnPointId);
		if (point != NULL) {
			this->projectileTarget = point->owner;
		}
		CPlayer * other = (CPlayer *)g_lpActMan->GetAction((eACTID)this->projectileTarget);
		if (other != NULL) {
			this->ballTarget = other->controllerIndex;
			vectors[0] = other->position;
		} else {
			this->ballTarget = -1;
		}
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		InverseMatrix();
		TransformVertex(&vectors[1].x, &vectors[0].x);
		PopMatrix();
		int angle = ATan(vectors[1].x, vectors[1].z);
		if (this->IsFacingBackwards() != 0) {
			if (ABS(angle) <= 0x1555) {
				direction = 7;
			} else if (ABS(angle) >= 0x6AAA) {
				direction = 0;
			} else if (angle >= 0x5555) {
				direction = 2;
			} else if (angle >= 0x2AAA) {
				direction = 4;
			} else if (angle >= 0x1555) {
				direction = 6;
			} else if (angle <= -0x6AAA) {
				direction = 1;
			} else if (angle <= -0x2AAA) {
				direction = 3;
			} else {
				direction = angle > -0xE38 ? 7 : 5;
			}
		} else {
			if (ABS(angle) <= 0x1555) {
				direction = 0;
			} else if (ABS(angle) >= 0x6AAA) {
				direction = 7;
			} else if (angle >= 0x5555) {
				direction = 6;
			} else if (angle >= 0x2AAA) {
				direction = 4;
			} else if (angle >= 0x1555) {
				direction = 2;
			} else if (angle <= -0x6AAA) {
				direction = 5;
			} else if (angle <= -0x2AAA) {
				direction = 3;
			} else {
				direction = angle <= -0xE38;
			}
		}
	}
	vectors[1].x = vectors[0].x - this->position.x;
	vectors[1].z = vectors[0].z - this->position.z;
	int facing = ATan(vectors[1].x, vectors[1].z);
	PushIdentityMatrix();
	RotateY(facing);
	vectors[1].x = 0.0f;
	vectors[1].y = 0.5f;
	vectors[1].z = 0.866f;
	TransformVertex(&this->throwDirection.x, &vectors[1].x);
	PopMatrix();
	if (this->IsFacingBackwards() == 0 && (this->movementState == MOVESTATE_SKATE || this->movementState == MOVESTATE_UNDEF)) {
		this->throwWaitsForAnimation = 1;
		switch (direction) {
		case 1:
			this->throwAnimation = 0xB1;
			this->throwTimer = 6;
			break;
		case 2:
			this->throwAnimation = 0xB2;
			this->throwTimer = 6;
			break;
		case 3:
			this->throwAnimation = 0xB3;
			this->throwTimer = 6;
			break;
		case 4:
			this->throwAnimation = 0xB4;
			this->throwTimer = 6;
			break;
		case 5:
			this->throwAnimation = 0xB5;
			this->throwTimer = 6;
			break;
		case 6:
			this->throwAnimation = 0xB6;
			this->throwTimer = 6;
			break;
		case 7:
			this->throwAnimation = 0xB7;
			this->throwTimer = 6;
			break;
		default:
			this->throwAnimation = 0xB0;
			this->throwTimer = 6;
		}
		this->requestedAnimation = this->throwAnimation;
		this->currentAnimation = ePLAYERANIMATION_STAND;
		this->animationLocked = 1;
	} else {
		this->throwWaitsForAnimation = 0;
		int clip;
		switch (direction) {
		case 1:
			clip = 0x103;
			break;
		case 2:
			clip = 0x104;
			break;
		case 3:
			clip = 0x105;
			break;
		case 4:
			clip = 0x106;
			break;
		case 5:
			clip = 0x107;
			break;
		case 6:
			clip = 0x108;
			break;
		case 7:
			clip = 0x109;
			break;
		default:
			clip = 0x102;
		}
		this->throwTimer = 6;
		this->actionAnimation = clip;
		this->actionFramesLeft = (int)this->EntryAnimationFrames(clip);
		this->actionFrame = 0.0f;
		this->actionWeight = 0.0f;
	}
	this->throwPending = 1;
	this->throwCooldown = 0x1E;
	return 1;
}

// Drops a mine behind the player. Returns 0 while an earlier throw is under way.
// Address: 0x0009B9B0
// Status: matching
int CPlayer::PlaceMine() {
	if (this->throwPending != 0) {
		return 0;
	}
	this->throwsBall = 0;
	this->projectileType = 0;
	this->projectileTarget = -1;
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1]);
	D3DVECTOR offset;
	D3DVECTOR behind;
	offset.x = 0.0f;
	offset.y = 0.0f;
	offset.z = -100.0f;
	TransformVertex(&behind.x, &offset.x);
	PopMatrix();
	int direction = this->IsFacingBackwards() != 0 ? 7 : 0;
	offset.x = behind.x - this->position.x;
	offset.z = behind.z - this->position.z;
	int angle = ATan(offset.x, offset.z);
	PushIdentityMatrix();
	RotateY(angle);
	offset.x = 0.0f;
	offset.y = 0.0f;
	offset.z = 1.0f;
	TransformVertex(&this->throwDirection.x, &offset.x);
	PopMatrix();
	this->throwWaitsForAnimation = 0;
	int clip;
	switch (direction) {
	// a defect: direction is 0 or 7, so the clip is always 0x102
	case 1:
		clip = 0x103;
		this->throwTimer = 6;
		break;
	default:
		clip = 0x102;
		this->throwTimer = 6;
	}
	this->actionAnimation = clip;
	this->actionFramesLeft = (int)this->EntryAnimationFrames(clip);
	this->actionFrame = 0.0f;
	this->actionWeight = 0.0f;
	this->throwPending = 1;
	return 1;
}

// Address: 0x0009BB10
// Status: matching
void CPlayer::ResetComboLevel() {
	this->comboLevel = 0;
	this->trickType = 0;
	this->comboScore = 0;
}

// Address: 0x0009BB30
// Status: matching
void CPlayer::ResetComboCount() {
	this->comboCount = 0;
}

// Professor K remarks on certain combos: "Sweet" (30), "Crazy" (50), "Tight" (100) and "Crazy" again (200).
// Address: 0x0009BB40
// Status: matching
void CPlayer::incrementCombo() {
	this->comboCount++;
	if (testProfKMode(1, 1) && this->controllerIndex == 0) {
		switch (this->comboCount) {
		case 30:
			playProfKClip(0x19, this->charID, 0);
			break;
		case 50:
			playProfKClip(0x1A, this->charID, 0);
			break;
		case 100:
			playProfKClip(0x1B, this->charID, 0);
			break;
		case 200:
			playProfKClip(0x1C, this->charID, 0);
			break;
		}
	}
}

// Address: 0x0009BCA0
// Status: matching
void CPlayer::IncrementGrindCombo() {
	this->grindComboCount++;
	if (testProfKMode(1, 2) && this->controllerIndex == 0 && this->grindComboCount == 20) {
		playProfKClip(0x1D, this->charID, 0);
	}
}

// Address: 0x0009BCF0
// Status: matching
void CPlayer::PlayProfKGoodJob() {
	if (testProfKMode(1, 4) && this->controllerIndex == 0) {
		playProfKClip(0x1E, this->charID, 0);
	}
}

// Address: 0x0009BD30
// Status: matching
void CPlayer::PlayProfKLongIdle() {
	if (this->idleTimer == 0x4B0 && this->controllerIndex == 0) {
		if (testProfKMode(1, 8)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(0x2F, this->charID, 0);
			} else {
				playProfKClip(0x30, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BD90
// Status: matching
void CPlayer::PlayProfKLowStaminaClip() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, 0x10)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(0x43, this->charID, 0);
			} else {
				playProfKClip(0x44, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BDF0
// Status: matching
void CPlayer::PlayProfKDamageClip() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, 0x20)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(0x45, this->charID, 0);
			} else {
				playProfKClip(0x46, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BE50
// Status: matching
void CPlayer::PlayProfKDrown() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, 0x40)) {
			if (this->playerRNG(100) < 50) {   // a defect: both arms are the same
				playProfKClip(0x47, this->charID, 0);
			} else {
				playProfKClip(0x47, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BEB0
// Status: matching
void CPlayer::PlayProfKPit() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, 0x80)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(0x48, this->charID, 0);
			} else {
				playProfKClip(0x49, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BF10
// Status: matching
void CPlayer::PlayProfKGotGraffitiSoul() {
	if (this->controllerIndex == 0) {
		BOOL profKEnabled = testProfKMode(1, 0x100);
		if (profKEnabled) {
			if (this->playerRNG(100) < 50) {   // as in PlayProfKDrown
				playProfKClip(0x42, this->charID, 0);
			} else {
				playProfKClip(0x42, this->charID, 0);
			}
		}
	}
}

// Shows the popup of the trick's name, if the animation has a row in popupTable.
// Address: 0x0009BF70
// Status: matching
void CPlayer::ShowGrindPopup(int animation, int nameGroup) {
	int row = this->GetStateEntry(animation)->popupRow;
	if (row != -1) {
		UINT value;
		if (this->facingBackwards != 0) {
			value = g_trickNameIds[this->popupTable[row][1]];
		} else {
			value = g_trickNameIds[this->popupTable[row][0]];
		}
		PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
		if (cam != NULL) {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, value, nameGroup, 0);
		}
	}
}

// Address: 0x0009BFE0
// Status: matching
void CPlayer::IncrementGrindScore(UINT trickType) {
	if (trickType == this->trickType) {
		this->comboLevel++;
	} else {
		if (this->trickType == 1) {
			this->comboLevel++;
		}
		this->trickType = trickType;
	}
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = (this->hasPointRailBonus ? 0x1EA : 0) + 10;
	int multiplier;
	if (this->trickType == 3) {
		multiplier = comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = comboMultipliers[this->comboLevel][0];
	}
	PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
	if (cam != NULL) {
		ShowWindowPopup(cam->windowID, eWINDOWPOPUP_COMBOSCORE, trickScore, multiplier, this->comboScore);
	}
	this->score += multiplier * trickScore;
	this->comboScore += multiplier * trickScore;
	this->incrementCombo();
}

// As ShowGrindPopup, for a trick in the air.
// Address: 0x0009C0C0
// Status: matching
void CPlayer::ShowAirTrickPopup(int animation) {
	int row = this->GetStateEntry(animation)->popupRow;
	if (row != -1) {
		UINT value;
		if (this->facingBackwards != 0) {
			value = g_trickNameIds[this->popupTable[row][1]];
		} else {
			value = g_trickNameIds[this->popupTable[row][0]];
		}
		PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
		if (cam != NULL) {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, value, -1, 0);
		}
	}
}

// Address: 0x0009C130
// Status: matching
void CPlayer::airScore(int trickType) {
	if (trickType != 1) {
		if (trickType == this->trickType || this->trickType == 1) {
			this->comboLevel++;
		}
		this->trickType = trickType;
	}
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = (this->hasPointRailBonus ? 0x3D4 : 0) + 0x14;
	int multiplier;
	if (this->trickType == 3) {
		multiplier = comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = comboMultipliers[this->comboLevel][0];
	}
	PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
	if (cam != NULL) {
		ShowWindowPopup(cam->windowID, eWINDOWPOPUP_COMBOSCORE, trickScore, multiplier, this->comboScore);
	}
	this->score += multiplier * trickScore;
	this->comboScore += multiplier * trickScore;
	this->incrementCombo();
}

// Address: 0x0009C210
// Status: matching
void CPlayer::ShowWallridePopup() {
	PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
	if (cam != NULL) {
		ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, 2, 3, 0);
	}
}

// Address: 0x0009C240
// Status: matching
void CPlayer::wallrideHandplantScore() {
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = (this->hasPointRailBonus ? 0x5BE : 0) + 0x1E;
	int multiplier;
	if (this->trickType == 3) {
		multiplier = comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = comboMultipliers[this->comboLevel][0];
	}
	PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
	if (cam != NULL) {
		ShowWindowPopup(cam->windowID, eWINDOWPOPUP_COMBOSCORE, trickScore, multiplier, this->comboScore);
	}
	this->score += multiplier * trickScore;
	this->comboScore += multiplier * trickScore;
	this->incrementCombo();
}

// Address: 0x0009C2F0
// Status: matching
void CPlayer::ShowHandplantPopup() {
	PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
	if (cam != NULL) {
		if (this->popupTable[0x3F][0] != 0) {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, 1, 3, 0);
		} else {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, 0, 3, 0);
		}
	}
}

// Address: 0x0009C350
// Status: matching
void CPlayer::EndCombo() {
	if (this->comboCount > 0) {
		PlayerCamera * cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
		if (cam != NULL) {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKCOUNTER, this->comboCount, 0, 0);
		}
	}
	this->comboLevel = 0;
	this->trickType = 0;
	this->comboScore = 0;
	this->comboCount = 0;
	this->hasPointRailBonus = 0;
}

// Address: 0x0020E6F8
int comboMultipliers[9][2] = { { 1, 1 }, { 2, 2 }, { 4, 4 }, { 8, 8 }, { 8, 0x10 }, { 8, 0x10 }, { 8, 0x10 }, { 8, 0x10 }, { 8, 0x10 } };

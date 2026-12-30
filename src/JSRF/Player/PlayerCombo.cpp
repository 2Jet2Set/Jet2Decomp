/* JSRF Decompilation: JSRF/Player/PlayerCombo.cpp
The throw of a bomb or the ball, the mine, the combo counter, Professor K's remarks on the player and the
popups of the tricks.
*/

#include "PlayerCombo.hpp"
#include "PlayerStateTables.hpp" // PlayerStateEntry
#include "../Hud/CMessageWindowManager.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x0009B4D0
// Status: matching
void CPlayer::UpdateHideTagSizeAndTarget() {
	this->HideTagSizeAndTarget();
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
			this->projectileType = ePROJECTILE_FALLING;
		} else {
			this->ballMode = CCarriedBall::THROW_LAUNCH;
		}
		this->projectileTarget = -1;
		this->ballTarget = -1;
		PushIdentityMatrix();
		TranslateCoord(&this->position);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		vectors[1].x = 0.0f;
		vectors[1].y = 0.0f;
		vectors[1].z = 100.0f;
		TransformVertex(&vectors[0], &vectors[1]);
		PopMatrix();
		direction = this->IsFacingBackwards() != 0 ? eTHROW_BEHIND : eTHROW_AHEAD;
	} else {
		if (isBall == 0) {
			this->projectileType = ePROJECTILE_HOMING;
		} else {
			this->ballMode = CCarriedBall::THROW_PASS;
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
		TranslateCoord(&this->position);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1]);
		InverseMatrix();
		TransformVertex(&vectors[1], &vectors[0]);
		PopMatrix();
		int angle = ATan(vectors[1].x, vectors[1].z);
		if (this->IsFacingBackwards() != 0) {
			if (ABS(angle) <= DEG(30)) {
				direction = eTHROW_BEHIND;
			} else if (ABS(angle) >= DEG(150)) {
				direction = eTHROW_AHEAD;
			} else if (angle >= DEG(120)) {
				direction = eTHROW_AHEADRIGHT;
			} else if (angle >= DEG(60)) {
				direction = eTHROW_RIGHT;
			} else if (angle >= DEG(30)) {
				direction = eTHROW_BEHINDRIGHT;
			} else if (angle <= -DEG(150)) {
				direction = eTHROW_AHEADLEFT;
			} else if (angle <= -DEG(60)) {
				direction = eTHROW_LEFT;
			} else {
				direction = angle > -DEG(20) ? eTHROW_BEHIND : eTHROW_BEHINDLEFT;
			}
		} else {
			if (ABS(angle) <= DEG(30)) {
				direction = eTHROW_AHEAD;
			} else if (ABS(angle) >= DEG(150)) {
				direction = eTHROW_BEHIND;
			} else if (angle >= DEG(120)) {
				direction = eTHROW_BEHINDRIGHT;
			} else if (angle >= DEG(60)) {
				direction = eTHROW_RIGHT;
			} else if (angle >= DEG(30)) {
				direction = eTHROW_AHEADRIGHT;
			} else if (angle <= -DEG(150)) {
				direction = eTHROW_BEHINDLEFT;
			} else if (angle <= -DEG(60)) {
				direction = eTHROW_LEFT;
			} else {
				direction = angle <= -DEG(20);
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
	TransformVertex(&this->throwDirection, &vectors[1]);
	PopMatrix();
	if (this->IsFacingBackwards() == 0 && (this->movementState == MOVESTATE_SKATE || this->movementState == MOVESTATE_UNDEF)) {
		this->throwWaitsForAnimation = 1;
		switch (direction) {
		case eTHROW_AHEADLEFT:
			this->throwAnimation = ePLAYERANIMATION_THROWAHEADLEFT;
			this->throwTimer = 6;
			break;
		case eTHROW_AHEADRIGHT:
			this->throwAnimation = ePLAYERANIMATION_THROWAHEADRIGHT;
			this->throwTimer = 6;
			break;
		case eTHROW_LEFT:
			this->throwAnimation = ePLAYERANIMATION_THROWLEFT;
			this->throwTimer = 6;
			break;
		case eTHROW_RIGHT:
			this->throwAnimation = ePLAYERANIMATION_THROWRIGHT;
			this->throwTimer = 6;
			break;
		case eTHROW_BEHINDLEFT:
			this->throwAnimation = ePLAYERANIMATION_THROWBEHINDLEFT;
			this->throwTimer = 6;
			break;
		case eTHROW_BEHINDRIGHT:
			this->throwAnimation = ePLAYERANIMATION_THROWBEHINDRIGHT;
			this->throwTimer = 6;
			break;
		case eTHROW_BEHIND:
			this->throwAnimation = ePLAYERANIMATION_THROWBEHIND;
			this->throwTimer = 6;
			break;
		default:
			this->throwAnimation = ePLAYERANIMATION_THROWAHEAD;
			this->throwTimer = 6;
		}
		this->requestedAnimation = this->throwAnimation;
		this->currentAnimation = ePLAYERANIMATION_STAND;
		this->animationLocked = 1;
	} else {
		this->throwWaitsForAnimation = 0;
		int clip;
		switch (direction) {
		case eTHROW_AHEADLEFT:
			clip = ePLAYERMOTION_THROWAHEADLEFT;
			break;
		case eTHROW_AHEADRIGHT:
			clip = ePLAYERMOTION_THROWAHEADRIGHT;
			break;
		case eTHROW_LEFT:
			clip = ePLAYERMOTION_THROWLEFT;
			break;
		case eTHROW_RIGHT:
			clip = ePLAYERMOTION_THROWRIGHT;
			break;
		case eTHROW_BEHINDLEFT:
			clip = ePLAYERMOTION_THROWBEHINDLEFT;
			break;
		case eTHROW_BEHINDRIGHT:
			clip = ePLAYERMOTION_THROWBEHINDRIGHT;
			break;
		case eTHROW_BEHIND:
			clip = ePLAYERMOTION_THROWBEHIND;
			break;
		default:
			clip = ePLAYERMOTION_THROWAHEAD;
		}
		this->throwTimer = 6;
		this->actionAnimation = clip;
		this->actionFramesLeft = (int)this->EntryAnimationFrames(clip);
		this->actionFrame = 0.0f;
		this->actionWeight = 0.0f;
	}
	this->throwPending = 1;
	this->throwCooldown = 30;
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
	this->projectileType = ePROJECTILE_MINE;
	this->projectileTarget = -1;
	PushIdentityMatrix();
	TranslateCoord(&this->position);
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1]);
	D3DVECTOR offset;
	D3DVECTOR behind;
	offset.x = 0.0f;
	offset.y = 0.0f;
	offset.z = -100.0f;
	TransformVertex(&behind, &offset);
	PopMatrix();
	int direction = this->IsFacingBackwards() != 0 ? eTHROW_BEHIND : eTHROW_AHEAD;
	offset.x = behind.x - this->position.x;
	offset.z = behind.z - this->position.z;
	int angle = ATan(offset.x, offset.z);
	PushIdentityMatrix();
	RotateY(angle);
	offset.x = 0.0f;
	offset.y = 0.0f;
	offset.z = 1.0f;
	TransformVertex(&this->throwDirection, &offset);
	PopMatrix();
	this->throwWaitsForAnimation = 0;
	int clip;
	switch (direction) {
	// a defect: direction is 0 or 7, so the throw is always the one ahead
	case eTHROW_AHEADLEFT:
		clip = ePLAYERMOTION_THROWAHEADLEFT;
		this->throwTimer = 6;
		break;
	default:
		clip = ePLAYERMOTION_THROWAHEAD;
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
	this->trickType = eTRICK_NONE;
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
	if (testProfKMode(1, ePROFKPLAYER_COMBO) && this->controllerIndex == 0) {
		switch (this->comboCount) {
		case 30:
			playProfKClip(ePROFKCLIP_SWEET, this->charID, 0);
			break;
		case 50:
			playProfKClip(ePROFKCLIP_CRAZY, this->charID, 0);
			break;
		case 100:
			playProfKClip(ePROFKCLIP_TIGHT, this->charID, 0);
			break;
		case 200:
			playProfKClip(ePROFKCLIP_CRAZYAGAIN, this->charID, 0);
			break;
		}
	}
}

// Address: 0x0009BCA0
// Status: matching
void CPlayer::IncrementGrindCombo() {
	this->grindComboCount++;
	if (testProfKMode(1, ePROFKPLAYER_GRINDCOMBO) && this->controllerIndex == 0 && this->grindComboCount == 20) {
		playProfKClip(ePROFKCLIP_GRINDCOMBO, this->charID, 0);
	}
}

// Address: 0x0009BCF0
// Status: matching
void CPlayer::PlayProfKGoodJob() {
	if (testProfKMode(1, ePROFKPLAYER_GOODJOB) && this->controllerIndex == 0) {
		playProfKClip(ePROFKCLIP_GOODJOB, this->charID, 0);
	}
}

// Address: 0x0009BD30
// Status: matching
void CPlayer::PlayProfKLongIdle() {
	if (this->idleTimer == 0x4B0 && this->controllerIndex == 0) {
		if (testProfKMode(1, ePROFKPLAYER_LONGIDLE)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(ePROFKCLIP_GETMOVING, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_STANDALLDAY, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BD90
// Status: matching
void CPlayer::PlayProfKLowStaminaClip() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, ePROFKPLAYER_LOWSTAMINA)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(ePROFKCLIP_DONTLOOKGOOD, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_INTROUBLE, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BDF0
// Status: matching
void CPlayer::PlayProfKDamageClip() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, ePROFKPLAYER_BURNS)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(ePROFKCLIP_FLAMMABLE, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_FIREBALL, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BE50
// Status: matching
void CPlayer::PlayProfKDrown() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, ePROFKPLAYER_DROWNS)) {
			if (this->playerRNG(100) < 50) {   // a defect: both arms are the same
				playProfKClip(ePROFKCLIP_LAUGHS, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_LAUGHS, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BEB0
// Status: matching
void CPlayer::PlayProfKPit() {
	if (this->controllerIndex == 0) {
		if (testProfKMode(1, ePROFKPLAYER_PIT)) {
			if (this->playerRNG(100) < 50) {
				playProfKClip(ePROFKCLIP_UHOH, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_SAYONARA, this->charID, 0);
			}
		}
	}
}

// Address: 0x0009BF10
// Status: matching
void CPlayer::PlayProfKGotGraffitiSoul() {
	if (this->controllerIndex == 0) {
		BOOL profKEnabled = testProfKMode(1, ePROFKPLAYER_GRAFFITISOUL);
		if (profKEnabled) {
			if (this->playerRNG(100) < 50) {   // as in PlayProfKDrown
				playProfKClip(ePROFKCLIP_GRAFFITISOUL, this->charID, 0);
			} else {
				playProfKClip(ePROFKCLIP_GRAFFITISOUL, this->charID, 0);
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
		if (this->trickType == eTRICK_START) {
			this->comboLevel++;
		}
		this->trickType = trickType;
	}
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = this->hasPointRailBonus ? 500 : 10;
	int multiplier;
	if (this->trickType == eTRICK_Y) {
		multiplier = g_comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = g_comboMultipliers[this->comboLevel][0];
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
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, value, eTRICKNAME_AIR, 0);
		}
	}
}

// Address: 0x0009C130
// Status: matching
void CPlayer::airScore(int trickType) {
	if (trickType != eTRICK_START) {
		if (trickType == this->trickType || this->trickType == eTRICK_START) {
			this->comboLevel++;
		}
		this->trickType = trickType;
	}
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = this->hasPointRailBonus ? 1000 : 20;
	int multiplier;
	if (this->trickType == eTRICK_Y) {
		multiplier = g_comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = g_comboMultipliers[this->comboLevel][0];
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
		ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, eINVERTNAME_WALLRIDE, eTRICKNAME_INVERT, 0);
	}
}

// Address: 0x0009C240
// Status: matching
void CPlayer::wallrideHandplantScore() {
	if (this->comboLevel > 8) {
		this->comboLevel = 8;
	}
	int trickScore = this->hasPointRailBonus ? 1500 : 30;
	int multiplier;
	if (this->trickType == eTRICK_Y) {
		multiplier = g_comboMultipliers[this->comboLevel][1];
	} else {
		multiplier = g_comboMultipliers[this->comboLevel][0];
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
		if (this->popupTable[63][0] != 0) {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, eINVERTNAME_ROCKNROLL, eTRICKNAME_INVERT, 0);
		} else {
			ShowWindowPopup(cam->windowID, eWINDOWPOPUP_TRICKNAME, eINVERTNAME_INVERT, eTRICKNAME_INVERT, 0);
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
	this->trickType = eTRICK_NONE;
	this->comboScore = 0;
	this->comboCount = 0;
	this->hasPointRailBonus = 0;
}

// Address: 0x0020E6F8
int g_comboMultipliers[9][2] = {
	{ 1, 1 },
	{ 2, 2 },
	{ 4, 4 },
	{ 8, 8 },
	{ 8, 16 },
	{ 8, 16 },
	{ 8, 16 },
	{ 8, 16 },
	{ 8, 16 }
};

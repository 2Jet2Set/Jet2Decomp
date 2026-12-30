/* JSRF Decompilation: JSRF/Player/PlayerStateTables.cpp
The tables of the player's animations and what reads them: the entry and the animation for an id, the next
animation of a combo or a trick, and EnterSkate.
*/

#include "PlayerStateTables.hpp"

// The variant GetStateEntry gives, where the original inlines it
static inline PlayerStateEntry * stateEntry(CPlayer * player, int id) {
	if (player->facingBackwards != 0) {
		return &g_playerStateEntries[id].facingBackwards;
	}
	return &g_playerStateEntries[id].normal;
}

// Address: 0x000A0120
// Status: matching
PlayerStateEntry * CPlayer::GetStateEntry(int animationId) {
	if (this->facingBackwards != 0) {
		return &g_playerStateEntries[animationId].facingBackwards;
	}
	return &g_playerStateEntries[animationId].normal;
}

// The animation of the entry, the tired one when the player is tired and there is one (not with ignoreTired).
// Address: 0x000A0150
// Status: matching
Motion * CPlayer::EntryAnimation(int animationId, int ignoreTired) {
	if (this->stamina < this->stats->tiredStamina || this->tiredTimer > 0) {
		int index = g_playerAnimEntries[animationId].tiredFileIndex;
		if (index >= 0 && ignoreTired == 0) {
			return this->animationFiles[index];
		}
	}
	return this->animationFiles[g_playerAnimEntries[animationId].fileIndex];
}

// The index of that animation in the player's file, -1 for a negative id.
// Address: 0x000A01A0
// Status: matching
int CPlayer::EntryAnimationIndex(int animationId) {
	if (animationId >= 0) {
		if (this->stamina < this->stats->tiredStamina || this->tiredTimer > 0) {
			int index = g_playerAnimEntries[animationId].tiredFileIndex;
			if (index >= 0) {
				return index;
			}
		}
		return g_playerAnimEntries[animationId].fileIndex;
	}
	return -1;
}

// Address: 0x000A01F0
// Status: matching
Motion * CPlayer::EntryAnimationVariant(int animationId, int variant) {
	switch (variant) {
	case 1:
		if (g_playerAnimEntries[animationId].positiveLeanFileIndex >= 0) {
			return this->animationFiles[g_playerAnimEntries[animationId].positiveLeanFileIndex];
		}
		break;
	case 2:
		if (g_playerAnimEntries[animationId].negativeLeanFileIndex >= 0) {
			return this->animationFiles[g_playerAnimEntries[animationId].negativeLeanFileIndex];
		}
		break;
	}
	return this->animationFiles[g_playerAnimEntries[animationId].fileIndex];
}

// Address: 0x000A0240
// Status: matching
int CPlayer::IsAnimationOnce(int animationId) {
	return g_playerAnimEntries[animationId].playsOnce;
}

// Address: 0x000A0260
// Status: matching
UINT CPlayer::GetAnimationFlags(int animationId) {
	return g_playerAnimEntries[animationId].moveFlags;
}

// The frames of the animation, doubled (it runs at half a frame per frame).
// Address: 0x000A0280
// Status: matching
float CPlayer::EntryAnimationFrames(int animationId) {
	Motion * animation;
	int index;
	if ((this->stamina < this->stats->tiredStamina || this->tiredTimer > 0) && (index = g_playerAnimEntries[animationId].tiredFileIndex) >= 0) {
		animation = this->animationFiles[index];
	} else {
		animation = this->animationFiles[g_playerAnimEntries[animationId].fileIndex];
	}
	float frames = (float)animation->frames;
	return frames + frames;
}

// Address: 0x000A02E0
// Status: matching
int CPlayer::IsFallingBackward() {
	return (stateEntry(this, this->currentAnimation)->flags & eSTATEFLAG_FALLSBACKWARD) != 0;
}

// Whether the player faces backwards: it is set and the animation does not turn it ahead,
// or the animation shows it so.
// Address: 0x000A0320
// Status: matching
BOOL CPlayer::IsFacingBackwards() {
	if ((this->facingBackwards != 0 && (stateEntry(this, this->currentAnimation)->flags & eSTATEFLAG_FORWARDSAFTER) == 0) || (stateEntry(this, this->currentAnimation)->flags & eSTATEFLAG_BACKWARDSAFTER) != 0) {
		return 1;
	}
	return 0;
}

// Steps grindComboSide between 0 and 1 and picks the first animation of the combo: from comboStarts for a
// player that faces backwards, else 0x4C or 0x48.
// Address: 0x000A0370
// Status: matching
int CPlayer::PickComboAnimation() {
	this->grindComboSide = (this->grindComboSide - 1) & 1;
	if ((this->facingBackwards != 0 && (stateEntry(this, this->currentAnimation)->flags & eSTATEFLAG_FORWARDSAFTER) == 0) || (stateEntry(this, this->currentAnimation)->flags & eSTATEFLAG_BACKWARDSAFTER) != 0) {
		int value = this->comboStarts[this->grindComboSide + 4];
		this->grindComboStep = value;
		return g_comboStartAnimations[value];
	}
	this->grindComboStep = 0;
	int animation = this->grindComboSide != 0 ? ePLAYERANIMATION_GRINDFRONT2 : ePLAYERANIMATION_GRINDFRONT1;
	return animation;
}

// Address: 0x000A0400
// Status: matching
int CPlayer::TurnAroundAnimation() {
	if (this->facingBackwards != 0) {
		this->facingBackwards = 0;
		this->grindComboStep = this->grindComboStep + 1;
		if ((UINT)this->grindComboStep >= 6) {
			this->grindComboStep = 0;
		}
		return g_turnComboAnimations[this->grindComboStep];
	}
	this->facingBackwards = 1;
	if (this->currentAnimation != ePLAYERANIMATION_GRINDFRONT1 && this->currentAnimation != ePLAYERANIMATION_GRINDFRONT2) {
		this->currentAnimation = ePLAYERANIMATION_STAND;
		return g_turnComboAnimations[this->grindComboStep];
	}
	this->currentAnimation = ePLAYERANIMATION_STAND;
	int value = this->comboStarts[this->grindComboSide + 2];
	this->grindComboStep = value;
	return g_comboSideAnimations[this->grindComboSide + value * 2];
}

// Address: 0x000A0490
// Status: matching
int CPlayer::AdvanceComboAnimation() {
	if (this->currentAnimation != ePLAYERANIMATION_GRINDFRONT1 && this->currentAnimation != ePLAYERANIMATION_GRINDFRONT2) {
		this->grindComboStep = this->grindComboStep + 1;
		if ((UINT)this->grindComboStep >= 6) {
			this->grindComboStep = 0;
		}
		return g_comboFollowAnimations[this->grindComboStep];
	}
	int value = this->comboStarts[this->grindComboSide];
	this->grindComboStep = value;
	return g_comboSideAnimations[this->grindComboSide + value * 2];
}

// Address: 0x000A04F0
// Status: matching
int CPlayer::NextJumpTrickAnimation() {
	UINT value = g_jumpTrickAnimations[this->trickIndex];
	this->trickIndex = this->trickIndex + 1;
	if ((UINT)this->trickIndex >= 4) {
		this->trickIndex = 0;
	}
	return value;
}

// Address: 0x000A0520
// Status: matching
int CPlayer::NextXTrickAnimation() {
	UINT value = g_xTrickAnimations[this->trickIndex];
	this->trickIndex = this->trickIndex + 1;
	if ((UINT)this->trickIndex >= 4) {
		this->trickIndex = 0;
	}
	return value;
}

// Address: 0x000A0550
// Status: matching
int CPlayer::NextYTrickAnimation() {
	UINT value = g_yTrickAnimations[this->trickIndex];
	this->trickIndex = this->trickIndex + 1;
	if ((UINT)this->trickIndex >= 4) {
		this->trickIndex = 0;
	}
	return value;
}

// Reads pathStep and pathLookahead of the animation from grindPathRows, or 2 and 4 for one that is not in the
// list.
// Address: 0x000A0580
// Status: matching
void CPlayer::LoadGrindPathStep() {
	UINT i = 0;
	do {
		if (g_grindPathAnimations[i] == (UINT)this->currentAnimation) {
			if (this->facingBackwards != 0) {
				GrindPathRow * row = &this->grindPathRows[i];
				this->pathStep = row->values[8];
				this->pathLookahead = ABS(row->values[11] - row->values[8]);
			} else {
				GrindPathRow * row = &this->grindPathRows[i];
				this->pathStep = row->values[2];
				this->pathLookahead = ABS(row->values[5] - row->values[2]);
			}
			return;
		}
		i++;
	} while (i < 0x20);
	this->pathStep = 2.0f;
	this->pathLookahead = 4.0f;
}

// Starts to skate; landingKind is an eLANDING.
// Address: 0x000A0610
// Status: matching
void CPlayer::EnterSkate(int landingKind) {
	if (this->cameraMode != CAMMODE_LOCKON) {
		this->cameraMode = CAMMODE_DEFAULT;
	}
	this->dashTimer = 0;
	this->dashCooldown = 0;
	this->boostPoseWeight = 0;
	this->fastSkateBlend = 0;
	this->idleTimer = 0;
	this->skipRailSearch = 0;
	this->lastWallPlane = 0;
	this->braking = 0;
	this->brakeAnimationActive = 0;
	this->turningAround = 0;
	this->animationLocked = 0;
	this->sliding = 0;
	this->skateLean = 0;
	this->stickReleased = 0;
	switch (landingKind) {
	case eLANDING_HIGH:
		this->requestedAnimation = ePLAYERANIMATION_LANDHIGH;
		CreateLandingEffect();
		this->animationLocked = 1;
		PlayLanding();
		break;
	case eLANDING_MIDDLE:
		this->requestedAnimation = ePLAYERANIMATION_LANDMIDDLE;
		CreateLandingEffect();
		this->animationLocked = 1;
		PlayLanding();
		break;
	case eLANDING_LOW:
		this->requestedAnimation = ePLAYERANIMATION_LANDLOW;
		CreateLandingEffect();
		this->animationLocked = 1;
		PlayLanding();
		break;
	case eLANDING_LONGFALL:
		this->requestedAnimation = ePLAYERANIMATION_LANDLONGFALL;
		CreateLandingEffect();
		this->animationLocked = 1;
		PlayLanding();
		break;
	case eLANDING_HURT:
		this->requestedAnimation = ePLAYERANIMATION_LANDLONGFALL;
		DealDamage(this->stats->damageFall, eHITVOICE_CRASH, eHITEFFECT_SLAM, 1);
		CreateLandingEffect();
		this->speedForwards = this->speedForwards * 0.5f;
		this->animationLocked = 1;
		PlayLanding();
		break;
	case eLANDING_CRASH:
		CrashLand();
		PlayHeavyLanding();
		return;
	}
	StopFallVoice();
	EndCombo();
	this->framesGrinded = this->grindLongest;
	this->framesVerticalGrinded = this->verticalGrindLongest;
	this->layersDisabled = 0;
	this->grindLongest = 0;
	this->verticalGrindLongest = 0;
	this->movementState = MOVESTATE_SKATE;
	this->airComboXTrickCount = this->airXTricks;
	this->airComboYTrickCount = this->airYTricks;
	this->airComboCount = this->airTricks;
}

// Address: 0x0020E910
PlayerAnimEntry g_playerAnimEntries[294] = {
	{ 93, 94, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SKATE1
	{ 57, 58, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SKATE2
	{ 59, 60, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SKATE3
	{ 61, 62, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SKATE4
	{ 65, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_LEANRIGHTSLOW
	{ 66, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_LEANRIGHT
	{ 67, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_LEANLEFTSLOW
	{ 68, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_LEANLEFT
	{ 30, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_BOOST
	{ 69, -1, -1, -1, TRUE, 0 }, // 0x9
	{ 0, -1, -1, -1, TRUE, 0 }, // 0xA
	{ 1, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BRAKEMIDDLE
	{ 2, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BRAKESLOW
	{ 4, -1, -1, -1, TRUE, eANIMFLAG_DUST1 }, // ePLAYERMOTION_BRAKEFAST
	{ 77, 78, -1, -1, FALSE, 0 }, // ePLAYERMOTION_ROLL
	{ 79, 80, -1, -1, FALSE, 0 }, // ePLAYERMOTION_ROLLSLOPE
	{ 83, -1, -1, -1, FALSE, 0 }, // 0x10
	{ 84, -1, -1, -1, FALSE, 0 }, // 0x11
	{ 6, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_STILL
	{ 39, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPFASTSTART
	{ 40, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPFAST
	{ 41, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_JUMPFASTFALL
	{ 42, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDHIGH
	{ 43, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPMIDDLESTART
	{ 44, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPMIDDLE
	{ 45, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_JUMPMIDDLEFALL
	{ 46, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDMIDDLE
	{ 47, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPSLOWSTART
	{ 48, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPSLOW
	{ 49, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_JUMPSLOWFALL
	{ 50, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDLOW
	{ 51, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPSTANDINGSTART
	{ 52, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPSTANDING
	{ 53, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_JUMPSTANDINGFALL
	{ 54, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDSTANDING
	{ 8, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALL
	{ 10, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDLONGFALL
	{ 10, -1, -1, -1, TRUE, eANIMFLAG_DUST1 }, // ePLAYERMOTION_LANDLONGFALLDUST
	{ 129, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK1
	{ 130, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK2
	{ 131, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK3
	{ 132, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK4
	{ 125, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK1BACKWARDS
	{ 126, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK2BACKWARDS
	{ 127, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK3BACKWARDS
	{ 128, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK4BACKWARDS
	{ 95, -1, -1, -1, TRUE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDELEFTSTART
	{ 97, -1, -1, -1, FALSE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDELEFT
	{ 99, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDELEFTDROP
	{ 101, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDELEFTJUMP
	{ 103, -1, -1, -1, TRUE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDERIGHTSTART
	{ 105, -1, -1, -1, FALSE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDERIGHT
	{ 107, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDERIGHTDROP
	{ 109, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDERIGHTJUMP
	{ 111, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_PUSHED
	{ 113, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITLEFT
	{ 115, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITRIGHT
	{ 16, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_KNOCKBACKWARD
	{ 18, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLBACKWARD
	{ 20, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDBACKWARD
	{ 22, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_KNOCKFORWARD
	{ 24, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLFORWARD
	{ 26, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDFORWARD
	{ 28, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLVOICE
	{ 275, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HALFPIPEUP
	{ 274, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HALFPIPEDOWN
	{ 30, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HALFPIPEPUSH
	{ 285, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANT
	{ 286, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HANDPLANTHOLD
	{ 287, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANTEND
	{ 282, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANT2
	{ 283, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HANDPLANT2HOLD
	{ 284, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANT2END
	{ 63, 64, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SKATEBACKWARDS
	{ 3, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BRAKEBACKWARDS
	{ 5, -1, -1, -1, TRUE, eANIMFLAG_DUST0 }, // ePLAYERMOTION_BRAKEFASTBACKWARDS
	{ 81, 82, -1, -1, FALSE, 0 }, // ePLAYERMOTION_ROLLBACKWARDS
	{ 7, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_STILLBACKWARDS
	{ 31, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPSTARTBACKWARDS
	{ 32, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPBACKWARDS
	{ 33, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_JUMPFALLBACKWARDS
	{ 34, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPLANDINGBACKWARDS
	{ 9, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLBACKWARDS
	{ 11, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDLONGFALLBACKWARDS
	{ 11, -1, -1, -1, TRUE, eANIMFLAG_DUST1 }, // ePLAYERMOTION_LANDLONGFALLDUSTBACKWARDS
	{ 117, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK1BACKWARDS
	{ 118, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK2BACKWARDS
	{ 119, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK3BACKWARDS
	{ 120, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_JUMPTRICK4BACKWARDS
	{ 121, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK1
	{ 122, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK2
	{ 123, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK3
	{ 124, -1, -1, -1, TRUE, eANIMFLAG_RIBBONS }, // ePLAYERMOTION_YTRICK4
	{ 96, -1, -1, -1, TRUE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDELEFTSTARTBACKWARDS
	{ 98, -1, -1, -1, FALSE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDELEFTBACKWARDS
	{ 100, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDELEFTDROPBACKWARDS
	{ 102, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDELEFTJUMPBACKWARDS
	{ 104, -1, -1, -1, TRUE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDERIGHTSTARTBACKWARDS
	{ 106, -1, -1, -1, FALSE, eANIMFLAG_SKATETRAIL }, // ePLAYERMOTION_WALLRIDERIGHTBACKWARDS
	{ 108, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDERIGHTDROPBACKWARDS
	{ 110, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_WALLRIDERIGHTJUMPBACKWARDS
	{ 112, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_PUSHEDBACKWARDS
	{ 114, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITLEFTBACKWARDS
	{ 116, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITRIGHTBACKWARDS
	{ 17, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_KNOCKFORWARDBACKWARDS
	{ 19, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLFORWARDBACKWARDS
	{ 21, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDFORWARDBACKWARDS
	{ 23, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_KNOCKBACKWARDBACKWARDS
	{ 25, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLBACKWARDBACKWARDS
	{ 27, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LANDBACKWARDBACKWARDS
	{ 29, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_FALLVOICEBACKWARDS
	{ 273, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HALFPIPEUPBACKWARDS
	{ 272, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HALFPIPEDOWNBACKWARDS
	{ 81, 82, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HALFPIPEPUSHBACKWARDS
	{ 276, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANTBACKWARDS
	{ 277, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HANDPLANTHOLDBACKWARDS
	{ 278, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANTENDBACKWARDS
	{ 279, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANT2BACKWARDS
	{ 280, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HANDPLANT2HOLDBACKWARDS
	{ 281, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HANDPLANT2ENDBACKWARDS
	{ 55, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SLIPUP
	{ 56, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_SLIPDOWN
	{ 87, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_TURNROUND
	{ 88, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_TURNROUNDBACKWARDS
	{ 35, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPTURNSTARTBACKWARDS
	{ 36, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPTURNBACKWARDS
	{ 37, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPTURNSTART
	{ 38, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_JUMPTURN
	{ 133, -1, 133, 133, TRUE, 0 }, // ePLAYERMOTION_GRIND1START
	{ 134, -1, 135, 136, FALSE, 0 }, // ePLAYERMOTION_GRIND1
	{ 137, -1, 137, 137, TRUE, 0 }, // ePLAYERMOTION_GRIND1JUMP
	{ 193, -1, 193, 193, TRUE, 0 }, // ePLAYERMOTION_GRIND1TURNBACKWARDS
	{ 205, -1, 205, 205, TRUE, 0 }, // ePLAYERMOTION_GRIND2NEXT
	{ 138, -1, 138, 138, TRUE, 0 }, // ePLAYERMOTION_GRIND1STARTBACKWARDS
	{ 139, -1, 140, 141, FALSE, 0 }, // ePLAYERMOTION_GRIND1BACKWARDS
	{ 142, -1, 142, 142, TRUE, 0 }, // ePLAYERMOTION_GRIND1JUMPBACKWARDS
	{ 194, -1, 194, 194, TRUE, 0 }, // ePLAYERMOTION_GRIND2TURN
	{ 206, -1, 206, 206, TRUE, 0 }, // ePLAYERMOTION_GRIND2NEXTBACKWARDS
	{ 143, -1, 143, 143, TRUE, 0 }, // ePLAYERMOTION_GRIND2START
	{ 144, -1, 145, 146, FALSE, 0 }, // ePLAYERMOTION_GRIND2
	{ 147, -1, 147, 147, TRUE, 0 }, // ePLAYERMOTION_GRIND2JUMP
	{ 195, -1, 195, 195, TRUE, 0 }, // ePLAYERMOTION_GRIND2TURNBACKWARDS
	{ 207, -1, 207, 207, TRUE, 0 }, // ePLAYERMOTION_GRIND3NEXT
	{ 148, -1, 148, 148, TRUE, 0 }, // ePLAYERMOTION_GRIND2STARTBACKWARDS
	{ 149, -1, 150, 151, FALSE, 0 }, // ePLAYERMOTION_GRIND2BACKWARDS
	{ 152, -1, 152, 152, TRUE, 0 }, // ePLAYERMOTION_GRIND2JUMPBACKWARDS
	{ 196, -1, 196, 196, TRUE, 0 }, // ePLAYERMOTION_GRIND3TURN
	{ 208, -1, 208, 208, TRUE, 0 }, // ePLAYERMOTION_GRIND3NEXTBACKWARDS
	{ 153, -1, 153, 153, TRUE, 0 }, // ePLAYERMOTION_GRIND3START
	{ 154, -1, 155, 156, FALSE, 0 }, // ePLAYERMOTION_GRIND3
	{ 157, -1, 157, 157, TRUE, 0 }, // ePLAYERMOTION_GRIND3JUMP
	{ 197, -1, 197, 197, TRUE, 0 }, // ePLAYERMOTION_GRIND3TURNBACKWARDS
	{ 209, -1, 209, 209, TRUE, 0 }, // ePLAYERMOTION_GRIND4NEXT
	{ 158, -1, 158, 158, TRUE, 0 }, // ePLAYERMOTION_GRIND3STARTBACKWARDS
	{ 159, -1, 160, 161, FALSE, 0 }, // ePLAYERMOTION_GRIND3BACKWARDS
	{ 162, -1, 162, 162, TRUE, 0 }, // ePLAYERMOTION_GRIND3JUMPBACKWARDS
	{ 198, -1, 198, 198, TRUE, 0 }, // ePLAYERMOTION_GRIND4TURN
	{ 210, -1, 210, 210, TRUE, 0 }, // ePLAYERMOTION_GRIND4NEXTBACKWARDS
	{ 163, -1, 163, 163, TRUE, 0 }, // ePLAYERMOTION_GRIND4START
	{ 164, -1, 165, 166, FALSE, 0 }, // ePLAYERMOTION_GRIND4
	{ 167, -1, 167, 167, TRUE, 0 }, // ePLAYERMOTION_GRIND4JUMP
	{ 199, -1, 199, 199, TRUE, 0 }, // ePLAYERMOTION_GRIND4TURNBACKWARDS
	{ 211, -1, 211, 211, TRUE, 0 }, // ePLAYERMOTION_GRIND5NEXT
	{ 168, -1, 168, 168, TRUE, 0 }, // ePLAYERMOTION_GRIND4STARTBACKWARDS
	{ 169, -1, 170, 171, FALSE, 0 }, // ePLAYERMOTION_GRIND4BACKWARDS
	{ 172, -1, 172, 172, TRUE, 0 }, // ePLAYERMOTION_GRIND4JUMPBACKWARDS
	{ 200, -1, 200, 200, TRUE, 0 }, // ePLAYERMOTION_GRIND5TURN
	{ 212, -1, 212, 212, TRUE, 0 }, // ePLAYERMOTION_GRIND5NEXTBACKWARDS
	{ 173, -1, 173, 173, TRUE, 0 }, // ePLAYERMOTION_GRIND5START
	{ 174, -1, 175, 176, FALSE, 0 }, // ePLAYERMOTION_GRIND5
	{ 177, -1, 177, 177, TRUE, 0 }, // ePLAYERMOTION_GRIND5JUMP
	{ 201, -1, 201, 201, TRUE, 0 }, // ePLAYERMOTION_GRIND5TURNBACKWARDS
	{ 213, -1, 213, 213, TRUE, 0 }, // ePLAYERMOTION_GRIND6NEXT
	{ 178, -1, 178, 178, TRUE, 0 }, // ePLAYERMOTION_GRIND5STARTBACKWARDS
	{ 179, -1, 180, 181, FALSE, 0 }, // ePLAYERMOTION_GRIND5BACKWARDS
	{ 182, -1, 182, 182, TRUE, 0 }, // ePLAYERMOTION_GRIND5JUMPBACKWARDS
	{ 202, -1, 202, 202, TRUE, 0 }, // ePLAYERMOTION_GRIND6TURN
	{ 214, -1, 214, 214, TRUE, 0 }, // ePLAYERMOTION_GRIND6NEXTBACKWARDS
	{ 183, -1, 183, 183, TRUE, 0 }, // ePLAYERMOTION_GRIND6START
	{ 184, -1, 185, 186, FALSE, 0 }, // ePLAYERMOTION_GRIND6
	{ 187, -1, 187, 187, TRUE, 0 }, // ePLAYERMOTION_GRIND6JUMP
	{ 203, -1, 203, 203, TRUE, 0 }, // ePLAYERMOTION_GRIND6TURNBACKWARDS
	{ 215, -1, 215, 215, TRUE, 0 }, // ePLAYERMOTION_GRIND1NEXT
	{ 188, -1, 188, 188, TRUE, 0 }, // ePLAYERMOTION_GRIND6STARTBACKWARDS
	{ 189, -1, 190, 191, FALSE, 0 }, // ePLAYERMOTION_GRIND6BACKWARDS
	{ 192, -1, 192, 192, TRUE, 0 }, // ePLAYERMOTION_GRIND6JUMPBACKWARDS
	{ 204, -1, 204, 204, TRUE, 0 }, // ePLAYERMOTION_GRIND1TURN
	{ 216, -1, 216, 216, TRUE, 0 }, // ePLAYERMOTION_GRIND1NEXTBACKWARDS
	{ 217, -1, 217, 217, TRUE, 0 }, // ePLAYERMOTION_GRINDFRONT1START
	{ 218, -1, 219, 220, FALSE, 0 }, // ePLAYERMOTION_GRINDFRONT1
	{ 221, -1, 221, 221, TRUE, 0 }, // ePLAYERMOTION_GRINDFRONT1JUMP
	{ 222, -1, 222, 222, TRUE, 0 }, // ePLAYERMOTION_GRINDSIDE1BACKWARDS
	{ 223, -1, 223, 223, TRUE, 0 }, // ePLAYERMOTION_GRINDSIDE1
	{ 224, -1, 224, 224, TRUE, 0 }, // ePLAYERMOTION_GRINDFRONT2START
	{ 225, -1, 226, 227, FALSE, 0 }, // ePLAYERMOTION_GRINDFRONT2
	{ 228, -1, 228, 228, TRUE, 0 }, // ePLAYERMOTION_GRINDFRONT2JUMP
	{ 229, -1, 229, 229, TRUE, 0 }, // ePLAYERMOTION_GRINDSIDE2BACKWARDS
	{ 230, -1, 230, 230, TRUE, 0 }, // ePLAYERMOTION_GRINDSIDE2
	{ 231, -1, -1, -1, TRUE, 0 }, // 0xC6
	{ 232, -1, -1, -1, TRUE, 0 }, // 0xC7
	{ 233, -1, -1, -1, TRUE, 0 }, // 0xC8
	{ 234, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BACKFLIP
	{ 235, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_NEARENEMY1BUMP
	{ 236, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_NEARENEMY1
	{ 237, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_NEARENEMY1BUMPSTART
	{ 238, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_NEARENEMY2BUMP
	{ 239, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_NEARENEMY2
	{ 240, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_NEARENEMY2BUMPSTART
	{ 241, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPFRONTRIGHT
	{ 242, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPFRONTLEFT
	{ 243, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPREARRIGHT
	{ 244, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPREARLEFT
	{ 245, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPRIGHT
	{ 246, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMPLEFT
	{ 247, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMP1
	{ 248, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BUMP2
	{ 85, 76, -1, -1, FALSE, eANIMFLAG_TIRED }, // ePLAYERMOTION_STAND
	{ 86, 76, -1, -1, FALSE, eANIMFLAG_TIRED }, // ePLAYERMOTION_IDLE
	{ 261, 76, -1, -1, FALSE, eANIMFLAG_TIRED }, // ePLAYERMOTION_LONGIDLE
	{ 12, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITSIDE
	{ 13, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITREARSIDE
	{ 14, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITREAR
	{ 15, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_HITFRONT
	{ 89, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_DROP
	{ 90, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LIE
	{ 91, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_CRAWL
	{ 92, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_RISE
	{ 259, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_LOSESTART
	{ 260, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_LOSE
	{ 262, -1, -1, -1, TRUE, eANIMFLAG_VOICE }, // ePLAYERMOTION_VICTORY
	{ 75, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_DIE
	{ 73, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_DROWN
	{ 74, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CLIMB
	{ 317, -1, -1, -1, FALSE, 0 }, // 0xE9
	{ 318, -1, -1, -1, FALSE, 0 }, // 0xEA
	{ 315, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SHORTVICTORYSTART
	{ 316, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SHORTVICTORY
	{ 71, -1, -1, -1, FALSE, 0 }, // 0xED
	{ 70, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_BURN
	{ 72, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_HOLD
	{ 265, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAY
	{ 266, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYLOW
	{ 267, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYHIGH
	{ 268, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYBEHINDLEFT
	{ 269, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYBEHINDRIGHT
	{ 270, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYLEFT
	{ 271, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SPRAYRIGHT
	{ 263, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_AIRHITLEFT
	{ 264, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_AIRHITRIGHT
	{ 85, 85, -1, -1, FALSE, 0 }, // ePLAYERMOTION_STANDNOTTIRED
	{ 289, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWAHEAD
	{ 292, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWAHEADLEFT
	{ 295, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWAHEADRIGHT
	{ 290, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWLEFT
	{ 293, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWRIGHT
	{ 291, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWBEHINDLEFT
	{ 294, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWBEHINDRIGHT
	{ 288, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_BODYTHROWBEHIND
	{ 297, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWAHEAD
	{ 300, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWAHEADLEFT
	{ 303, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWAHEADRIGHT
	{ 298, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWLEFT
	{ 301, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWRIGHT
	{ 299, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWBEHINDLEFT
	{ 302, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWBEHINDRIGHT
	{ 296, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_THROWBEHIND
	{ 304, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CATCHBALL
	{ 305, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CATCHBALLLEFT
	{ 306, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CATCHBALLRIGHT
	{ 307, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CATCHBALL1
	{ 308, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CATCHBALL2
	{ 309, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_CARRYBALL
	{ 310, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_STANDWITHBALL
	{ 311, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_IDLEWITHBALL
	{ 327, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_TAKEBALL
	{ 328, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_TAKEBALLBACKWARDS
	{ 312, -1, -1, -1, TRUE, 0 }, // 0x114
	{ 313, -1, -1, -1, TRUE, 0 }, // 0x115
	{ 314, -1, -1, -1, TRUE, 0 }, // 0x116
	{ 319, -1, -1, -1, TRUE, 0 }, // 0x117
	{ 320, -1, -1, -1, TRUE, 0 }, // 0x118
	{ 76, -1, -1, -1, FALSE, 0 }, // 0x119
	{ 76, -1, -1, -1, FALSE, 0 }, // 0x11A
	{ 323, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CANWINDUP
	{ 324, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CANTHROW
	{ 325, -1, -1, -1, FALSE, 0 }, // ePLAYERMOTION_CANWAIT
	{ 326, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_CANCATCH
	{ 249, -1, -1, -1, TRUE, eANIMFLAG_SLIDEDUST0 }, // ePLAYERMOTION_SLIDESTART
	{ 251, -1, 253, 255, FALSE, eANIMFLAG_SLIDE0 | eANIMFLAG_SLIDE1 }, // ePLAYERMOTION_SLIDE
	{ 257, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SLIDEEND
	{ 250, -1, -1, -1, TRUE, eANIMFLAG_SLIDEDUST0 }, // ePLAYERMOTION_SLIDESTARTBACKWARDS
	{ 252, -1, 254, 256, FALSE, eANIMFLAG_SLIDE0 | eANIMFLAG_SLIDE1 }, // ePLAYERMOTION_SLIDEBACKWARDS
	{ 258, -1, -1, -1, TRUE, 0 }, // ePLAYERMOTION_SLIDEENDBACKWARDS
	{ 76, -1, -1, -1, FALSE, eANIMFLAG_TIRED } // ePLAYERMOTION_TIRED
};

// The frames of so many seconds: how long the poses blend, and 22 or 47 frames of an animation take
#define SECONDS(x) ((x) * 60.0f)

// Address: 0x002104A0
PlayerStatePair g_playerStateEntries[199] = {
	{ // ePLAYERANIMATION_STAND
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_STAND, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_STAND, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_TIRED
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_TIRED, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_TIRED, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_IDLE
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_IDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_IDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LONGIDLE
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.4f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_ROLL
		{ ePOSE_SLOPEBLEND, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_SLOPEBLEND, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x05, which no code asks for
		{ ePOSE_FIRSTFRAME, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTFRAME, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_SKATE
		{ ePOSE_SKATE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_SKATE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_SKATEFAST
		{ ePOSE_SKATEFAST, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 },
		{ ePOSE_SKATEFAST, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 }
	},
	{ // 0x08, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 9, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 9, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 }
	},
	{ // ePLAYERANIMATION_HALFPIPE
		{ ePOSE_BYSLOPE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 },
		{ ePOSE_BYSLOPE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, 0 }
	},
	{ // ePLAYERANIMATION_HALFPIPEPUSH
		{ ePOSE_SKATETHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HALFPIPEPUSH, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SDASH, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HALFPIPEPUSHBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_SDASH, -1, 0 }
	},
	{ // ePLAYERANIMATION_SLIPUP
		{ ePOSE_SLIDESLOPEUP, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_SLIDESLOPEUP, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_SLIPDOWN
		{ ePOSE_SLIDESLOPEDOWN, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_SLIDESLOPEDOWN, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0x0D, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xa, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BRAKEMIDDLE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEMIDDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_KEEPSFRAME | eSTATEFLAG_TURNSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BRAKESLOW
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKESLOW, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BRAKEFAST
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEFAST, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.05f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_KEEPSFRAME | eSTATEFLAG_TURNSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEFASTBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.05f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_KEEPSFRAME | eSTATEFLAG_TURNSAFTER }
	},
	{ // ePLAYERANIMATION_TURNROUND
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_TURNROUND, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.05f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_TURNROUNDBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.05f), eBLEND_LINEAR, 0.0f, eTRAIL_SPEED, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_BRAKEBACKWARDS
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BRAKEMIDDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_TURNSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_STANDNOTTIRED, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPTURNSTART, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPTURNSTARTBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_JUMPTURNFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LOSE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LOSESTART, ePLAYERMOTION_LOSE, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LOSESTART, ePLAYERMOTION_LOSE, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_DIE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DIE, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DIE, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_VICTORY
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_VICTORY, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_VICTORY, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND1START, ePLAYERMOTION_GRIND1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 0, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND1STARTBACKWARDS, ePLAYERMOTION_GRIND1BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 0, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 2, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND1BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 2, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 3, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND1BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 3, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND1TURN, ePLAYERMOTION_GRIND1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 1, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND1TURNBACKWARDS, ePLAYERMOTION_GRIND1BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND1NEXT, ePLAYERMOTION_GRIND1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 4, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND1NEXTBACKWARDS, ePLAYERMOTION_GRIND1BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 4, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND1JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND1JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND1JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND1JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND1JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND1FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND2START, ePLAYERMOTION_GRIND2, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 5, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND2STARTBACKWARDS, ePLAYERMOTION_GRIND2BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 5, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND2, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 7, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND2BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 7, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND2, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 8, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND2BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 8, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND2TURN, ePLAYERMOTION_GRIND2, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 6, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND2TURNBACKWARDS, ePLAYERMOTION_GRIND2BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 6, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND2NEXT, ePLAYERMOTION_GRIND2, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 9, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND2NEXTBACKWARDS, ePLAYERMOTION_GRIND2BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 9, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND2JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND2JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND2JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND2JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND2JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND2FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND3START, ePLAYERMOTION_GRIND3, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 10, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND3STARTBACKWARDS, ePLAYERMOTION_GRIND3BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 10, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND3, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 12, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND3BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 12, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND3, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 13, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND3BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 13, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND3TURN, ePLAYERMOTION_GRIND3, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 11, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND3TURNBACKWARDS, ePLAYERMOTION_GRIND3BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 11, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND3NEXT, ePLAYERMOTION_GRIND3, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 14, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND3NEXTBACKWARDS, ePLAYERMOTION_GRIND3BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 14, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND3JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND3JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND3JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND3JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND3JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND3FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND4START, ePLAYERMOTION_GRIND4, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 15, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND4STARTBACKWARDS, ePLAYERMOTION_GRIND4BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 15, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND4, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 17, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND4BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 17, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND4, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 18, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND4BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 18, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND4TURN, ePLAYERMOTION_GRIND4, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 16, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND4TURNBACKWARDS, ePLAYERMOTION_GRIND4BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 16, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND4NEXT, ePLAYERMOTION_GRIND4, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 19, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND4NEXTBACKWARDS, ePLAYERMOTION_GRIND4BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 19, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND4JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND4JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND4JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND4JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND4JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND4FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND5START, ePLAYERMOTION_GRIND5, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 20, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND5STARTBACKWARDS, ePLAYERMOTION_GRIND5BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 20, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND5, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 22, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND5BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 22, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND5, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 23, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND5BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 23, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND5TURN, ePLAYERMOTION_GRIND5, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 21, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND5TURNBACKWARDS, ePLAYERMOTION_GRIND5BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 21, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND5NEXT, ePLAYERMOTION_GRIND5, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 24, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND5NEXTBACKWARDS, ePLAYERMOTION_GRIND5BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 24, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND5JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND5JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND5JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND5JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND5JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND5FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND6START, ePLAYERMOTION_GRIND6, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 25, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRIND6STARTBACKWARDS, ePLAYERMOTION_GRIND6BACKWARDS, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 25, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6SIDE1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE1, ePLAYERMOTION_GRIND6, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 27, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE1BACKWARDS, ePLAYERMOTION_GRIND6BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 27, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6SIDE2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRINDSIDE2, ePLAYERMOTION_GRIND6, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 28, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRINDSIDE2BACKWARDS, ePLAYERMOTION_GRIND6BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 28, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6TURN
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND6TURN, ePLAYERMOTION_GRIND6, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 26, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_GRIND6TURNBACKWARDS, ePLAYERMOTION_GRIND6BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 26, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6NEXT
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND6NEXT, ePLAYERMOTION_GRIND6, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 29, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 22.0f / SECONDS(0.9f), 0.5f, ePLAYERMOTION_GRIND6NEXTBACKWARDS, ePLAYERMOTION_GRIND6BACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_GRIND, 29, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND6JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND6JUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRIND6JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND6JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRIND6JUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRIND6FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT1
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT1START, ePLAYERMOTION_GRINDFRONT1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 30, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 30, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT1JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT1JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT1JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT1JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRINDFRONT1FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT2
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT2START, ePLAYERMOTION_GRINDFRONT2, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 31, 0 },
		{ ePOSE_FIRSTTHENFOLLOWSLOPE, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_GRIND, 31, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT2JUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT2JUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_GRINDFRONT2JUMPTURN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_GRINDFRONT2JUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_GRINDFRONT2FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, -1, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_WALLRIDELEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTSTART, ePLAYERMOTION_WALLRIDELEFT, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_SPEED, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTSTARTBACKWARDS, ePLAYERMOTION_WALLRIDELEFTBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_SPEED, -1, 0 }
	},
	{ // 0x51, which no code asks for: the drop off the wall
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTDROP, ePLAYERMOTION_FALL, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTDROPBACKWARDS, ePLAYERMOTION_FALLBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eTRAIL_NO, -1, 0 }
	},
	{ // 0x52, which no code asks for: the jump off it
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTJUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTJUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, 0 }
	},
	{ // 0x53, which no code asks for: the same with a turn
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTJUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDELEFTJUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // 0x54, which no code asks for: the fall after them
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_WALLRIDERIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTSTART, ePLAYERMOTION_WALLRIDERIGHT, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_SPEED, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTSTARTBACKWARDS, ePLAYERMOTION_WALLRIDERIGHTBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_SPEED, -1, 0 }
	},
	{ // 0x56, which no code asks for: the drop off the wall
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTDROP, ePLAYERMOTION_FALL, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTDROPBACKWARDS, ePLAYERMOTION_FALLBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eTRAIL_NO, -1, 0 }
	},
	{ // 0x57, which no code asks for: the jump off it
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTJUMP, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTJUMPBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, 0 }
	},
	{ // 0x58, which no code asks for: the same with a turn
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTJUMP, ePLAYERMOTION_JUMPTURN, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_WALLRIDERIGHTJUMPBACKWARDS, ePLAYERMOTION_JUMPTURNBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // 0x59, which no code asks for: the fall after them
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPTRICK1
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 32, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK1BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 32, 0 }
	},
	{ // ePLAYERANIMATION_JUMPTRICK2
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK2, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 33, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK2BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 33, 0 }
	},
	{ // ePLAYERANIMATION_JUMPTRICK3
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK3, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 34, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK3BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 34, 0 }
	},
	{ // ePLAYERANIMATION_JUMPTRICK4
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK4, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 35, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK4BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 35, 0 }
	},
	{ // ePLAYERANIMATION_XTRICK1
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 32, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK1BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 32, 0 }
	},
	{ // ePLAYERANIMATION_XTRICK2
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 33, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK2BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 33, 0 }
	},
	{ // ePLAYERANIMATION_XTRICK3
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK3, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 34, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK3BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 34, 0 }
	},
	{ // ePLAYERANIMATION_XTRICK4
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK4, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 35, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.0f), 0.5f, ePLAYERMOTION_JUMPTRICK4BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 35, 0 }
	},
	{ // 0x62, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 36, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK1BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 36, eSTATEFLAG_FORWARDS }
	},
	{ // 0x63, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK2, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 37, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK2BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 37, eSTATEFLAG_FORWARDS }
	},
	{ // 0x64, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK3, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 38, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK3BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 38, eSTATEFLAG_FORWARDS }
	},
	{ // 0x65, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK4, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 39, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK4BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 39, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_YTRICK1
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 36, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK1BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 36, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_YTRICK2
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 37, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK2BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 37, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_YTRICK3
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK3, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 38, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK3BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 38, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_YTRICK4
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK4, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 39, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 47.0f / SECONDS(1.3f), 0.5f, ePLAYERMOTION_YTRICK4BACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, 39, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_JUMPFAST
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTSTART, ePLAYERMOTION_JUMPFAST, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTARTBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPFASTFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFASTFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LANDHIGH
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDHIGH, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPLANDINGBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPMIDDLE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPMIDDLESTART, ePLAYERMOTION_JUMPMIDDLE, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTARTBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPMIDDLEFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPMIDDLEFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LANDMIDDLE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDMIDDLE, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPLANDINGBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPSLOW
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSLOWSTART, ePLAYERMOTION_JUMPSLOW, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTARTBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPSLOWFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSLOWFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LANDLOW
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDLOW, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPLANDINGBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPSTANDING
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTANDINGSTART, ePLAYERMOTION_JUMPSTANDING, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTARTBACKWARDS, ePLAYERMOTION_JUMPBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR2, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_JUMPSTANDINGFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPSTANDINGFALL, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPFALLBACKWARDS, -1, eBLEND_CURVE, 1.0f / SECONDS(0.3f), eBLEND_CURVE, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x75, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDSTANDING, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_JUMPLANDINGBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x76, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xc6, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xc6, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_BACKFLIP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BACKFLIP, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_BACKWARDS },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BACKFLIP, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HANDPLANT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANTBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HANDPLANTHOLD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANTHOLD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANTHOLDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HANDPLANTEND
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANTEND, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_TURNSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANTENDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_TURNSAFTER }
	},
	{ // 0x7B, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2BACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x7C, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2HOLD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2HOLDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x7D, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2END, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_BACKWARDSAFTER },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HANDPLANT2ENDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER }
	},
	{ // ePLAYERANIMATION_FALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LANDLONGFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDLONGFALL, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDLONGFALLBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LONGFALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLFORWARD, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLFORWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eBLEND_LINEAR, 0.0f, eTRAIL_NORMAL, -1, 0 }
	},
	{ // ePLAYERANIMATION_CRASH
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0x82, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDLONGFALLDUST, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDLONGFALLDUSTBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_SLIDE
		{ ePOSE_FIRSTTHENFOLLOWLEAN, 0.5f, 0.5f, ePLAYERMOTION_SLIDESTART, ePLAYERMOTION_SLIDE, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOWLEAN, 0.5f, 0.5f, ePLAYERMOTION_SLIDESTARTBACKWARDS, ePLAYERMOTION_SLIDEBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_SLIDEEND
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_SLIDEEND, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_SLIDEENDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_NEARENEMY1
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_NEARENEMY1BUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY1BUMPSTART, ePLAYERMOTION_NEARENEMY1BUMP, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY1BUMPSTART, ePLAYERMOTION_NEARENEMY1BUMP, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_NEARENEMY2
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.3f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_NEARENEMY2BUMP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY2BUMPSTART, ePLAYERMOTION_NEARENEMY2BUMP, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_NEARENEMY2BUMPSTART, ePLAYERMOTION_NEARENEMY2BUMP, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPFRONTRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPFRONTRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPFRONTRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPFRONTLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPFRONTLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPFRONTLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPREARRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPREARRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPREARRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPREARLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPREARLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPREARLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMPLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMPLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMP1
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMP1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMP1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_BUMP2
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMP2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BUMP2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.1f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HITSIDE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITSIDE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITREAR, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_HITREARSIDE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITREARSIDE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITFRONT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND | eSTATEFLAG_FALLSBACKWARD }
	},
	{ // 0x93, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITREAR, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITFRONT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND | eSTATEFLAG_FALLSBACKWARD }
	},
	{ // ePLAYERANIMATION_HITREAR
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITREAR, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITFRONT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND | eSTATEFLAG_FALLSBACKWARD }
	},
	{ // ePLAYERANIMATION_HITFRONT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITFRONT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITREAR, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDSAFTER | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_KNOCKBACKWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_KNOCKBACKWARD, ePLAYERMOTION_FALLBACKWARD, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_KNOCKBACKWARDBACKWARDS, ePLAYERMOTION_FALLBACKWARDBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD }
	},
	{ // ePLAYERANIMATION_FALLBACKWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLBACKWARD, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLBACKWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD }
	},
	{ // ePLAYERANIMATION_LANDBACKWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDBACKWARD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDBACKWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FALLSBACKWARD }
	},
	{ // ePLAYERANIMATION_KNOCKFORWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_KNOCKFORWARD, ePLAYERMOTION_FALLFORWARD, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_KNOCKFORWARDBACKWARDS, ePLAYERMOTION_FALLFORWARDBACKWARDS, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_FALLFORWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLFORWARD, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLFORWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LANDFORWARD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_FALLVOICE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLVOICE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_FALLVOICEBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_DROWN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DROWN, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DROWN, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CLIMB
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CLIMB, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CLIMB, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_RESPAWN
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LANDFORWARDBACKWARDS, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_AIRHIT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITSIDE, ePLAYERMOTION_JUMPFASTFALL, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITSIDE, ePLAYERMOTION_JUMPFASTFALL, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f / SECONDS(0.6f), eTRAIL_NO, -1, eSTATEFLAG_FORWARDS | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_AIRHITLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_AIRHITLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_AIRHITRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_AIRHITRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_AIRHITRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_AIRHITLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_PUSHED
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_PUSHED, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_PUSHEDBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HITLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITLEFT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITLEFTBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_HITRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITRIGHT, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_HITRIGHTBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_DROP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DROP, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_DROP, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_LIE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LIE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LIE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CRAWL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CRAWL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CRAWL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_RISE
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_RISE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_RISE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0xAA, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xe9, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xe9, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0xAB, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xea, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0xea, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0xAC, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0xAD, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x117, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x117, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0xAE, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x118, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x118, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // 0xAF, which no code asks for
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x11a, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, 0x11a, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS }
	},
	{ // ePLAYERANIMATION_THROWAHEAD
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEAD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEAD, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWAHEADLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEADLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEADLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWAHEADRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEADRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWAHEADRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWBEHINDLEFT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHINDLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHINDLEFT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWBEHINDRIGHT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHINDRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHINDRIGHT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_THROWBEHIND
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHIND, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_BODYTHROWBEHIND, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_SHORTVICTORY
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_SHORTVICTORYSTART, ePLAYERMOTION_SHORTVICTORY, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_SHORTVICTORYSTART, ePLAYERMOTION_SHORTVICTORY, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 1.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_STANDWITHBALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_STANDWITHBALL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_STANDWITHBALL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, eSTATEFLAG_FORWARDS | eSTATEFLAG_TURNSROUND }
	},
	{ // ePLAYERANIMATION_IDLEWITHBALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_IDLEWITHBALL, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_IDLEWITHBALL, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0xBB, which no code asks for
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, ePLAYERMOTION_LONGIDLE, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0xBC, which no code asks for
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x117, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x117, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0xBD, which no code asks for
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x118, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x118, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // 0xBE, which no code asks for
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x119, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_TABLE, 0.5f, 0.5f, 0x119, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CANWINDUP
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANWINDUP, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANWINDUP, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CANTHROW
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANTHROW, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANTHROW, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CANWAIT
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANWAIT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANWAIT, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CANCATCH
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANCATCH, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CANCATCH, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_EVENT
		{ ePOSE_EVENT, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_EVENT, 0.5f, 0.5f, -1, -1, eBLEND_LINEAR, 1.0f, eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CATCHBALL1
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CATCHBALL1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CATCHBALL1, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_CATCHBALL2
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CATCHBALL2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_CATCHBALL2, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	},
	{ // ePLAYERANIMATION_TAKEBALL
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_TAKEBALL, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 },
		{ ePOSE_FIRSTTHENFOLLOW, 0.5f, 0.5f, ePLAYERMOTION_TAKEBALLBACKWARDS, -1, eBLEND_LINEAR, 1.0f / SECONDS(0.2f), eBLEND_LINEAR, 0.0f, eTRAIL_NO, -1, 0 }
	}
};

// Address: 0x00214F40
UINT g_trickNameIds[98] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
	12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 0,
	1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
	13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
	25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36,
	37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48,
	49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60,
	61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72,
	73, 74
};

// Address: 0x002150C8
UINT g_comboStartAnimations[6] = {
	ePLAYERANIMATION_GRIND1, ePLAYERANIMATION_GRIND2, ePLAYERANIMATION_GRIND3, ePLAYERANIMATION_GRIND4,
	ePLAYERANIMATION_GRIND5, ePLAYERANIMATION_GRIND6
};

// Address: 0x002150E0
UINT g_comboSideAnimations[12] = {
	ePLAYERANIMATION_GRIND1SIDE1, ePLAYERANIMATION_GRIND1SIDE2, ePLAYERANIMATION_GRIND2SIDE1,
	ePLAYERANIMATION_GRIND2SIDE2, ePLAYERANIMATION_GRIND3SIDE1, ePLAYERANIMATION_GRIND3SIDE2,
	ePLAYERANIMATION_GRIND4SIDE1, ePLAYERANIMATION_GRIND4SIDE2, ePLAYERANIMATION_GRIND5SIDE1,
	ePLAYERANIMATION_GRIND5SIDE2, ePLAYERANIMATION_GRIND6SIDE1, ePLAYERANIMATION_GRIND6SIDE2
};

// Address: 0x00215110
UINT g_turnComboAnimations[6] = {
	ePLAYERANIMATION_GRIND1TURN, ePLAYERANIMATION_GRIND2TURN, ePLAYERANIMATION_GRIND3TURN,
	ePLAYERANIMATION_GRIND4TURN, ePLAYERANIMATION_GRIND5TURN, ePLAYERANIMATION_GRIND6TURN
};

// Address: 0x00215128
UINT g_comboFollowAnimations[6] = {
	ePLAYERANIMATION_GRIND1NEXT, ePLAYERANIMATION_GRIND2NEXT, ePLAYERANIMATION_GRIND3NEXT,
	ePLAYERANIMATION_GRIND4NEXT, ePLAYERANIMATION_GRIND5NEXT, ePLAYERANIMATION_GRIND6NEXT
};

// Address: 0x00215140
UINT g_jumpTrickAnimations[4] = {
	ePLAYERANIMATION_JUMPTRICK1, ePLAYERANIMATION_JUMPTRICK2, ePLAYERANIMATION_JUMPTRICK3,
	ePLAYERANIMATION_JUMPTRICK4
};

// Address: 0x00215150
DWORD g_unusedTrickAnimations[4] = {
	0x62, 0x63, 0x64, 0x65
};

// Address: 0x00215160
UINT g_xTrickAnimations[4] = {
	ePLAYERANIMATION_XTRICK1, ePLAYERANIMATION_XTRICK2, ePLAYERANIMATION_XTRICK3, ePLAYERANIMATION_XTRICK4
};

// Address: 0x00215170
UINT g_yTrickAnimations[4] = {
	ePLAYERANIMATION_YTRICK1, ePLAYERANIMATION_YTRICK2, ePLAYERANIMATION_YTRICK3, ePLAYERANIMATION_YTRICK4
};

// Address: 0x00215180
UINT g_grindPathAnimations[0x20] = {
	ePLAYERANIMATION_GRIND1, ePLAYERANIMATION_GRIND1TURN, ePLAYERANIMATION_GRIND1SIDE1,
	ePLAYERANIMATION_GRIND1SIDE2, ePLAYERANIMATION_GRIND1NEXT, ePLAYERANIMATION_GRIND2, ePLAYERANIMATION_GRIND2TURN,
	ePLAYERANIMATION_GRIND2SIDE1, ePLAYERANIMATION_GRIND2SIDE2, ePLAYERANIMATION_GRIND2NEXT,
	ePLAYERANIMATION_GRIND3, ePLAYERANIMATION_GRIND3TURN, ePLAYERANIMATION_GRIND3SIDE1,
	ePLAYERANIMATION_GRIND3SIDE2, ePLAYERANIMATION_GRIND3NEXT, ePLAYERANIMATION_GRIND4, ePLAYERANIMATION_GRIND4TURN,
	ePLAYERANIMATION_GRIND4SIDE1, ePLAYERANIMATION_GRIND4SIDE2, ePLAYERANIMATION_GRIND4NEXT,
	ePLAYERANIMATION_GRIND5, ePLAYERANIMATION_GRIND5TURN, ePLAYERANIMATION_GRIND5SIDE1,
	ePLAYERANIMATION_GRIND5SIDE2, ePLAYERANIMATION_GRIND5NEXT, ePLAYERANIMATION_GRIND6, ePLAYERANIMATION_GRIND6TURN,
	ePLAYERANIMATION_GRIND6SIDE1, ePLAYERANIMATION_GRIND6SIDE2, ePLAYERANIMATION_GRIND6NEXT,
	ePLAYERANIMATION_GRINDFRONT1, ePLAYERANIMATION_GRINDFRONT2
};

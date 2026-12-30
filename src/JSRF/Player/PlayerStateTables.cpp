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
	return (stateEntry(this, this->currentAnimation)->flags & PlayerStateEntry::FALLS_BACKWARD) != 0;
}

// Whether the player faces backwards: it is set and the animation does not turn it ahead,
// or the animation shows it so.
// Address: 0x000A0320
// Status: matching
BOOL CPlayer::IsFacingBackwards() {
	if ((this->facingBackwards != 0 && (stateEntry(this, this->currentAnimation)->flags & PlayerStateEntry::FORWARDS_AFTER) == 0) || (stateEntry(this, this->currentAnimation)->flags & PlayerStateEntry::BACKWARDS_AFTER) != 0) {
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
	if ((this->facingBackwards != 0 && (stateEntry(this, this->currentAnimation)->flags & PlayerStateEntry::FORWARDS_AFTER) == 0) || (stateEntry(this, this->currentAnimation)->flags & PlayerStateEntry::BACKWARDS_AFTER) != 0) {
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
	{ 0x5d, 0x5e, -1, -1, 0, 0 },
	{ 0x39, 0x3a, -1, -1, 0, 0 },
	{ 0x3b, 0x3c, -1, -1, 0, 0 },
	{ 0x3d, 0x3e, -1, -1, 0, 0 },
	{ 0x41, -1, -1, -1, 0, 0 },
	{ 0x42, -1, -1, -1, 0, 0 },
	{ 0x43, -1, -1, -1, 0, 0 },
	{ 0x44, -1, -1, -1, 0, 0 },
	{ 0x1e, -1, -1, -1, 0, 0 },
	{ 0x45, -1, -1, -1, 1, 0 },
	{ 0, -1, -1, -1, 1, 0 },
	{ 1, -1, -1, -1, 1, 0 },
	{ 2, -1, -1, -1, 1, 0 },
	{ 4, -1, -1, -1, 1, 0x10 },
	{ 0x4d, 0x4e, -1, -1, 0, 0 },
	{ 0x4f, 0x50, -1, -1, 0, 0 },
	{ 0x53, -1, -1, -1, 0, 0 },
	{ 0x54, -1, -1, -1, 0, 0 },
	{ 6, -1, -1, -1, 0, 0 },
	{ 0x27, -1, -1, -1, 1, 0 },
	{ 0x28, -1, -1, -1, 1, 0 },
	{ 0x29, -1, -1, -1, 0, 0 },
	{ 0x2a, -1, -1, -1, 1, 0 },
	{ 0x2b, -1, -1, -1, 1, 0 },
	{ 0x2c, -1, -1, -1, 1, 0 },
	{ 0x2d, -1, -1, -1, 0, 0 },
	{ 0x2e, -1, -1, -1, 1, 0 },
	{ 0x2f, -1, -1, -1, 1, 0 },
	{ 0x30, -1, -1, -1, 1, 0 },
	{ 0x31, -1, -1, -1, 0, 0 },
	{ 0x32, -1, -1, -1, 1, 0 },
	{ 0x33, -1, -1, -1, 1, 0 },
	{ 0x34, -1, -1, -1, 1, 0 },
	{ 0x35, -1, -1, -1, 0, 0 },
	{ 0x36, -1, -1, -1, 1, 0 },
	{ 8, -1, -1, -1, 0, 0 },
	{ 0xa, -1, -1, -1, 1, 0 },
	{ 0xa, -1, -1, -1, 1, 0x10 },
	{ 0x81, -1, -1, -1, 1, 0x2000 },
	{ 0x82, -1, -1, -1, 1, 0x2000 },
	{ 0x83, -1, -1, -1, 1, 0x2000 },
	{ 0x84, -1, -1, -1, 1, 0x2000 },
	{ 0x7d, -1, -1, -1, 1, 0x2000 },
	{ 0x7e, -1, -1, -1, 1, 0x2000 },
	{ 0x7f, -1, -1, -1, 1, 0x2000 },
	{ 0x80, -1, -1, -1, 1, 0x2000 },
	{ 0x5f, -1, -1, -1, 1, 4 },
	{ 0x61, -1, -1, -1, 0, 4 },
	{ 0x63, -1, -1, -1, 1, 0 },
	{ 0x65, -1, -1, -1, 1, 0 },
	{ 0x67, -1, -1, -1, 1, 4 },
	{ 0x69, -1, -1, -1, 0, 4 },
	{ 0x6b, -1, -1, -1, 1, 0 },
	{ 0x6d, -1, -1, -1, 1, 0 },
	{ 0x6f, -1, -1, -1, 1, 0 },
	{ 0x71, -1, -1, -1, 1, 0 },
	{ 0x73, -1, -1, -1, 1, 0 },
	{ 0x10, -1, -1, -1, 1, 0 },
	{ 0x12, -1, -1, -1, 0, 0 },
	{ 0x14, -1, -1, -1, 1, 0 },
	{ 0x16, -1, -1, -1, 1, 0 },
	{ 0x18, -1, -1, -1, 0, 0 },
	{ 0x1a, -1, -1, -1, 1, 0 },
	{ 0x1c, -1, -1, -1, 0, 0 },
	{ 0x113, -1, -1, -1, 0, 0 },
	{ 0x112, -1, -1, -1, 0, 0 },
	{ 0x1e, -1, -1, -1, 1, 0 },
	{ 0x11d, -1, -1, -1, 1, 0 },
	{ 0x11e, -1, -1, -1, 0, 0 },
	{ 0x11f, -1, -1, -1, 1, 0 },
	{ 0x11a, -1, -1, -1, 1, 0 },
	{ 0x11b, -1, -1, -1, 0, 0 },
	{ 0x11c, -1, -1, -1, 1, 0 },
	{ 0x3f, 0x40, -1, -1, 0, 0 },
	{ 3, -1, -1, -1, 1, 0 },
	{ 5, -1, -1, -1, 1, 8 },
	{ 0x51, 0x52, -1, -1, 0, 0 },
	{ 7, -1, -1, -1, 0, 0 },
	{ 0x1f, -1, -1, -1, 1, 0 },
	{ 0x20, -1, -1, -1, 1, 0 },
	{ 0x21, -1, -1, -1, 0, 0 },
	{ 0x22, -1, -1, -1, 1, 0 },
	{ 9, -1, -1, -1, 0, 0 },
	{ 0xb, -1, -1, -1, 1, 0 },
	{ 0xb, -1, -1, -1, 1, 0x10 },
	{ 0x75, -1, -1, -1, 1, 0x2000 },
	{ 0x76, -1, -1, -1, 1, 0x2000 },
	{ 0x77, -1, -1, -1, 1, 0x2000 },
	{ 0x78, -1, -1, -1, 1, 0x2000 },
	{ 0x79, -1, -1, -1, 1, 0x2000 },
	{ 0x7a, -1, -1, -1, 1, 0x2000 },
	{ 0x7b, -1, -1, -1, 1, 0x2000 },
	{ 0x7c, -1, -1, -1, 1, 0x2000 },
	{ 0x60, -1, -1, -1, 1, 4 },
	{ 0x62, -1, -1, -1, 0, 4 },
	{ 0x64, -1, -1, -1, 1, 0 },
	{ 0x66, -1, -1, -1, 1, 0 },
	{ 0x68, -1, -1, -1, 1, 4 },
	{ 0x6a, -1, -1, -1, 0, 4 },
	{ 0x6c, -1, -1, -1, 1, 0 },
	{ 0x6e, -1, -1, -1, 1, 0 },
	{ 0x70, -1, -1, -1, 1, 0 },
	{ 0x72, -1, -1, -1, 1, 0 },
	{ 0x74, -1, -1, -1, 1, 0 },
	{ 0x11, -1, -1, -1, 1, 0 },
	{ 0x13, -1, -1, -1, 0, 0 },
	{ 0x15, -1, -1, -1, 1, 0 },
	{ 0x17, -1, -1, -1, 1, 0 },
	{ 0x19, -1, -1, -1, 0, 0 },
	{ 0x1b, -1, -1, -1, 1, 0 },
	{ 0x1d, -1, -1, -1, 0, 0 },
	{ 0x111, -1, -1, -1, 0, 0 },
	{ 0x110, -1, -1, -1, 0, 0 },
	{ 0x51, 0x52, -1, -1, 1, 0 },
	{ 0x114, -1, -1, -1, 1, 0 },
	{ 0x115, -1, -1, -1, 0, 0 },
	{ 0x116, -1, -1, -1, 1, 0 },
	{ 0x117, -1, -1, -1, 1, 0 },
	{ 0x118, -1, -1, -1, 0, 0 },
	{ 0x119, -1, -1, -1, 1, 0 },
	{ 0x37, -1, -1, -1, 0, 0 },
	{ 0x38, -1, -1, -1, 0, 0 },
	{ 0x57, -1, -1, -1, 1, 0 },
	{ 0x58, -1, -1, -1, 1, 0 },
	{ 0x23, -1, -1, -1, 1, 0 },
	{ 0x24, -1, -1, -1, 1, 0 },
	{ 0x25, -1, -1, -1, 1, 0 },
	{ 0x26, -1, -1, -1, 1, 0 },
	{ 0x85, -1, 0x85, 0x85, 1, 0 },
	{ 0x86, -1, 0x87, 0x88, 0, 0 },
	{ 0x89, -1, 0x89, 0x89, 1, 0 },
	{ 0xc1, -1, 0xc1, 0xc1, 1, 0 },
	{ 0xcd, -1, 0xcd, 0xcd, 1, 0 },
	{ 0x8a, -1, 0x8a, 0x8a, 1, 0 },
	{ 0x8b, -1, 0x8c, 0x8d, 0, 0 },
	{ 0x8e, -1, 0x8e, 0x8e, 1, 0 },
	{ 0xc2, -1, 0xc2, 0xc2, 1, 0 },
	{ 0xce, -1, 0xce, 0xce, 1, 0 },
	{ 0x8f, -1, 0x8f, 0x8f, 1, 0 },
	{ 0x90, -1, 0x91, 0x92, 0, 0 },
	{ 0x93, -1, 0x93, 0x93, 1, 0 },
	{ 0xc3, -1, 0xc3, 0xc3, 1, 0 },
	{ 0xcf, -1, 0xcf, 0xcf, 1, 0 },
	{ 0x94, -1, 0x94, 0x94, 1, 0 },
	{ 0x95, -1, 0x96, 0x97, 0, 0 },
	{ 0x98, -1, 0x98, 0x98, 1, 0 },
	{ 0xc4, -1, 0xc4, 0xc4, 1, 0 },
	{ 0xd0, -1, 0xd0, 0xd0, 1, 0 },
	{ 0x99, -1, 0x99, 0x99, 1, 0 },
	{ 0x9a, -1, 0x9b, 0x9c, 0, 0 },
	{ 0x9d, -1, 0x9d, 0x9d, 1, 0 },
	{ 0xc5, -1, 0xc5, 0xc5, 1, 0 },
	{ 0xd1, -1, 0xd1, 0xd1, 1, 0 },
	{ 0x9e, -1, 0x9e, 0x9e, 1, 0 },
	{ 0x9f, -1, 0xa0, 0xa1, 0, 0 },
	{ 0xa2, -1, 0xa2, 0xa2, 1, 0 },
	{ 0xc6, -1, 0xc6, 0xc6, 1, 0 },
	{ 0xd2, -1, 0xd2, 0xd2, 1, 0 },
	{ 0xa3, -1, 0xa3, 0xa3, 1, 0 },
	{ 0xa4, -1, 0xa5, 0xa6, 0, 0 },
	{ 0xa7, -1, 0xa7, 0xa7, 1, 0 },
	{ 0xc7, -1, 0xc7, 0xc7, 1, 0 },
	{ 0xd3, -1, 0xd3, 0xd3, 1, 0 },
	{ 0xa8, -1, 0xa8, 0xa8, 1, 0 },
	{ 0xa9, -1, 0xaa, 0xab, 0, 0 },
	{ 0xac, -1, 0xac, 0xac, 1, 0 },
	{ 0xc8, -1, 0xc8, 0xc8, 1, 0 },
	{ 0xd4, -1, 0xd4, 0xd4, 1, 0 },
	{ 0xad, -1, 0xad, 0xad, 1, 0 },
	{ 0xae, -1, 0xaf, 0xb0, 0, 0 },
	{ 0xb1, -1, 0xb1, 0xb1, 1, 0 },
	{ 0xc9, -1, 0xc9, 0xc9, 1, 0 },
	{ 0xd5, -1, 0xd5, 0xd5, 1, 0 },
	{ 0xb2, -1, 0xb2, 0xb2, 1, 0 },
	{ 0xb3, -1, 0xb4, 0xb5, 0, 0 },
	{ 0xb6, -1, 0xb6, 0xb6, 1, 0 },
	{ 0xca, -1, 0xca, 0xca, 1, 0 },
	{ 0xd6, -1, 0xd6, 0xd6, 1, 0 },
	{ 0xb7, -1, 0xb7, 0xb7, 1, 0 },
	{ 0xb8, -1, 0xb9, 0xba, 0, 0 },
	{ 0xbb, -1, 0xbb, 0xbb, 1, 0 },
	{ 0xcb, -1, 0xcb, 0xcb, 1, 0 },
	{ 0xd7, -1, 0xd7, 0xd7, 1, 0 },
	{ 0xbc, -1, 0xbc, 0xbc, 1, 0 },
	{ 0xbd, -1, 0xbe, 0xbf, 0, 0 },
	{ 0xc0, -1, 0xc0, 0xc0, 1, 0 },
	{ 0xcc, -1, 0xcc, 0xcc, 1, 0 },
	{ 0xd8, -1, 0xd8, 0xd8, 1, 0 },
	{ 0xd9, -1, 0xd9, 0xd9, 1, 0 },
	{ 0xda, -1, 0xdb, 0xdc, 0, 0 },
	{ 0xdd, -1, 0xdd, 0xdd, 1, 0 },
	{ 0xde, -1, 0xde, 0xde, 1, 0 },
	{ 0xdf, -1, 0xdf, 0xdf, 1, 0 },
	{ 0xe0, -1, 0xe0, 0xe0, 1, 0 },
	{ 0xe1, -1, 0xe2, 0xe3, 0, 0 },
	{ 0xe4, -1, 0xe4, 0xe4, 1, 0 },
	{ 0xe5, -1, 0xe5, 0xe5, 1, 0 },
	{ 0xe6, -1, 0xe6, 0xe6, 1, 0 },
	{ 0xe7, -1, -1, -1, 1, 0 },
	{ 0xe8, -1, -1, -1, 1, 0 },
	{ 0xe9, -1, -1, -1, 1, 0 },
	{ 0xea, -1, -1, -1, 1, 0 },
	{ 0xeb, -1, -1, -1, 1, 0 },
	{ 0xec, -1, -1, -1, 0, 0 },
	{ 0xed, -1, -1, -1, 1, 0 },
	{ 0xee, -1, -1, -1, 1, 0 },
	{ 0xef, -1, -1, -1, 0, 0 },
	{ 0xf0, -1, -1, -1, 1, 0 },
	{ 0xf1, -1, -1, -1, 1, 0 },
	{ 0xf2, -1, -1, -1, 1, 0 },
	{ 0xf3, -1, -1, -1, 1, 0 },
	{ 0xf4, -1, -1, -1, 1, 0 },
	{ 0xf5, -1, -1, -1, 1, 0 },
	{ 0xf6, -1, -1, -1, 1, 0 },
	{ 0xf7, -1, -1, -1, 1, 0 },
	{ 0xf8, -1, -1, -1, 1, 0 },
	{ 0x55, 0x4c, -1, -1, 0, 0x80 },
	{ 0x56, 0x4c, -1, -1, 0, 0x80 },
	{ 0x105, 0x4c, -1, -1, 0, 0x80 },
	{ 0xc, -1, -1, -1, 1, 0 },
	{ 0xd, -1, -1, -1, 1, 0 },
	{ 0xe, -1, -1, -1, 1, 0 },
	{ 0xf, -1, -1, -1, 1, 0 },
	{ 0x59, -1, -1, -1, 1, 0 },
	{ 0x5a, -1, -1, -1, 1, 0 },
	{ 0x5b, -1, -1, -1, 0, 0 },
	{ 0x5c, -1, -1, -1, 1, 0 },
	{ 0x103, -1, -1, -1, 1, 0 },
	{ 0x104, -1, -1, -1, 0, 0 },
	{ 0x106, -1, -1, -1, 1, 0x100 },
	{ 0x4b, -1, -1, -1, 1, 0 },
	{ 0x49, -1, -1, -1, 0, 0 },
	{ 0x4a, -1, -1, -1, 1, 0 },
	{ 0x13d, -1, -1, -1, 0, 0 },
	{ 0x13e, -1, -1, -1, 0, 0 },
	{ 0x13b, -1, -1, -1, 1, 0 },
	{ 0x13c, -1, -1, -1, 1, 0 },
	{ 0x47, -1, -1, -1, 0, 0 },
	{ 0x46, -1, -1, -1, 0, 0 },
	{ 0x48, -1, -1, -1, 0, 0 },
	{ 0x109, -1, -1, -1, 1, 0 },
	{ 0x10a, -1, -1, -1, 1, 0 },
	{ 0x10b, -1, -1, -1, 1, 0 },
	{ 0x10c, -1, -1, -1, 1, 0 },
	{ 0x10d, -1, -1, -1, 1, 0 },
	{ 0x10e, -1, -1, -1, 1, 0 },
	{ 0x10f, -1, -1, -1, 1, 0 },
	{ 0x107, -1, -1, -1, 1, 0 },
	{ 0x108, -1, -1, -1, 1, 0 },
	{ 0x55, 0x55, -1, -1, 0, 0 },
	{ 0x121, -1, -1, -1, 1, 0 },
	{ 0x124, -1, -1, -1, 1, 0 },
	{ 0x127, -1, -1, -1, 1, 0 },
	{ 0x122, -1, -1, -1, 1, 0 },
	{ 0x125, -1, -1, -1, 1, 0 },
	{ 0x123, -1, -1, -1, 1, 0 },
	{ 0x126, -1, -1, -1, 1, 0 },
	{ 0x120, -1, -1, -1, 1, 0 },
	{ 0x129, -1, -1, -1, 1, 0 },
	{ 0x12c, -1, -1, -1, 1, 0 },
	{ 0x12f, -1, -1, -1, 1, 0 },
	{ 0x12a, -1, -1, -1, 1, 0 },
	{ 0x12d, -1, -1, -1, 1, 0 },
	{ 0x12b, -1, -1, -1, 1, 0 },
	{ 0x12e, -1, -1, -1, 1, 0 },
	{ 0x128, -1, -1, -1, 1, 0 },
	{ 0x130, -1, -1, -1, 1, 0 },
	{ 0x131, -1, -1, -1, 1, 0 },
	{ 0x132, -1, -1, -1, 1, 0 },
	{ 0x133, -1, -1, -1, 1, 0 },
	{ 0x134, -1, -1, -1, 1, 0 },
	{ 0x135, -1, -1, -1, 0, 0 },
	{ 0x136, -1, -1, -1, 0, 0 },
	{ 0x137, -1, -1, -1, 0, 0 },
	{ 0x147, -1, -1, -1, 1, 0 },
	{ 0x148, -1, -1, -1, 1, 0 },
	{ 0x138, -1, -1, -1, 1, 0 },
	{ 0x139, -1, -1, -1, 1, 0 },
	{ 0x13a, -1, -1, -1, 1, 0 },
	{ 0x13f, -1, -1, -1, 1, 0 },
	{ 0x140, -1, -1, -1, 1, 0 },
	{ 0x4c, -1, -1, -1, 0, 0 },
	{ 0x4c, -1, -1, -1, 0, 0 },
	{ 0x143, -1, -1, -1, 1, 0 },
	{ 0x144, -1, -1, -1, 1, 0 },
	{ 0x145, -1, -1, -1, 0, 0 },
	{ 0x146, -1, -1, -1, 1, 0 },
	{ 0xf9, -1, -1, -1, 1, 0x200 },
	{ 0xfb, -1, 0xfd, 0xff, 0, 0x1800 },
	{ 0x101, -1, -1, -1, 1, 0 },
	{ 0xfa, -1, -1, -1, 1, 0x200 },
	{ 0xfc, -1, 0xfe, 0x100, 0, 0x1800 },
	{ 0x102, -1, -1, -1, 1, 0 },
	{ 0x4c, -1, -1, -1, 0, 0x80 }
};

// The frames of so many seconds: how long the poses blend, and 22 or 47 frames of an animation take
#define SECONDS(x) ((x) * 60.0f)

// Address: 0x002104A0
PlayerStatePair g_playerStateEntries[199] = {
	{ { 0, 0.5f, 0.5f, 0xd8, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0xd8, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0x50 } },
	{ { 0, 0.5f, 0.5f, 0x125, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0x125, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x50 } },
	{ { 0, 0.5f, 0.5f, 0xd9, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0xd9, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0 } },
	{ { 0, 0.5f, 0.5f, 0xda, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0xda, -1, 0, 1.0f / SECONDS(0.4f), 0, 0.0f, 0, -1, 0 } },
	{ { 1, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 1, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 2, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 2, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 3, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 3, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 4, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 }, { 4, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 9, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 }, { 6, 0.5f, 0.5f, 9, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 } },
	{ { 5, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 }, { 5, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 1, -1, 0 } },
	{ { 0xd, 0.5f, 0.5f, 0x42, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 4, -1, 0 }, { 6, 0.5f, 0.5f, 0x71, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 4, -1, 0 } },
	{ { 9, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 9, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x10 } },
	{ { 0xa, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0xa, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0xa, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xb, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 3 }, { 6, 0.5f, 0.5f, 0x4a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xc, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd, -1, 0, 1.0f / SECONDS(0.05f), 0, 0.0f, 0, -1, 3 }, { 6, 0.5f, 0.5f, 0x4b, -1, 0, 1.0f / SECONDS(0.05f), 0, 0.0f, 0, -1, 3 } },
	{ { 6, 0.5f, 0.5f, 0x7a, -1, 0, 1.0f / SECONDS(0.05f), 0, 0.0f, 1, -1, 8 }, { 6, 0.5f, 0.5f, 0x7b, -1, 0, 1.0f / SECONDS(0.05f), 0, 0.0f, 1, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0xb, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 2 }, { 6, 0.5f, 0.5f, 0xf9, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0x60 } },
	{ { 6, 0.5f, 0.5f, 0x7e, 0x7f, 0, 1.0f, 1, 1.0f, 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x7c, 0x7d, 0, 1.0f, 1, 1.0f, 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe3, 0xe4, 0, 1.0f, 0, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe3, 0xe4, 0, 1.0f, 0, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe6, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe6, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe5, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe5, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0x80, 0x81, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0, 0 }, { 7, 0.5f, 0.5f, 0x85, 0x86, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0x81, 0, 1.0f, 0, 1.0f, 2, 2, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0x86, 0, 1.0f, 0, 1.0f, 2, 2, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0x81, 0, 1.0f, 0, 1.0f, 2, 3, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0x86, 0, 1.0f, 0, 1.0f, 2, 3, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xba, 0x81, 0, 1.0f, 0, 1.0f, 2, 1, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x83, 0x86, 0, 1.0f, 0, 1.0f, 2, 1, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xb6, 0x81, 0, 1.0f, 0, 1.0f, 2, 4, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xbb, 0x86, 0, 1.0f, 0, 1.0f, 2, 4, 0 } },
	{ { 6, 0.5f, 0.5f, 0x82, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x87, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x82, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x87, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0x8a, 0x8b, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 5, 0 }, { 7, 0.5f, 0.5f, 0x8f, 0x90, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 5, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0x8b, 0, 1.0f, 0, 1.0f, 2, 7, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0x90, 0, 1.0f, 0, 1.0f, 2, 7, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0x8b, 0, 1.0f, 0, 1.0f, 2, 8, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0x90, 0, 1.0f, 0, 1.0f, 2, 8, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x88, 0x8b, 0, 1.0f, 0, 1.0f, 2, 6, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x8d, 0x90, 0, 1.0f, 0, 1.0f, 2, 6, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x84, 0x8b, 0, 1.0f, 0, 1.0f, 2, 9, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x89, 0x90, 0, 1.0f, 0, 1.0f, 2, 9, 0 } },
	{ { 6, 0.5f, 0.5f, 0x8c, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x91, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x8c, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x91, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0x94, 0x95, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0xa, 0 }, { 7, 0.5f, 0.5f, 0x99, 0x9a, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0xa, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0x95, 0, 1.0f, 0, 1.0f, 2, 0xc, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0x9a, 0, 1.0f, 0, 1.0f, 2, 0xc, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0x95, 0, 1.0f, 0, 1.0f, 2, 0xd, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0x9a, 0, 1.0f, 0, 1.0f, 2, 0xd, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x92, 0x95, 0, 1.0f, 0, 1.0f, 2, 0xb, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x97, 0x9a, 0, 1.0f, 0, 1.0f, 2, 0xb, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x8e, 0x95, 0, 1.0f, 0, 1.0f, 2, 0xe, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x93, 0x9a, 0, 1.0f, 0, 1.0f, 2, 0xe, 0 } },
	{ { 6, 0.5f, 0.5f, 0x96, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x9b, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x96, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x9b, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0x9e, 0x9f, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0xf, 0 }, { 7, 0.5f, 0.5f, 0xa3, 0xa4, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0xf, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0x9f, 0, 1.0f, 0, 1.0f, 2, 0x11, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0xa4, 0, 1.0f, 0, 1.0f, 2, 0x11, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0x9f, 0, 1.0f, 0, 1.0f, 2, 0x12, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0xa4, 0, 1.0f, 0, 1.0f, 2, 0x12, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0x9c, 0x9f, 0, 1.0f, 0, 1.0f, 2, 0x10, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xa1, 0xa4, 0, 1.0f, 0, 1.0f, 2, 0x10, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x98, 0x9f, 0, 1.0f, 0, 1.0f, 2, 0x13, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0x9d, 0xa4, 0, 1.0f, 0, 1.0f, 2, 0x13, 0 } },
	{ { 6, 0.5f, 0.5f, 0xa0, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xa5, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xa0, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0xa5, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0xa8, 0xa9, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x14, 0 }, { 7, 0.5f, 0.5f, 0xad, 0xae, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x14, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0xa9, 0, 1.0f, 0, 1.0f, 2, 0x16, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0xae, 0, 1.0f, 0, 1.0f, 2, 0x16, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0xa9, 0, 1.0f, 0, 1.0f, 2, 0x17, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0xae, 0, 1.0f, 0, 1.0f, 2, 0x17, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xa6, 0xa9, 0, 1.0f, 0, 1.0f, 2, 0x15, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xab, 0xae, 0, 1.0f, 0, 1.0f, 2, 0x15, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xa2, 0xa9, 0, 1.0f, 0, 1.0f, 2, 0x18, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xa7, 0xae, 0, 1.0f, 0, 1.0f, 2, 0x18, 0 } },
	{ { 6, 0.5f, 0.5f, 0xaa, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xaf, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xaa, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0xaf, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0xb2, 0xb3, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x19, 0 }, { 7, 0.5f, 0.5f, 0xb7, 0xb8, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x19, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc0, 0xb3, 0, 1.0f, 0, 1.0f, 2, 0x1b, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xbf, 0xb8, 0, 1.0f, 0, 1.0f, 2, 0x1b, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xc5, 0xb3, 0, 1.0f, 0, 1.0f, 2, 0x1c, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xc4, 0xb8, 0, 1.0f, 0, 1.0f, 2, 0x1c, 0 } },
	{ { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xb0, 0xb3, 0, 1.0f, 0, 1.0f, 2, 0x1a, 0 }, { 7, 22.0f / SECONDS(1.0f), 0.5f, 0xb5, 0xb8, 0, 1.0f, 0, 1.0f, 2, 0x1a, 0 } },
	{ { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xac, 0xb3, 0, 1.0f, 0, 1.0f, 2, 0x1d, 0 }, { 7, 22.0f / SECONDS(0.9f), 0.5f, 0xb1, 0xb8, 0, 1.0f, 0, 1.0f, 2, 0x1d, 0 } },
	{ { 6, 0.5f, 0.5f, 0xb4, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xb9, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xb4, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0xb9, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0xbc, 0xbd, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x1e, 0 }, { 7, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x1e, 0 } },
	{ { 6, 0.5f, 0.5f, 0xbe, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, -1, -1, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xbe, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, -1, -1, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, -1, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 7, 0.5f, 0.5f, 0xc1, 0xc2, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x1f, 0 }, { 7, 0.5f, 0.5f, -1, -1, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 2, 0x1f, 0 } },
	{ { 6, 0.5f, 0.5f, 0xc3, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, -1, -1, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xc3, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, -1, -1, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, -1, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x2e, 0x2f, 0, 1.0f, 0, 1.0f, 1, -1, 0 }, { 6, 0.5f, 0.5f, 0x5d, 0x5e, 0, 1.0f, 0, 1.0f, 1, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x30, 0x23, 0, 1.0f, 0, 1.0f / SECONDS(0.6f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x5f, 0x52, 0, 1.0f, 0, 1.0f / SECONDS(0.6f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x31, 0x14, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x60, 0x4f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x31, 0x7f, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x60, 0x7d, 0, 1.0f, 1, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x32, 0x33, 0, 1.0f, 0, 1.0f, 1, -1, 0 }, { 6, 0.5f, 0.5f, 0x61, 0x62, 0, 1.0f, 0, 1.0f, 1, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x34, 0x23, 0, 1.0f, 0, 1.0f / SECONDS(0.6f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x63, 0x52, 0, 1.0f, 0, 1.0f / SECONDS(0.6f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x35, 0x14, 0, 1.0f, 0, 1.0f / SECONDS(0.3f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x64, 0x4f, 0, 1.0f, 0, 1.0f / SECONDS(0.3f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x35, 0x7f, 0, 1.0f, 0, 1.0f / SECONDS(0.3f), 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x64, 0x7d, 0, 1.0f, 0, 1.0f / SECONDS(0.3f), 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x26, -1, 0, 1.0f, 0, 0.0f, 3, 0x20, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x55, -1, 0, 1.0f, 0, 0.0f, 3, 0x20, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x27, -1, 0, 1.0f, 0, 0.0f, 3, 0x21, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x56, -1, 0, 1.0f, 0, 0.0f, 3, 0x21, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x28, -1, 0, 1.0f, 0, 0.0f, 3, 0x22, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x57, -1, 0, 1.0f, 0, 0.0f, 3, 0x22, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x29, -1, 0, 1.0f, 0, 0.0f, 3, 0x23, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x58, -1, 0, 1.0f, 0, 0.0f, 3, 0x23, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x26, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x20, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x55, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x20, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x27, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x21, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x56, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x21, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x28, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x22, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x57, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x22, 0 } },
	{ { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x29, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x23, 0 }, { 6, 47.0f / SECONDS(1.0f), 0.5f, 0x58, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x23, 0 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x59, -1, 0, 1.0f, 0, 0.0f, 3, 0x24, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2a, -1, 0, 1.0f, 0, 0.0f, 3, 0x24, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5a, -1, 0, 1.0f, 0, 0.0f, 3, 0x25, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2b, -1, 0, 1.0f, 0, 0.0f, 3, 0x25, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5b, -1, 0, 1.0f, 0, 0.0f, 3, 0x26, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2c, -1, 0, 1.0f, 0, 0.0f, 3, 0x26, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5c, -1, 0, 1.0f, 0, 0.0f, 3, 0x27, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2d, -1, 0, 1.0f, 0, 0.0f, 3, 0x27, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x59, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x24, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x24, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x25, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2b, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x25, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5b, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x26, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2c, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x26, 0x10 } },
	{ { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x5c, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x27, 4 }, { 6, 47.0f / SECONDS(1.3f), 0.5f, 0x2d, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 3, 0x27, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0x13, 0x14, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4e, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x15, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x16, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x51, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x17, 0x18, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4e, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x19, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x1a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x51, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x1b, 0x1c, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4e, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x1d, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x1e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x51, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x1f, 0x20, 0, 1.0f, 1, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x4e, 0x4f, 0, 1.0f, 1, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x21, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x50, -1, 2, 1.0f / SECONDS(0.3f), 2, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x22, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x51, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xc6, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xc6, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0xc9, -1, 0, 1.0f, 0, 0.0f, 0, -1, 4 }, { 6, 0.5f, 0.5f, 0xc9, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x43, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x72, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x44, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x73, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x45, -1, 0, 1.0f, 0, 0.0f, 0, -1, 2 }, { 6, 0.5f, 0.5f, 0x74, -1, 0, 1.0f, 0, 0.0f, 0, -1, 2 } },
	{ { 6, 0.5f, 0.5f, 0x46, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x75, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x47, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x76, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x48, -1, 0, 1.0f, 0, 0.0f, 0, -1, 8 }, { 6, 0.5f, 0.5f, 0x77, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x20 } },
	{ { 6, 0.5f, 0.5f, 0x23, -1, 0, 1.0f / SECONDS(0.6f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x52, -1, 0, 1.0f / SECONDS(0.6f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x24, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x53, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3d, -1, 0, 1.0f / SECONDS(0.6f), 0, 0.0f, 3, -1, 0 }, { 6, 0.5f, 0.5f, 0x69, -1, 0, 1.0f / SECONDS(0.6f), 0, 0.0f, 3, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x6a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x25, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x54, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 0xc, 0.5f, 0.5f, 0x11f, 0x120, 0, 1.0f, 0, 1.0f, 0, -1, 0 }, { 0xc, 0.5f, 0.5f, 0x122, 0x123, 0, 1.0f, 0, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x121, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x124, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xcb, -1, 0, 1.0f / SECONDS(0.3f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xcb, -1, 0, 1.0f / SECONDS(0.3f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xcc, 0xca, 0, 1.0f, 0, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xcc, 0xca, 0, 1.0f, 0, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xce, -1, 0, 1.0f / SECONDS(0.3f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xce, -1, 0, 1.0f / SECONDS(0.3f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xcf, 0xcd, 0, 1.0f, 0, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xcf, 0xcd, 0, 1.0f, 0, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd0, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd0, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd1, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd1, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd2, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd2, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd3, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd3, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd4, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd4, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd5, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd5, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd6, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd6, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xd7, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xd7, -1, 0, 1.0f / SECONDS(0.1f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xdb, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x100 }, { 6, 0.5f, 0.5f, 0xdd, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x60 } },
	{ { 6, 0.5f, 0.5f, 0xdc, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xde, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x160 } },
	{ { 6, 0.5f, 0.5f, 0xdd, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xde, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x160 } },
	{ { 6, 0.5f, 0.5f, 0xdd, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xde, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x160 } },
	{ { 6, 0.5f, 0.5f, 0xde, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x100 }, { 6, 0.5f, 0.5f, 0xdd, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x60 } },
	{ { 6, 0.5f, 0.5f, 0x39, 0x3a, 0, 1.0f, 0, 1.0f / SECONDS(0.2f), 0, -1, 0x100 }, { 6, 0.5f, 0.5f, 0x6b, 0x6c, 0, 1.0f, 0, 1.0f / SECONDS(0.2f), 0, -1, 0x100 } },
	{ { 6, 0.5f, 0.5f, 0x3a, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x100 }, { 6, 0.5f, 0.5f, 0x6c, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x100 } },
	{ { 6, 0.5f, 0.5f, 0x3b, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x100 }, { 6, 0.5f, 0.5f, 0x6d, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x100 } },
	{ { 6, 0.5f, 0.5f, 0x3c, 0x3d, 0, 1.0f, 0, 1.0f / SECONDS(0.2f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x68, 0x69, 0, 1.0f, 0, 1.0f / SECONDS(0.2f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3d, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x69, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x6a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3f, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x6e, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe7, -1, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe7, -1, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe8, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe8, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x3e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x6a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xdb, 0x15, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.2f), 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xdb, 0x15, 0, 1.0f / SECONDS(0.2f), 0, 1.0f / SECONDS(0.6f), 0, -1, 0x50 } },
	{ { 6, 0.5f, 0.5f, 0xf7, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xf8, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xf8, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xf7, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x36, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x65, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x37, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x66, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x38, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x67, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xdf, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xdf, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe0, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe0, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe1, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe2, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe2, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xe9, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xe9, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0xea, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xea, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0xda, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xda, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0x117, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x117, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0x118, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x118, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0x11a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x11a, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0x10 } },
	{ { 6, 0.5f, 0.5f, 0xfa, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xfa, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xfb, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xfb, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xfc, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xfc, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xfd, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xfd, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xfe, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xfe, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xff, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xff, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x100, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x100, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x101, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x101, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0xeb, 0xec, 0, 1.0f / SECONDS(0.2f), 0, 1.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0xeb, 0xec, 0, 1.0f / SECONDS(0.2f), 0, 1.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x110, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x110, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0x50 } },
	{ { 6, 0.5f, 0.5f, 0x111, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x111, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 0, 0.5f, 0.5f, 0xda, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0xda, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 0, 0.5f, 0.5f, 0x117, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0x117, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 0, 0.5f, 0.5f, 0x118, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0x118, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 0, 0.5f, 0.5f, 0x119, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 0, 0.5f, 0.5f, 0x119, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x11b, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x11b, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x11c, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x11c, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x11d, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x11d, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x11e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x11e, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 0xb, 0.5f, 0.5f, -1, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 }, { 0xb, 0.5f, 0.5f, -1, -1, 0, 1.0f, 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x10d, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x10d, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x10e, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x10e, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } },
	{ { 6, 0.5f, 0.5f, 0x112, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 }, { 6, 0.5f, 0.5f, 0x113, -1, 0, 1.0f / SECONDS(0.2f), 0, 0.0f, 0, -1, 0 } }
};

// Address: 0x00214F40
UINT g_trickNameIds[98] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb,
	0xc, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0,
	1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb, 0xc,
	0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
	0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24,
	0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c,
	0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
	0x49, 0x4a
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

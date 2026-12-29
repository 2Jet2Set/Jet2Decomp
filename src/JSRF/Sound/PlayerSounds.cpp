/* JSRF Decompilation: JSRF/Sound/PlayerSounds.cpp
The sounds of a player, and the wallride (MOVESTATE_WALLRIDE).
*/

#include "../Player/PlayerStateTables.hpp"
#include "TrtSoundXbox.hpp"

// Address: 0x000A1CF0
// Status: matching
void CPlayer::StopFallVoice() {
	if (this->fallVoice >= 0) {
		if (IsSoundPlaying(this->fallVoice)) {
			StopSound(this->fallVoice);
			this->fallVoice = -1;
		}
	}
}

// Address: 0x000A1D30
// Status: matching
void CPlayer::StopLoopSounds() {
	if (this->grindLoopSound >= 0) {
		if (IsSoundPlaying(this->grindLoopSound)) {
			StopSound(this->grindLoopSound);
		}
		this->grindLoopSound = -1;
	}
	if (this->boostLoopSound >= 0) {
		if (IsSoundPlaying(this->boostLoopSound)) {
			StopSound(this->boostLoopSound);
		}
		this->boostLoopSound = -1;
	}
	if (this->tiredLoopSound >= 0) {
		if (IsSoundPlaying(this->tiredLoopSound)) {
			StopSound(this->tiredLoopSound);
		}
		this->tiredLoopSound = -1;
	}
	if (this->fallVoice >= 0) {
		if (IsSoundPlaying(this->fallVoice)) {
			StopSound(this->fallVoice);
		}
		this->fallVoice = -1;
	}
	if (this->slideLoopSound >= 0) {
		if (IsSoundPlaying(this->slideLoopSound)) {
			StopSound(this->slideLoopSound);
		}
		this->slideLoopSound = -1;
	}
}

// One of the first three short voice clips, a third each.
// Address: 0x000A1E20
// Status: matching
void CPlayer::playShortVoice() {
	UINT roll = playerRNG(100);
	if (roll < 0x21) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT1, &this->position);
		return;
	}
	if (roll < 0x42) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT2, &this->position);
		return;
	}
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT3, &this->position);
}

// One of five voice clips (the third long clip, cue 6, is not in the draw).
// Address: 0x000A1E90
// Status: matching
void CPlayer::playShortOrLongVoice() {
	UINT roll = playerRNG(100);
	if (roll < 0x14) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT1, &this->position);
		return;
	}
	if (roll < 0x28) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT2, &this->position);
		return;
	}
	if (roll < 0x3C) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHORT3, &this->position);
		return;
	}
	if (roll < 0x50) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG1, &this->position);
		return;
	}
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG2, &this->position);
}

// Address: 0x000A1F30
// Status: matching
void CPlayer::PlayLargeTagVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG3, &this->position);
}

// One of the three long voice clips (cues 4 to 6), a third each.
// Address: 0x000A1F50
// Status: matching
void CPlayer::playLongVoice() {
	UINT roll = playerRNG(100);
	if (roll < 0x21) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG1, &this->position);
		return;
	}
	if (roll < 0x42) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG2, &this->position);
		return;
	}
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_LONG3, &this->position);
}

// Address: 0x000A1FC0
// Status: matching
void CPlayer::PlayShoutVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SHOUT, &this->position);
}

// Address: 0x000A1FE0
// Status: matching
void CPlayer::PlayAnimationVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_ANIMATION, &this->position);
}

// Address: 0x000A2000
// Status: matching
void CPlayer::PlaySelectVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SELECT, &this->position);
}

// Address: 0x000A2020
// Status: matching
void CPlayer::PlayDefeatVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_DEFEAT, &this->position);
}

// Address: 0x000A2040
// Status: matching
void CPlayer::PlayThrowVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_THROW, &this->position);
}

// Address: 0x000A2060
// Status: matching
void CPlayer::PlayFlinchVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_FLINCH, &this->position);
}

// Address: 0x000A2080
// Status: matching
void CPlayer::PlayHurtVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_HURT, &this->position);
}

// Address: 0x000A20A0
// Status: matching
void CPlayer::PlaySlamVoice() {
	if (playerRNG(100) < 0x32) {
		playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SLAM1, &this->position);
		return;
	}
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_SLAM2, &this->position);
}

// Address: 0x000A20F0
// Status: matching
void CPlayer::PlayCrashVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_CRASH, &this->position);
}

// Address: 0x000A2110
// Status: matching
void CPlayer::PlayBurnVoice() {
	playSound((UINT)this->playerSfxFileID, ePLAYERVOICE_BURN, &this->position);
}

// Address: 0x000A2130
// Status: matching
void CPlayer::PlayPlayerCue(UINT cue) {
	playSound((UINT)this->playerSfxFileID, cue, &this->position);
}

// Address: 0x000A2150
// Status: matching
int CPlayer::StartGrindLoop(UINT kind) {
	switch (kind) {
	case 0:
		return playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_GRINDLOOP, &this->position);
	case 1:
		return playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SLIDELOOP, &this->position);
	case 2:
		return playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_GRINDLOOP2, &this->position);
	}
	return -1;
}

// Address: 0x000A21C0
// Status: matching
int CPlayer::StartBoostLoop() {
	return playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_BOOSTLOOP, &this->position);
}

// Address: 0x000A21E0
// Status: matching
int CPlayer::StartSlideLoop() {
	return playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SLIDELOOP, &this->position);
}

// A sound of the skates: in water always the same, else by the ground (stageAttribute). kind
// 1 is the slide on a slope.
// Address: 0x000A2200
// Status: matching
void CPlayer::PlaySkateSound(int kind) {
	if (this->inWater != 0 && (UINT)this->waterAttribute <= 1) {
		playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SKATEINWATER, &this->position);
		return;
	}
	switch (kind) {
	case 1:
		// a switch: with if it compiles differently
		switch (this->stageAttribute) {
		case 1:
			playSound((UINT)this->commonSfxFileID, 7, &this->position);
			return;
		default:
			playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SLOPE, &this->position);
			return;
		}
	default:
		if (this->boostTimer == 0) {
			if (this->dashTimer > 0) {
				playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SKATE, &this->position);
				return;
			}
			switch (this->stageAttribute) {
			case 2:
				playSound((UINT)this->commonSfxFileID, 0x1B, &this->position);
				return;
			case 6:
				playSound((UINT)this->commonSfxFileID, 0x1C, &this->position);
				return;
			default:
				playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SKATE, &this->position);
				return;
			}
		}
	}
}

// Address: 0x000A22F0
// Status: matching
void CPlayer::PlaySlideSound() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SLIDE, &this->position);
}

// Address: 0x000A2310
// Status: matching
void CPlayer::playSpraySound() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_SPRAY, &this->position);
}

// Address: 0x000A2330
// Status: matching
void CPlayer::PlayGrindTrick() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_GRINDTRICK, &this->position);
}

// Address: 0x000A2350
// Status: matching
void CPlayer::PlayCanPickup() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_CANPICKUP, &this->position);
}

// Address: 0x000A2370
// Status: matching
void CPlayer::PlayLanding() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_LANDING, &this->position);
}

// Address: 0x000A2390
// Status: matching
void CPlayer::PlayHeavyLanding() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_HEAVYLANDING, &this->position);
}

// Address: 0x000A23B0
// Status: matching
void CPlayer::PlayLockOn() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_LOCKON, &this->position);
}

// Address: 0x000A23D0
// Status: matching
void CPlayer::PlayBump() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_BUMP, &this->position);
}

// Address: 0x000A23F0
// Status: matching
void CPlayer::PlayVsItemPickup() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_VSITEMPICKUP, &this->position);
}

// Address: 0x000A2410
// Status: matching
void CPlayer::PlayInvisibleEnable() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_INVISIBLE, &this->position);
}

// Address: 0x000A2430
// Status: matching
void CPlayer::PlayInvincibleEnable() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_INVINCIBLE, &this->position);
}

// Address: 0x000A2450
// Status: matching
void CPlayer::PlayStaminaPickup() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_STAMINAPICKUP, &this->position);
}

// Heard at the same volume everywhere
// Address: 0x000A2470
// Status: matching
void CPlayer::PlayFlagGet() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_COLLECT, NULL);
}

// Address: 0x000A2490
// Status: matching
void CPlayer::PlayDrownSound() {
	playSound((UINT)this->commonSfxFileID, ePLAYERSOUND_DROWN, &this->position);
}

// Address: 0x000A24B0
// Status: matching
void CPlayer::PlayTagFinished() {
	playSound(eSFXFILE_SYS, eSYSSOUND_SUCCESS, &this->position);
}

// Address: 0x000A24D0
// Status: matching
void CPlayer::PlayTrickFail() {
	playSound(eSFXFILE_SYS, eSYSSOUND_FAIL, &this->position);
}

// Address: 0x000A24F0
// Status: matching
void CPlayer::wallride(int unused) {
	if (this->cameraMode != CAMMODE_LOCKON) {
		this->cameraMode = CAMMODE_WALLRIDE;
	}
	this->wallrideTimer = this->params->wallrideTime;
	this->verticalSpeed = 0.0f;
	this->speedForwards = this->stats->grindWallrideStartSpeedMultiplier * this->speedForwards;
	this->requestedAnimation = this->wallOnLeft != 0 ? ePLAYERANIMATION_WALLRIDELEFT : ePLAYERANIMATION_WALLRIDERIGHT;
	PlaySlideSound();
	StopFallVoice();
	ShowWallridePopup();
	wallrideHandplantScore();
	this->wallrideCount++;
	this->layersDisabled = 0;
	this->movementState = MOVESTATE_WALLRIDE;
}

// Address: 0x000A2590
// Status: matching
void CPlayer::UpdateWallrideState() {
	int side;
	float hitSpeed;
	int push;
	TakePickups();
	Spray();
	FollowTagStamina();
	int kind = FindPriorityContact(&side, &hitSpeed);
	push = ePLAYERPUSH_NONE;
	int result = MoveWallRide(&push);
	if (g_wallrideContactMethods[kind] != NULL && (this->*g_wallrideContactMethods[kind])(side, hitSpeed)) {
		return;
	}
	if (g_wallrideMoveResultMethods[result] != NULL) {
		(this->*g_wallrideMoveResultMethods[result])(push);
	}
}

// Address: 0x000A2610
// Status: matching
void CPlayer::DispatchWallrideInAir(int push) {
	(this->*g_wallrideInAirByDirection[push])();
}

// Address: 0x000A2620
// Status: matching
void CPlayer::DispatchWallrideOnGround(int push) {
	(this->*g_wallrideOnGroundByDirection[push])();
}

// Address: 0x000A2630
// Status: matching
void CPlayer::DispatchWallrideOnRail(int push) {
	(this->*g_wallrideOnRailByDirection[push])();
}

// Address: 0x000A2640
// Status: matching
void CPlayer::DispatchWallrideOnWall(int push) {
	(this->*g_wallrideOnWallByDirection[push])();
}

// Address: 0x000A2650
// Status: matching
int CPlayer::LandOnGround() {
	EnterSkate(eLANDING_HIGH);
	return 1;
}

// Address: 0x000A2660
// Status: matching
int CPlayer::LeaveWallride() {
	Jump(eJUMP_FALLOFFWALL);
	return 1;
}

// Address: 0x000A2670
// Status: matching
int CPlayer::StartGrind() {
	grind(0);
	return 1;
}

// Address: 0x000A2680
// Status: matching
void CPlayer::ClampSpeed() {
	PlayerParams * params = this->params;
	if (this->speedForwards > params->speedLimit) {
		this->speedForwards = params->speedLimit;
	}
	if (-params->speedLimit > this->speedForwards) {
		this->speedForwards = -params->speedLimit;
	}
}

// Address: 0x000A26D0
// Status: matching
// Symbol: ?UpdateWallrideFrame@CPlayer@@QAEXXZ
void CPlayer::UpdateWallrideFrame() {
	AddGroundStageQuery();
	UpdateTalkTrigger(0);
	QueueTagLookup();
	PlaceBackTag();
	SetupSphereQuery();
}

// Address: 0x000A2700
// Status: matching
int CPlayer::UpdateWallride() {
	if (this->ramTimer > 0) {
		if (this->ramTimer > 0x12) {
			this->speedForwards += 1.0f / 90.72f;
		} else {
			this->speedForwards -= 1.0f / 38.88f;
		}
		if (this->speedForwards < this->ramSpeed) {
			this->ramTimer = 0;
			return 1;
		}
	} else {
		if (GetButtons() & ePLAYERBUTTON_JUMPPRESSED) {
			Jump(eJUMP_WALL);
			return 1;
		}
		if ((int)this->wallrideTimer <= 0) {
			Jump(eJUMP_FALLOFFWALL);
		} else {
			useItem(1);
			ClampSpeed();
			this->wallrideTimer--;
		}
		g_ChallengeRegionManager.SetMemberState(this->challengeRegionMember, &this->position, eCHALLENGESTATE_WALLRIDE, this->speedForwards);
	}
	return 1;
}

// Address: 0x000A27C0
// Status: matching
int CPlayer::TickWallride() {
	if (GetButtons() & ePLAYERBUTTON_JUMPPRESSED) {
		Jump(eJUMP_WALL);
		return 1;
	}
	if ((int)this->wallrideTimer <= 0) {
		Jump(eJUMP_FALLOFFWALL);
		return 1;
	}
	useItem(1);
	ClampSpeed();
	this->wallrideTimer--;
	return 1;
}

// Address: 0x002152C4
PlayerContactMethod g_wallrideContactMethods[12] = {
	0,
	(PlayerContactMethod)&CPlayer::AirPlayerContact,
	0,
	0,
	0,
	&CPlayer::AirBarricadeContact,
	&CPlayer::AirExplosionContact,
	0,
	0,
	&CPlayer::ResetBoostToFlatSkate,
	(PlayerContactMethod)&CPlayer::AirRammedContact,
	&CPlayer::AirSlamContact
};

// By what MoveWallRide returns
// Address: 0x002152F4
PlayerPushMethod g_wallrideMoveResultMethods[4] = {
	&CPlayer::DispatchWallrideInAir, &CPlayer::DispatchWallrideOnGround, &CPlayer::DispatchWallrideOnRail, &CPlayer::DispatchWallrideOnWall,
};

// Address: 0x00215304
PlayerMethod g_wallrideInAirByDirection[8] = {
	(PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride,
	(PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride, (PlayerMethod)&CPlayer::LeaveWallride,
};

// Address: 0x00215324
PlayerMethod g_wallrideOnGroundByDirection[8] = {
	(PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround,
	(PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround, (PlayerMethod)&CPlayer::LandOnGround,
};

// Address: 0x00215344
PlayerMethod g_wallrideOnRailByDirection[8] = {
	(PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind,
	(PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind, (PlayerMethod)&CPlayer::StartGrind,
};

// Address: 0x00215364
PlayerMethod g_wallrideOnWallByDirection[15] = {
	(PlayerMethod)&CPlayer::UpdateWallride, (PlayerMethod)&CPlayer::TickWallride, (PlayerMethod)&CPlayer::TickWallride, (PlayerMethod)&CPlayer::TickWallride,
	(PlayerMethod)&CPlayer::TickWallride, (PlayerMethod)&CPlayer::TickWallride, (PlayerMethod)&CPlayer::TickWallride, (PlayerMethod)&CPlayer::TickWallride,
};

/* JSRF Decompilation: JSRF/Player/PlayerStateTables.hpp
What PlayerStateTables.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERSTATETABLES_HPP
#define PLAYERSTATETABLES_HPP

#include "PlayerCombo.hpp"
#include "PlayerHits.hpp" // PlayerContactMethod, PlayerPushMethod
#include "../Mission/RacePathManager.hpp" // CRumble (rumble player)
#include "PlayerGrind.hpp" // GRIND

// How the pose of an animation is made, for UpdatePose
enum ePOSE {
	ePOSE_TABLE,
	ePOSE_SLOPEBLEND,
	ePOSE_FIRSTFRAME,
	ePOSE_SKATE,
	ePOSE_SKATEFAST,
	ePOSE_BYSLOPE,
	ePOSE_FIRSTTHENFOLLOW,
	ePOSE_FIRSTTHENFOLLOWSLOPE,
	ePOSE_SLIDESLOPEUP = 9,
	ePOSE_SLIDESLOPEDOWN,
	ePOSE_EVENT,
	ePOSE_FIRSTTHENFOLLOWLEAN,
	ePOSE_SKATETHENFOLLOW        // with the sound of the skates
};

enum eBLEND {
	eBLEND_LINEAR,
	eBLEND_LINEAR2, // the same
	eBLEND_CURVE
};

// The graphics settings that shape the trail (GIZA_NO to GIZA_SDASH)
enum eTRAIL {
	eTRAIL_NO,
	eTRAIL_SPEED,
	eTRAIL_GRIND,
	eTRAIL_NORMAL,
	eTRAIL_SDASH
};

// What an animation does to the way that the player faces
enum eSTATEFLAG {
	eSTATEFLAG_KEEPSFRAME     = 1 << 0, // when ePLAYERANIMATION_TURNROUND follows
	eSTATEFLAG_TURNSAFTER     = 1 << 1, // the turn of its last pose becomes the heading
	eSTATEFLAG_BACKWARDS      = 1 << 2,
	eSTATEFLAG_BACKWARDSAFTER = 1 << 3,
	eSTATEFLAG_FORWARDS       = 1 << 4,
	eSTATEFLAG_FORWARDSAFTER  = 1 << 5,
	eSTATEFLAG_TURNSROUND     = 1 << 6, // with the turn of the last pose; the speed changes its sign
	eSTATEFLAG_FALLSBACKWARD  = 1 << 8
};

// How an animation of the player is played (g_playerStateEntries)
struct PlayerStateEntry {
	int   poseKind;  // ePOSE
	float firstStep;  // frames a step of the first animation
	float followStep;  // and of the one that follows
	int   firstAnimation;
	int   followAnimation;
	UINT  blendKind;  // eBLEND, how it blends into the state
	float blendStep;  // a frame
	UINT  followBlendKind;  // the same for the animation that follows
	float followBlendStep;  // a frame
	int   trailKind;  // eTRAIL
	int   popupRow;   // the row of popupTable that is shown, -1 for none
	UINT  flags;     // eSTATEFLAG
};

// The stats of movement that hold for the player now
#define MOVEROW(p) (&(p)->stats->move[(p)->invincible])

struct PlayerStatePair {
	PlayerStateEntry normal;
	PlayerStateEntry facingBackwards;
};

// An animation of the player and what stands in for it
struct PlayerAnimEntry {
	int  fileIndex;  // index in animationFiles
	int  tiredFileIndex;  // while tired (below tiredStamina), or -1
	int  positiveLeanFileIndex; // blended in for a lean above 0: uphill on a rail, left in a slide; or -1
	int  negativeLeanFileIndex; // for a lean below 0, or -1
	int  playsOnce;  // it stops at its end
	UINT moveFlags;  // eANIMFLAG
};

extern PlayerStatePair g_playerStateEntries[];
extern PlayerAnimEntry g_playerAnimEntries[];
extern BYTE g_skateSoundFramesA[0x1C];
extern BYTE g_skateSoundFramesB[0x1C];
extern BYTE g_slideSlopeUpSoundFramesA[0x1C];
extern BYTE g_slideSlopeUpSoundFramesB[0x1C];
extern BYTE g_slideSlopeDownSoundFrames[0x1C];
extern UINT g_partModel0Variants[4];
extern UINT g_partModel1Variants[4];
extern UINT g_partModel2Variants[4];
extern UINT g_comboStartAnimations[6];
extern UINT g_comboSideAnimations[12];
extern UINT g_turnComboAnimations[6];
extern UINT g_comboFollowAnimations[6];
extern UINT g_jumpTrickAnimations[4];
extern UINT g_xTrickAnimations[4];
extern UINT g_yTrickAnimations[4];
extern UINT g_grindPathAnimations[0x20];

// For skating and the wall ride: by ePLAYERCONTACT, by ePLAYERMOVE, and for each of those by ePLAYERPUSH
extern PlayerContactMethod g_skateContactMethods[12];
extern PlayerPushMethod g_skateMoveResultMethods[4];
extern PlayerMethod g_skateInAirByDirection[8];
extern PlayerMethod g_skateOnGroundByDirection[8];
extern PlayerMethod g_skateOnRailByDirection[8];
extern PlayerMethod g_skateOnWallByDirection[8];
extern PlayerMethod g_wallrideInAirByDirection[8];
extern PlayerMethod g_wallrideOnGroundByDirection[8];
extern PlayerMethod g_wallrideOnRailByDirection[8];
extern PlayerMethod g_wallrideOnWallByDirection[15];
extern float g_boostAccelScale;
extern PlayerContactMethod g_wallrideContactMethods[12];
extern PlayerPushMethod g_wallrideMoveResultMethods[4];

#endif

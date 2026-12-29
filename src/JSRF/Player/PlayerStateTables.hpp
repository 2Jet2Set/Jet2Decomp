/* JSRF Decompilation: JSRF/Player/PlayerStateTables.hpp
What PlayerStateTables.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERSTATETABLES_HPP
#define PLAYERSTATETABLES_HPP

#include "PlayerCombo.hpp"
#include "PlayerHits.hpp" // PlayerContactMethod, PlayerAngleMethod
#include "../Mission/RacePathManager.hpp" // CRumble (rumble player)
#include "PlayerGrind.hpp" // GRIND

// One variant (0x30 bytes) of an entry of the table of the player's animations
// (by currentAnimation) that GetStateEntry gives; the numbers are the offsets in the variant
struct PlayerStateEntry {
	// poseKind
	enum {
		POSE_TABLE,
		POSE_SLOPE_BLEND,
		POSE_FIRST_FRAME,
		POSE_SKATE,
		POSE_SKATE_FAST,
		POSE_BY_SLOPE,
		POSE_FIRST_THEN_FOLLOW,
		POSE_FIRST_THEN_FOLLOW_SLOPE,
		POSE_SLIDE_SLOPE_UP = 9,
		POSE_SLIDE_SLOPE_DOWN,
		POSE_EVENT,
		POSE_FIRST_THEN_FOLLOW_LEAN,
		POSE_SKATE_THEN_FOLLOW        // with the sound of the skates
	};

	// flags
	enum {
		KEEPS_FRAME     = 1 <<  0, // when animation 0x11 follows
		TURNS_AFTER     = 1 <<  1, // the turn of its last pose becomes the heading
		BACKWARDS       = 1 <<  2,
		BACKWARDS_AFTER = 1 <<  3,
		FORWARDS        = 1 <<  4,
		FORWARDS_AFTER  = 1 <<  5,
		TURNS_ROUND     = 1 <<  6, // with the turn of the last pose; the speed changes its sign
		FALLS_BACKWARD  = 1 <<  8
	};

	int   poseKind;  // how UpdatePose poses it
	float firstStep;  // frames per step of the first animation
	float followStep;  // frames per step of the following animation
	int   firstAnimation;  // first animation
	int   followAnimation;  // following animation
	UINT  blendKind;  // how the blend into the state is made: 2 reads the curve at blendCurve
	float blendStep;  // step of the blend into the state
	UINT  followBlendKind;  // how the blend of the following animation is made, 2 reads the curve at blendCurve
	float followBlendStep;  // step of the blend
	int   trailKind;  // which set of graphics settings (GST_GIZA_*) shapes the trail
	int   popupRow;   // row of popupTable shown for the state (ShowGrindPopup), -1 for none
	UINT  flags;     // 0x2C; nothing reads 0x100
};

// The movement block the player is using (PlayerStats::move[invincible])
#define MOVEROW(p) (&(p)->stats->move[(p)->invincible])

// Each animation has the normal variant and the one for the player facing backwards
struct PlayerStatePair {
	PlayerStateEntry normal;
	PlayerStateEntry facingBackwards;
};

// An entry of the table of animations (0x18 bytes): the animation of the
// current player file set and its alternates (EntryAnimation, EntryAnimationVariant)
struct PlayerAnimEntry {
	int  fileIndex;  // index into animationFiles
	int  tiredFileIndex;  // the one used while tired (below tiredStamina), or -1
	int  positiveLeanFileIndex; // blended in for a lean above 0 (variant 1): uphill on a rail, left in a slide; or -1
	int  negativeLeanFileIndex; // for a lean below 0 (variant 2), or -1
	int  playsOnce;  // nonzero when the animation is played once and then stops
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

extern PlayerContactMethod g_skateContactMethods[12];
extern PlayerAngleMethod g_skateMoveResultMethods[4];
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
extern PlayerAngleMethod g_wallrideMoveResultMethods[4];

#endif

/* JSRF Decompilation: JSRF/Files/PlayerFile.hpp
What the first and the fourth section of a player's .bin hold (the files 6 and 7 of
eFILETYPE_CURRENT_PLAYER). The animations file of a size class has the same sections.
*/

#ifndef PLAYERFILE_HPP
#define PLAYERFILE_HPP

#include "../Stage/CSysColiManager.hpp" // ColliderSphere

// One of the two movement parameter blocks of PlayerStats (0x98 bytes at
// 0xA8 and 0x140); CPlayer::invincible selects the block.
struct PlayerMoveStats {
	float trickJumpThresh; // 0x00 (PlayerStats 0xA8)
	float boostSpeed;      // 0x04
	float flatSkateSpeed;  // 0x08
	float skateAccel;      // 0x0C
	float maxSkateSpeed;   // 0x10
	float unused_0x14;
	int   uphillMaxSlope;        // slope above which the speed is cut (ApproachTargetSpeed)
	float uphillSpeedLoss;
	int   uphillStartSlope;      // slope above which the speed starts to be cut
	int   downhillMaxSlope;
	float downhillSpeedGain;
	int   downhillStartSlope;
	int   steerAngle;      // angle of the pipe beyond which the player turns
	float steerMinSpeed;
	int   steerRate;
	int   unused_0x3C;
	int   sharpAngle;      // angle of the pipe beyond which the turn is sharp
	float sharpMinSpeed;
	int   sharpTurnRate;
	int   unused_0x4C;
	float unused_0x50;
	float unused_0x54;
	int   angleLimit;        // angle limit (PlayerStats 0x100)
	float turnBase;
	float turnSpread;
	float boostTurnBase;
	float boostTurnSpread;
	float pipeTurnBase;    // turn step of the halfpipe skating
	float pipeTurnSpread;
	float pipeBoostTurnBase;
	float pipeBoostTurnSpread;
	int   turnDeadZone;    // angle limit in the air
	int   cornering;       // turn per frame in the air
	int   brakeAngle;      // angle beyond which the player brakes in the air
	float stepDistance;    // step distance and contact radius (PlayerStats 0x130)
	float wallProbe[2]; // two floats: the sideways probe (PlayerStats 0x134) and the wall offset (0x138)
	float railSearchRadius; // radius of the rail and wall search (PlayerStats 0x13C)
};

// The parameters of a character
struct PlayerStats {
	int                 maxStamina;    // 0x00
	int                 weight;               // 0x04, weight on the object stood on and the rail (AddRider, AddRailRider)
	float               voiceSeconds;
	int                 maxCans;       // 0x0C
	float               sprayDelay;    // 0x10
	float               dropTime;      // 0x14, drop time of EnterDrop
	float               dropRate;      // 0x18, crawl drop rate
	float               dropRateHeld;  // 0x1C, crawl drop rate with the button held
	int                 tiredStamina;  // 0x20
	int                 damageRam;     // 0x24
	int                 damageHold;    // 0x28
	int                 damageSlam;    // 0x2C
	int                 damageBarricade; // 0x30
	int                 damageFire;    // 0x34
	int                 damageGun;     // 0x38
	int                 damageExplosion; // 0x3C
	int                 damageFall;    // 0x40, also the damage of CrashLand
	int                 damageReverseHit;  // 0x44, damage of the hits that turn the speed round
	int                 damageStageFall; // 0x48, damage of the stage fall
	int                 cansToBoost;   // 0x4C
	float               unused_0x50;
	float               heldTopSpeed;            // 0x54, top speed while CountHolders is nonzero
	float               unused_0x58;
	float               jumpHeight;    // 0x5C, height of the jump
	UINT                jumpFrames;    // 0x60
	float               grindWallrideStartSpeedMultiplier; // 0x64
	float               unused_0x68;
	float               fallLimit;     // 0x6C, largest fall speed of ApplyFallStep
	float               unused_0x70;
	float               unused_0x74;
	float               riseShare;     // 0x78
	int                 minRiseFrames; // 0x7C, frames before the rise may stop
	float               maxFallSpeed;  // 0x80, largest fall speed
	float               airAccel;      // 0x84, speed gained in the air
	float               airBrake;      // 0x88, speed lost in the air
	int                 heldRiseFrames;     // 0x8C
	float               knockHeight;   // 0x90
	UINT                knockFrames;   // 0x94
	float               airTrickSpeed; // 0x98
	float               unused_0x9C;
	float               unused_0xA0;
	int                 unused_0xA4;
	PlayerMoveStats move[2];       // 0xA8
	float               unused_0x1D8;
	float               gStamina;      // 0x1DC
};

struct AnimationPartRecord {
	BYTE models[3];
	BYTE flags;
};

// Sets of animation flag bytes of the frames: the four bytes of a frame give the three models
// of partModels and flags for animationFlags
struct PlayerFlagList {
	int    animation;
	BYTE * flags;
	UINT   count;
	int    unused_0x0C;
};

struct FrameFlagLists {
	PlayerFlagList lists[31];
	UINT           count;
};

// A point of the character file on a mesh of the model
struct AttachPoint {
	D3DVECTOR position;
	UINT      mesh;
};

struct GrindPathRow {
	float values[12];
};

// A bone of a part (0x20 bytes, eight from 0x50 in the part)
struct PlayerPartBone {
	float position[3];
	float radius;
	UINT  node;
	BOOL  enabled;
	BYTE  pad_0x18[8];
};

// One of the ten parts in the current player file (0x250 bytes): the settings
// LoadCharacterFiles copies into the part's CClothGrid, and
// the bones of its collision spheres
struct PlayerPart {
	float gravity;
	float velocityScale;
	float anchorPull;
	float windStrength;
	float firstWind[3];
	DWORD unused_0x1C;
	float lastWind[3];
	DWORD unused_0x2C;
	float modelOutlineDepth; // the outlineDepth of the part's model
	UINT  node;             // 0x34
	BOOL  shown;            // 0x38
	float wobbleStrength;   // 0x3C
	BOOL  lit;              // 0x40, uses the player's colour values
	BYTE  pad_0x44[0x50 - 0x44];
	PlayerPartBone bones[8]; // 0x50
	BYTE  pad_0x150[0x250 - 0x150];
};

// The first section; the loader makes the collider's parts a pointer
struct PlayerStatsBlock {
	PlayerStats         stats;
	D3DVECTOR           probePoints[200];    // 0x1E0
	ColliderSphere      collider;            // 0xB40
	AnimationPartRecord animationParts[500]; // 0xB58
	AttachPoint         attachPoints[50];    // 0x1328
	PlayerPart          parts[10];           // 0x1648
};

// The fourth section; the loader makes the flags of the lists pointers
struct PlayerTables {
	int            comboStarts[16];
	UINT           popupTable[64][2];  // 0x40
	D3DVECTOR      backTagCorners[16]; // 0x240
	GrindPathRow   grindPathRows[32];  // 0x300
	FrameFlagLists frameFlagLists;     // 0x900
};

#endif

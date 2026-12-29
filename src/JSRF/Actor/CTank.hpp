/* JSRF Decompilation: JSRF/Actor/CTank.hpp
Declarations for the object at 0x000EDB00 (see CTank.cpp): the state
machine CTank (vtable 0x001CEFAC, 0x3C8 bytes) of a mission object that
fights with a model, a second tag and effects on four probes of the collision
manager, derived from CPointWalker.
*/

#ifndef CTANK_HPP
#define CTANK_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, PointWalkParams, max
#include "CSquadEnemy.hpp" // NewAnimation
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "CArmKaijin.hpp"
#include "../Mission/MissionObjectManager.hpp" // MissionRecord
#include "../Player/PlayerCollision.hpp" // ObjectGrindPathNode
#include "../Stage/CMotionStageObjects.hpp" // ObjectCollisionNode
#include "../Event/Action.hpp"        // g_lpActMan
#include "../Stage/CFallingStageObjects.hpp" // ObjectCollisionEntry
#include "Shot.hpp" // SpawnShot
#include "../Player/PlayerHelpers.hpp" // vDiff, vNorm, vDot, vAdd
#include "../Files/SaveData.hpp"      // g_scratchPad
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

int  __cdecl ATan(float a, float b);

// The timings and the range of a kind of attack (0x20 bytes, g_tankCannonRecord and
// g_tankShootRecord)
struct TankRecord {
	int   rearmFrames;         // 0x00, frames of the countdown once the player is out of range
	int   unused_0x04;   // 0x04
	float attackRange;   // 0x08, how near the player has to be
	int   repeats;   // 0x0C, how many times
	int   intervalFrames;         // 0x10, frames between the times
	int   unused_0x14;   // 0x14
	int   windupFrames;         // 0x18, frames before the first time
	int   unused_0x1C;   // 0x1C
};

struct CTank;
typedef void (CTank::*TankState)();

struct CTank : CPointWalker {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_DRIVER_RISES  = 0x1000,    // its tag cannot be painted yet
		FLAG_OUT_OF_VIEW   = 0x400000,
		FLAG_DRIVER_SHOOTS = 0x1000000,
		FLAG_DRIVER_FIGHTS = 0x2000000  // both tags at the sides are painted
	};

	// By g_tankStates, from its entry 11
	enum {
		STAGE_NONE,
		STAGE_START_CANNON,
		STAGE_FIRE_CANNON,
		STAGE_REARM,
		STAGE_START_BARREL_SWING,
		STAGE_SWING_BARREL,
		STAGE_START_SHOOTING,
		STAGE_SHOOT_AT_PLAYER,
		STAGE_END_SHOOTING
	};

	// By g_tankStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_PATROL,
		STATE_WATCH_PLAYER,
		STATE_AIM_TURRET,
		STATE_SHOW_DRIVER,
		STATE_RISE_OUT,
		STATE_TURN_DRIVER_TO_PLAYER,
		STATE_FINISH_FALL
	};

	BYTE                     pad_0x78[0x30];
	float                    footFall[4];     // 0xA8, the height of each foot
	BYTE                     pad_0xB8[8];
	D3DVECTOR4               viewSphere;          // 0xC0, the model's place in view space
	int                      visibility;      // 0xD0, how visible the model is (GetVisibility)
	TankRecord *     record;          // 0xD4
	int                      repeatsLeft;     // 0xD8, a countdown of repetitions
	int                      stage;           // 0xDC, indexes the table from entry 11
	int                      turretYaw;       // 0xE0, the turn of the head from the body
	int                      turretPitch;     // 0xE4, the tilt of the head
	int                      swayAngle;       // 0xE8, the sway of the head
	int                      swayStep;        // 0xEC, the step of the sway
	int                      timer;           // 0xF0
	CModel **    models;          // 0xF4
	Motion **            animations;      // 0xF8
	Motion *                   pose;            // 0xFC
	float                    walkFrame;       // 0x100, the frame of the walk
	BYTE                     pad_0x104[8];
	float                    frames[3];       // 0x10C
	ColliderSphere *         collider;        // 0x118
	ColliderSphere *         shape;           // 0x11C
	ObjectCollisionNode *                   collision;       // 0x120
	CollisionQuery           floors[4];       // 0x124
	ColliderSphereQuery      sphereQueries[5]; // 0x234, the first is the body
	D3DVECTOR                corners[8];      // 0x2E8
	ObjectCollisionEntry entry;           // 0x348
	UINT                     rail;            // 0x350, MakeRail
	UINT                     tags[3];         // 0x354
	float                    tagFractions[2]; // 0x360, the glow of the side tags (0 and 1)
	float                    bodyTagFraction;      // 0x368
	float                    tagOffsets[2];   // 0x36C, the paint of the side tags
	float                    bodyTagOffset;        // 0x374
	int                      point;           // 0x378
	D3DVECTOR                place;           // 0x37C
	Angles               angles;          // 0x388
	Motion *                  clip;            // 0x394
	float                    frame;           // 0x398
	int                      effects[2];      // 0x39C
	int                      effects2[4];     // 0x3A4
	int                      handles[3];      // 0x3B4
	int                      gunSound;          // 0x3C0, a sound of the driver's gun
	int                      secondGunSound;    // 0x3C4, a sound of the driver's gun

	CTank(CMissionObject * owner);
	virtual ~CTank();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitForPlayer();
	virtual void Patrol();
	virtual void UpdatePose();
	virtual void UpdateContacts();

	// States, by number in g_tankStates (the first three are the slots above)
	void WatchPlayer();
	void AimTurret();
	void ShowDriver();
	void RiseOut();
	void TurnDriverToPlayer();
	void FinishFall();
	void EmptyState() {}                              // the empty states 9 to 11
	// The stages, from entry 11
	void StartCannon();
	void FireCannon();
	void Rearm();
	void StartBarrelSwing();
	void SwingBarrel();
	void StartShooting();
	void ShootAtPlayer();
	void EndShooting();

	// Not virtual
	void PoseCollision();
	void FollowFloor();
	void TurnTurretToPlayer();
	void SetGunSoundsPlaying(int enabled);
	void PoseTank();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayTankSound(int event, D3DVECTOR * position);

// Makes the machine of a mission object
void __cdecl MakeTank(CMissionObject * owner, MissionRecord * record);

#endif

/* JSRF Decompilation: JSRF/Actor/CTank.hpp
CTank (vtable 0x001CEFAC): the machine of a tank that drives a list of points, aims its turret and shoots at
the player.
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

// One of its two attacks
struct TankRecord {
	int   rearmFrames;         // 0x00, frames until the next attack
	int   unused_0x04;   // 0x04
	float attackRange;   // 0x08, to the player
	int   repeats;   // 0x0C, how often in an attack
	int   intervalFrames;         // 0x10, between two shots
	int   unused_0x14;   // 0x14
	int   windupFrames;         // 0x18, before the first
	int   unused_0x1C;   // 0x1C
};

struct CTank;
typedef void (CTank::*TankState)();

struct CTank : CPointWalker {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_DRIVER_RISES  = 0x1000,    // its tag cannot be painted yet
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
		STATE_FINISH_FALL,
		STATE_OVER
	};

	BYTE                     pad_0x78[0x30];
	float                    footFall[4];     // 0xA8, how fast each foot falls
	BYTE                     pad_0xB8[8];
	D3DVECTOR4               viewSphere;          // 0xC0, the model's place in view space
	int                      visibility;      // 0xD0, eVISIBILITY
	TankRecord *     record;          // 0xD4
	int                      repeatsLeft;     // 0xD8, counted down
	int                      stage;           // 0xDC, STAGE_*
	int                      turretYaw;       // 0xE0, from the body
	int                      turretPitch;     // 0xE4, the tilt of the turret
	int                      swayAngle;       // 0xE8, of the turret
	int                      swayStep;        // 0xEC, of a frame
	int                      timer;           // 0xF0
	CModel **    models;          // 0xF4
	Motion **            animations;      // 0xF8
	Motion *                   pose;            // 0xFC
	float                    walkFrame;       // 0x100
	BYTE                     pad_0x104[8];
	float                    frames[3];       // 0x10C
	ColliderSphere *         collider;        // 0x118
	ColliderSphere *         shape;           // 0x11C
	ObjectCollisionNode *                   collision;       // 0x120
	CollisionQuery           floors[4];       // 0x124
	ColliderSphereQuery      sphereQueries[5]; // 0x234, the first is the body
	D3DVECTOR                corners[8];      // 0x2E8
	ObjectCollisionEntry entry;           // 0x348
	UINT                     rail;            // 0x350, from MakeRail
	UINT                     tags[3];         // 0x354
	float                    tagFractions[2]; // 0x360, of the tags at the sides, how far they are painted
	float                    bodyTagFraction;      // 0x368
	float                    tagOffsets[2];   // 0x36C, of the tags at the sides, of their textures
	float                    bodyTagOffset;        // 0x374
	int                      point;           // 0x378
	D3DVECTOR                place;           // 0x37C
	Angles               angles;          // 0x388
	Motion *                  clip;            // 0x394
	float                    frame;           // 0x398
	int                      effects[2];      // 0x39C
	int                      effects2[4];     // 0x3A4
	int                      handles[3];      // 0x3B4
	int                      gunSound;          // 0x3C0, of the driver
	int                      secondGunSound;    // 0x3C4, of the driver

	CTank(CMissionObject * owner);
	virtual ~CTank();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitForPlayer();
	virtual void Patrol();
	virtual void UpdatePose();
	virtual void UpdateContacts();

	// The states; the first three are in CPointWalker
	void WatchPlayer();
	void AimTurret();
	void ShowDriver();
	void RiseOut();
	void TurnDriverToPlayer();
	void FinishFall();
	void EmptyState() {}                              // STATE_OVER, 10 and STAGE_NONE
	// The stages
	void StartCannon();
	void FireCannon();
	void Rearm();
	void StartBarrelSwing();
	void SwingBarrel();
	void StartShooting();
	void ShootAtPlayer();
	void EndShooting();

	void PoseCollision();
	void FollowFloor();
	void TurnTurretToPlayer();
	void SetGunSoundsPlaying(int enabled);
	void PoseTank();
};

// The sound for an event of the owner
int __cdecl PlayTankSound(int event, D3DVECTOR * position);

// Makes the machine of a mission object
void __cdecl MakeTank(CMissionObject * owner, MissionRecord * record);

#endif

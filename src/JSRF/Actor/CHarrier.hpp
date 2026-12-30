/* JSRF Decompilation: JSRF/Actor/CHarrier.hpp
CHarrier (vtable 0x001CE780): the machine of a jet that flies a list of points, watches the player and
launches missiles.
*/

#ifndef CHARRIER_HPP
#define CHARRIER_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, PointWalkParams
#include "CSquadEnemy.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Stage/CFallingStageObjects.hpp" // ObjectCollisionEntry
#include "../Player/PlayerHelpers.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "Missile.hpp"

// The attack
struct HarrierRecord {
	int   rearmFrames;         // 0x00, frames until the next attack
	int   unused_0x04;
	float attackRange;   // 0x08, to the player
	int   unused_0x0C;
	int   shotInterval;        // 0x10, between the missiles, in frames
	int   unused_0x14;
	int   unused_0x18;
	int   unused_0x1C;
	int   unused_0x20;
};

struct CHarrier;
typedef void (CHarrier::*HarrierState)();

struct CHarrier : CPointWalker {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_RIDDEN  = 0x1000000, // by the player
		FLAG_SHOOTS  = 0x2000000,
		FLAG_PAINTED = 0x4000000,
		FLAG_GONE    = 0x8000000  // after the blast
	};

	// By g_harrierStates, from its entry 8
	enum {
		MODE_HOLD_FIRE,
		MODE_START_ATTACK,
		MODE_LAUNCH_MISSILE,
		MODE_REARM
	};

	// By g_harrierStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_PATROL,
		STATE_WATCH_PLAYER,
		STATE_TURN_TO_POINT,
		STATE_BLOW_UP,
		STATE_HIDE_AFTER_BLAST,
		STATE_REMOVE
	};

	DWORD                    unused_0x78[4];
	int                      visibility;    // 0x88, eVISIBILITY
	HarrierRecord *     record;        // 0x8C
	DWORD                    unused_0x90[2];
	int                      mode;          // 0x98, MODE_*
	Sphere                   viewSphere;        // 0x9C, the model's place in view space
	int                      countdown;      // 0xAC
	UINT                     nextPlace;     // 0xB0, the place that the next missile leaves from
	CModel **    models;        // 0xB4
	ColliderSphere *         collider;      // 0xB8
	ColliderSphere *         shape;         // 0xBC
	ObjectCollisionNode *                   collision;     // 0xC0
	CollisionQuery           floor;         // 0xC4
	ColliderSphereQuery      sphereQuery;   // 0x108
	ObjectCollisionEntry objectCollision; // 0x12C
	UINT                     tag;           // 0x134
	float                    tagFraction;     // 0x138
	float                    tagOffset;          // 0x13C
	int                      point;         // 0x140
	int                      effectHandles[4]; // 0x144
	int                      hoverSound;    // 0x154
	int                      flySound;      // 0x158

	CHarrier(CMissionObject * owner);
	virtual ~CHarrier();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitForPlayer() {}
	virtual void Patrol();
	virtual void UpdatePose();
	virtual void UpdateContacts();
	virtual BOOL TurnTowardPoint(int * angles, float distance, D3DVECTOR * direction);

	// The states; the first three are in CPointWalker
	void WatchPlayer();
	void TurnToPoint();
	void BlowUp();
	void HideAfterBlast();
	void Remove();
	void StartAttack();
	void LaunchMissile();
	void Rearm();

	void HoldFire() {}                             // MODE_HOLD_FIRE
	void UpdateCollision();
	BOOL IsPlayerInAttackRange();
};

// The sound for an event of the owner
int __cdecl PlayHarrierSound(int event, D3DVECTOR * point);

// Makes the machine of a mission object
void __cdecl MakeHarrier(CMissionObject * owner, MissionRecord * record);

// Its states, body and tag
extern HarrierState g_harrierStates[12];
extern ColliderSphere g_harrierCollider;
extern TagData g_harrierTag;
extern PointWalkParams g_harrierParams;
extern HarrierRecord g_harrierRecord;

#endif

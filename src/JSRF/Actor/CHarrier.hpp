/* JSRF Decompilation: JSRF/Actor/CHarrier.hpp
Declarations for the object at 0x000DB840 (see CHarrier.cpp): the state
machine CHarrier (vtable 0x001CE780, 0x15C bytes) of a mission object that
walks a list of points and turns toward the player, derived from CPointWalker.
*/

#ifndef CHARRIER_HPP
#define CHARRIER_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, PointWalkParams, max, vDist
#include "CSquadEnemy.hpp" // PoseTreeAtTime, AddMapObject
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Stage/CFallingStageObjects.hpp" // ObjectCollisionEntry
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);
void __cdecl SpawnMissile(D3DVECTOR * position, D3DVECTOR * direction, int id);

// The timings and the range of the attack (0x24 bytes, g_harrierRecord)
struct HarrierRecord {
	int   rearmFrames;         // 0x00, frames of the countdown once the player is out of range
	int   unused_0x04;
	float attackRange;   // 0x08, how near the player has to be
	int   unused_0x0C;
	int   shotInterval;        // 0x10, frames between the missiles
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
		FLAG_OUT_OF_VIEW = 0x400000,
		FLAG_RIDDEN      = 0x1000000, // by the player
		FLAG_SHOOTS      = 0x2000000,
		FLAG_PAINTED     = 0x4000000,
		FLAG_GONE        = 0x8000000  // after the blast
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

	BYTE                     pad_0x78[0x10];
	int                      visibility;    // 0x88, how visible the model is (GetVisibility)
	HarrierRecord *     record;        // 0x8C
	BYTE                     pad_0x90[8];
	int                      mode;          // 0x98, indexes the table from entry 8
	D3DVECTOR4               viewSphere;        // 0x9C, the model's place in view space
	int                      countdown;      // 0xAC, a countdown
	UINT                     nextPlace;     // 0xB0, the next of four places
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
	int                      effectHandles[4]; // 0x144, the first pair and then the second pair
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
	virtual BOOL TurnTowardPoint(int * angles, float distance, float * direction);

	// States, by number in g_harrierStates (the first three are in the base object)
	void WatchPlayer();
	void TurnToPoint();
	void BlowUp();
	void HideAfterBlast();
	void Remove();
	void StartAttack();
	void LaunchMissile();
	void Rearm();

	// Not virtual
	void HoldFire() {}                             // the empty state 8
	void UpdateCollision();
	BOOL IsPlayerInAttackRange();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayHarrierSound(int event, D3DVECTOR * point);

// Makes the machine of a mission object
void __cdecl MakeHarrier(CMissionObject * owner, MissionRecord * record);

#endif

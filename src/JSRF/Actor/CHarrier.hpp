/* JSRF Decompilation: JSRF/Actor/CHarrier.hpp
Declarations for the object at 0x000DB840 (see CHarrier.cpp): the state
machine CHarrier (vtable 0x001CE780, 0x15C bytes) of a mission object that
walks a list of points and turns toward the player, derived from CPointWalker.
*/

#ifndef CHARRIER_HPP
#define CHARRIER_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, PointWalkParams, max, vDist
#include "CSquadEnemy.hpp" // EnemyModel, AnimationTable, PoseTreeAtTime, AddMapObject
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

// What the machine reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_HARRIER, 0, 0) returns
struct HarrierFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	AnimationTable *         animations;   // 0x18
	BYTE                   pad_0x1C[4];
	CollisionTreeNode * *               collisions;   // 0x20
};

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
	BYTE                     pad_0x78[0x10];
	int                      visibility;    // 0x88, how visible the model is (GetVisibility)
	HarrierRecord *     record;        // 0x8C
	BYTE                     pad_0x90[8];
	int                      mode;          // 0x98, indexes the table from entry 8
	D3DVECTOR4               viewSphere;        // 0x9C, the model's place in view space
	int                      countdown;      // 0xAC, a countdown
	UINT                     nextPlace;     // 0xB0, the next of four places
	EnemyModel * *    models;        // 0xB4
	ColliderSphere *         collider;      // 0xB8
	ColliderSphere *         shape;         // 0xBC
	ObjectCollisionNode *                   collision;     // 0xC0
	CollisionQuery           floor;         // 0xC4
	ColliderSphereQuery      sphereQuery;   // 0x108
	ObjectCollisionEntry objectCollision; // 0x12C
	int                      tag;           // 0x134
	float                    tagFraction;     // 0x138
	float                    tagOffset;          // 0x13C
	int                      point;         // 0x140
	int                      effectHandles[4]; // 0x144, the first pair and then the second pair
	int                      hoverSound;    // 0x154
	int                      flySound;      // 0x158

	CHarrier(CMissionObject * owner);          // 0x000DB8F0
	virtual ~CHarrier();                             // 0x000DBA90, scalar deleting destructor 0x000DC470
	virtual void Draw(unsigned phase);             // 0x000DBBA0
	virtual void DrawFreezeCam(unsigned phase);               // 0x000DBD80
	virtual void PlaceAtStart();                       // 0x000DBF00
	virtual void WaitForPlayer() {}                    // inline, folded into 0x00011C90
	virtual void Patrol();                             // 0x000DBF40
	virtual void UpdatePose();                                // 0x000DC490
	virtual void UpdateContacts();                           // 0x000DC750
	virtual BOOL TurnTowardPoint(int * angles, float distance, float * direction);  // 0x000DC290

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
	void HoldFire() {}                             // the empty state 8, folded into 0x00011C90
	void UpdateCollision();
	BOOL IsPlayerInAttackRange();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayHarrierSound(int event, D3DVECTOR * point);

// Makes the machine of a mission object
void __cdecl MakeHarrier(CMissionObject * owner, MissionRecord * record);

#endif

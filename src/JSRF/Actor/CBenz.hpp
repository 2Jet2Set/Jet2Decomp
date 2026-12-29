/* JSRF Decompilation: JSRF/Actor/CBenz.hpp
Declarations for the object at 0x000D62C0 (see CBenz.cpp): the sound
helper of the owner and the mission object CBenz (vtable 0x001CE5F0,
0x2E0 bytes) that drives a list of points and is pushed out of the walls, derived
from CPointWalker.
*/

#ifndef CBENZ_HPP
#define CBENZ_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, SegmentHits, FindHitWithFlags
#include "CArmKaijin.hpp" // EnemyFile, vNormalized, NewAnimation, CPlayer, ColliderSphere
#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer
#include "../Mission/MissionObjectManager.hpp" // g_missionGeometry, MissionRecord
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Hud/Timer.hpp" // MakeSegment, SegmentRecord
#include "../Stage/CPointRegistry.hpp" // DistanceToLine
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Stage/CSysTagManager.hpp" // CEffectManager, g_lpTagManager
#include "../Player/Motion.hpp"

int __cdecl PlayBenzSound(int id, D3DVECTOR * position);

// What the object reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_BENZ, 0, 0) returns
struct CarFile {
	CModel * *  models;         // 0x00
	BYTE          pad_0x04[0x14];
	Motion * *     animations;   // 0x18
	BYTE          pad_0x1C[4];
	CollisionTreeNode * *      collisions;   // 0x20
};

// The parameters of the walk and one more word (0x30 bytes, g_benzParams)
struct CarWalkParams {
	PointWalkParams walk;          // 0x00
	DWORD           unused_0x2C;   // 0x2C
};

struct CBenz : CPointWalker {
	BYTE                    pad_0x78[0x30];
	float                   footFallSpeed[4];    // 0xA8
	BYTE                    pad_0xB8[0x10];
	int                     lastYaw;             // 0xC8
	BYTE                    pad_0xCC[4];
	D3DVECTOR4              viewSphere;     // 0xD0, the model's place in view space
	int                     visibility;     // 0xE0, how visible the model is (GetVisibility)
	float                   lastSpeed;          // 0xE4
	float                   fallStartY;       // 0xE8
	CModel * *            models;           // 0xEC
	Motion * *               animations;     // 0xF0
	Motion *                  pose;           // 0xF4
	float                   walkFrame;       // 0xF8
	float                   moveBlend;              // 0xFC
	float                   turnBlend;            // 0x100
	ColliderSphere *        collider;       // 0x104
	ColliderSphere *        shape;          // 0x108
	ObjectCollisionNode *                  collision;      // 0x10C
	CollisionQuery          queries[4];     // 0x110
	ColliderSphereQuery     body;           // 0x220
	D3DVECTOR               bounds[8];      // 0x244
	ObjectCollisionEntry entry;         // 0x2A4
	int                     tag;            // 0x2AC
	float                   tagFraction;      // 0x2B0
	float                   tagOffset;           // 0x2B4
	int                     point;          // 0x2B8
	int                     cornerEffects[4]; // 0x2BC
	int                     handle;         // 0x2CC
	int                     sounds[4];      // 0x2D0

	CBenz(CMissionObject * owner);                 // 0x000D6350
	virtual ~CBenz();                                    // 0x000D6530, scalar deleting destructor 0x000D77B0
	virtual void Draw(unsigned phase);                    // 0x000D6640
	virtual void DrawFreezeCam(unsigned phase);                      // 0x000D6830
	virtual void PlaceAtStart();                              // 0x000D6980
	virtual void WaitForPlayer();                             // 0x000D6A00
	virtual void Patrol();                                    // 0x000D7950
	virtual void UpdatePose();                                       // 0x000D77D0
	virtual void UpdateContacts();                                  // 0x000D7880

	void SlideAway();
	void StopTagged();
	void BecomeWreck();
	void BlowUp();
	void Remove();
	void QueueFootQueries();
	void SettleOnFloor();
	void WalkToPlayer();                                        // folded into the same method of CPatcar (0x000E90A0)
	BOOL IsPlayerNearRoute(BOOL updateIndex);                   // 0x000D7540
	void ChasePlayer();                                   // a state of the table
	void UpdateAnimations();
};

// The factory: makes the object for a mission object and hands the object its
// sound callback
void __cdecl MakeBenz(CMissionObject * object, MissionRecord * record);

#endif

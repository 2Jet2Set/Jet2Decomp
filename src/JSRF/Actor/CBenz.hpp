/* JSRF Decompilation: JSRF/Actor/CBenz.hpp
Declarations for the object at 0x000D62C0 (see CBenz.cpp): the sound
helper of the owner and the mission object CBenz (vtable 0x001CE5F0,
0x2E0 bytes) that drives a list of points and is pushed out of the walls, derived
from CPointWalker.
*/

#ifndef CBENZ_HPP
#define CBENZ_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, SegmentHits, FindHitWithFlags
#include "CArmKaijin.hpp" // vNormalized, NewAnimation, CPlayer, ColliderSphere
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

// The parameters of the walk and one more word (0x30 bytes, g_benzParams)
struct CarWalkParams {
	PointWalkParams walk;          // 0x00
	DWORD           unused_0x2C;   // 0x2C
};

struct CBenz : CPointWalker {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_OUT_OF_VIEW = 0x400000,
		FLAG_WRECK       = 0x1000000
	};

	// By g_benzStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_PATROL,
		STATE_CHASE_PLAYER,
		STATE_SLIDE_AWAY,
		STATE_STOP_TAGGED = 6,
		STATE_BECOME_WRECK,
		STATE_BLOW_UP,
		STATE_REMOVE
	};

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
	float                   accelFrame;             // 0xFC
	float                   turnFrame;            // 0x100
	ColliderSphere *        collider;       // 0x104
	ColliderSphere *        shape;          // 0x108
	ObjectCollisionNode *                  collision;      // 0x10C
	CollisionQuery          queries[4];     // 0x110
	ColliderSphereQuery     body;           // 0x220
	D3DVECTOR               bounds[8];      // 0x244
	ObjectCollisionEntry entry;         // 0x2A4
	UINT                    tag;            // 0x2AC
	float                   tagFraction;      // 0x2B0
	float                   tagOffset;           // 0x2B4
	int                     point;          // 0x2B8
	int                     cornerEffects[4]; // 0x2BC
	int                     handle;         // 0x2CC
	int                     sounds[4];      // 0x2D0

	CBenz(CMissionObject * owner);
	virtual ~CBenz();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitForPlayer();
	virtual void Patrol();
	virtual void UpdatePose();
	virtual void UpdateContacts();

	void SlideAway();
	void StopTagged();
	void BecomeWreck();
	void BlowUp();
	void Remove();
	void QueueFootQueries();
	void SettleOnFloor();
	void WalkToPlayer();
	BOOL IsPlayerNearRoute(BOOL updateIndex);
	void ChasePlayer();                                   // a state of the table
	void UpdateAnimations();
};

// The factory: makes the object for a mission object and hands the object its
// sound callback
void __cdecl MakeBenz(CMissionObject * object, MissionRecord * record);

#endif

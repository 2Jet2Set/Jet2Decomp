/* JSRF Decompilation: JSRF/Actor/CHeli.hpp
Declarations for the object at 0x000E03A0 (see CHeli.cpp): the state
machine CHeli (vtable 0x001CE804, 0x138 bytes) of a mission object that
walks a list of points and aims at the player, derived from CPointWalker.
*/

#ifndef CHELI_HPP
#define CHELI_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, max, vDist
#include "CSquadEnemy.hpp" // NewAnimation
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Event/EventPlayerTypes.hpp" // NewAnimation
#include "../../MUSASHI/MMatrix.hpp"

#include "Shot.hpp" // SpawnShot
BOOL SampleBonePose(struct Motion * anim, float frame, UINT bone, struct AnimPose * out);
int  __cdecl ATan(float a, float b);

// The timings and the range of the attack (0x24 bytes, g_heliRecord)
struct HeliRecord {
	int   rearmFrames;  // 0x00, frames to wait after the attacks
	int   unused_0x04;
	float playerRange;   // 0x08, how near the player has to be
	int   shotCount;    // 0x0C, shots in an attack
	int   shotInterval;    // 0x10, frames between the shots
	int   unused_0x14;
	int   firstShotFrames;    // 0x18, frames before the first shot
	int   unused_0x1C;
	int   unused_0x20;
};

struct CHeli;
typedef void (CHeli::*HeliState)();

struct CHeli : CPointWalker {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_OUT_OF_VIEW = 0x400000,
		FLAG_FLIES       = 0x1000000, // along the animation of its point
		FLAG_SHOOTS      = 0x2000000,
		FLAG_PAINTED     = 0x4000000,
		FLAG_GONE        = 0x8000000  // after the blast
	};

	// By g_heliStates, from its entry 9
	enum {
		MODE_HOLD_FIRE,
		MODE_START_ATTACK,
		MODE_SHOOT,
		MODE_REARM
	};

	// By g_heliStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_PATROL,
		STATE_FLY_TO_POINT,
		STATE_HOVER_AT_POINT,
		STATE_HOVER_IN_PLACE,
		STATE_BLOW_UP,
		STATE_HIDE_AFTER_BLAST,
		STATE_REMOVE
	};

	int                      pointIndex;      // 0x78, the point that the object is on, rounded
	BYTE                     pad_0x7C[0xC];
	int                      visibility;    // 0x88, how visible the model is (GetVisibility)
	HeliRecord *     record;        // 0x8C
	int                      shotsLeft;       // 0x90, a countdown of shots
	int                      gunTilt;              // 0x94, the angles of the gun
	int                      gunPitch;             // 0x98
	int                      gunRoll;             // 0x9C
	int                      mode;          // 0xA0, indexes the table from entry 9
	D3DVECTOR4               viewSphere;        // 0xA4, the model's place in view space
	int                      modeFrames;      // 0xB4, a countdown
	CModel **    models;        // 0xB8
	Motion **       animations; // 0xBC, 0 at rest, 1 the shot, 2 the gun, from 5 on two for each point
	Motion *                   blend;         // 0xC0
	Motion *                  pointAnimation;      // 0xC4, the animation that plays
	float                    animationFrame;      // 0xC8, its frame
	float                    restFrame;            // 0xCC, frame of the rest animation
	float                    fireFrame;             // 0xD0, frame of the shot
	BYTE                     pad_0xD4[0xC];
	float                    sinceShot;             // 0xE0
	ColliderSphere *         collider;      // 0xE4
	ColliderSphere *         shape;         // 0xE8
	ColliderSphereQuery      sphereQuery;   // 0xEC
	UINT                     tag;           // 0x110
	float                    tagFraction;          // 0x114
	float                    tagOffset;           // 0x118
	int                      point;         // 0x11C
	int                      shotEffects[2]; // 0x120
	int                      engineSounds[2]; // 0x128
	int                      gunSound;      // 0x130
	int                      hitSound;      // 0x134

	CHeli(CMissionObject * owner);
	virtual ~CHeli();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitForPlayer() {}
	virtual void Patrol();
	virtual void UpdatePose();
	virtual void UpdateContacts();
	virtual BOOL TurnTowardPoint(int * angles, float distance, float * direction);

	// States, by number in g_heliStates (the first three are the virtual slots)
	void FlyToPoint();
	void HoverAtPoint();
	void HoverInPlace();
	void BlowUp();
	void HideAfterBlast();
	void Remove();
	void StartAttack();
	void Shoot();
	void Rearm();

	// Not virtual
	void HoldFire();                               // the empty state 9
	void AimGunAtPlayer();
	BOOL IsPlayerNearOtherEnd();
	BOOL TurnToStartHeading();
	void PlayAnimation();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayHeliSound(int event, D3DVECTOR * soundPosition);

// Makes the machine of a mission object
void __cdecl MakeHeli(CMissionObject * owner, MissionRecord * record);

#endif

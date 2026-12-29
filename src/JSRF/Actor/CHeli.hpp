/* JSRF Decompilation: JSRF/Actor/CHeli.hpp
Declarations for the object at 0x000E03A0 (see CHeli.cpp): the state
machine CHeli (vtable 0x001CE804, 0x138 bytes) of a mission object that
walks a list of points and aims at the player, derived from CPointWalker.
*/

#ifndef CHELI_HPP
#define CHELI_HPP

#include "CPointWalker.hpp" // CPointWalker, WalkPoint, max, vDist
#include "CPathEnemy.hpp" // EnemyModel, NewAnimation
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Stage/TouchTrigger.hpp" // MakeExplosion
#include "../Event/EventPlayerTypes.hpp" // NewAnimation
#include "../../MUSASHI/MMatrix.hpp"

#include "Shot.hpp" // SpawnShot
BOOL SampleBonePose(struct Motion * anim, float frame, UINT bone, struct AnimPose * out);
int  __cdecl ATan(float a, float b);

// What the machine reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_HELI, 0, 0) returns
struct HeliFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	struct HeliAnimations * animations;  // 0x18
};

// The animations: one that is played at rest and a table of pairs
struct HeliAnimations {
	Motion * rest;          // 0x00
	Motion * fireAnim;       // 0x04, the throw
	Motion * gunPitchAnim;  // 0x08, the head
	BYTE    pad_0x0C[0x8];
	Motion * entries[1];    // 0x14, two for each point
};

// The timings and the range of the attack (0x24 bytes, g_heliRecord)
struct HeliRecord {
	int   rearmFrames;  // 0x00, frames to wait after the attacks
	int   unused_0x04;
	float playerRange;   // 0x08, how near the player has to be
	int   shotCount;    // 0x0C, throws in an attack
	int   shotInterval;    // 0x10, frames between the throws
	int   unused_0x14;
	int   firstShotFrames;    // 0x18, frames before the first throw
	int   unused_0x1C;
	int   unused_0x20;
};

struct CHeli;
typedef void (CHeli::*HeliState)();

struct CHeli : CPointWalker {
	int                      pointIndex;      // 0x78, the point that the object is on, rounded
	BYTE                     pad_0x7C[0xC];
	int                      fade;          // 0x88, how visible the model is (GetVisibility)
	HeliRecord *     record;        // 0x8C
	int                      shotsLeft;       // 0x90, a countdown of throws
	int                      gunTilt;              // 0x94, the angles of the head
	int                      gunPitch;             // 0x98
	int                      gunRoll;             // 0x9C
	int                      mode;          // 0xA0, indexes the table from entry 8
	D3DVECTOR4               vertex;        // 0xA4, the model's place in view space
	int                      modeFrames;      // 0xB4, a countdown
	EnemyModel * *    models;        // 0xB8
	HeliAnimations *      animations;     // 0xBC
	Motion *                   blend;         // 0xC0
	Motion *                  pointAnimation;      // 0xC4, the animation that plays
	float                    animationFrame;      // 0xC8, its frame
	float                    restFrame;            // 0xCC, frame of the rest animation
	float                    fireFrame;             // 0xD0, frame of the throw
	BYTE                     pad_0xD4[0xC];
	float                    sinceShot;             // 0xE0
	ColliderSphere *         collider;      // 0xE4
	ColliderSphere *         shape;         // 0xE8
	ColliderSphereQuery      sphereQuery;   // 0xEC
	int                      tag;           // 0x110
	float                    tagFraction;          // 0x114
	float                    tagOffset;           // 0x118
	int                      point;         // 0x11C
	int                      shotEffects[2]; // 0x120
	int                      engineSounds[2]; // 0x128
	int                      gunSound;      // 0x130
	int                      hitSound;      // 0x134

	CHeli(CMissionObject * owner);          // 0x000E0440
	virtual ~CHeli();                             // 0x000E05E0, scalar deleting destructor 0x000E1430
	virtual void Draw(unsigned phase);             // 0x000E0710
	virtual void DrawFreezeCam(unsigned phase);               // 0x000E08A0
	virtual void PlaceAtStart();                       // 0x000E0A20
	virtual void WaitForPlayer() {}                    // inline, folded into 0x00011C90
	virtual void Patrol();                             // 0x000E1780
	virtual void UpdatePose();                                // 0x000E1450
	virtual void UpdateContacts();                           // 0x000E16F0
	virtual BOOL TurnTowardPoint(int * angles, float distance, float * direction);  // 0x000E1000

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
	void HoldFire();                               // the empty state 9, folded into 0x00011C90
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

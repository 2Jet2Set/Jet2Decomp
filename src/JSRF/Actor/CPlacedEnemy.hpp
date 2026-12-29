/* JSRF Decompilation: JSRF/Actor/CPlacedEnemy.hpp
Declarations for the object at 0x000F4C80 (see CPlacedEnemy.cpp): the mission
object CPlacedEnemy (vtable 0x001CF220, second vtable 0x001CF214 at 0x44, 0x200
bytes), the base of at least one class in another object (CPlacedKigurumi,
CPlacedKigurumi), with the sound callback that its factory stores in the owner.
*/

#ifndef CPLACEDENEMY_HPP
#define CPLACEDENEMY_HPP

#include "CSquadEnemy.hpp" // EnemyModel, AnimationTable, g_missionPlayer, g_missionGeometry
#include "../Files/EnemyFile.hpp"
#include "Shot.hpp" // SpawnShot
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, g_lpTagManager
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

// What the constructor reads of the record of the mission object that makes
// the object (0x1C bytes: position and heading; the last word is not read)
struct PlacedEnemyRecord {
	D3DVECTOR  position;   // 0x00
	Angles angles;     // 0x0C
	UINT       unused_0x18;   // 0x18
};
struct PlacedEnemyRecords {
	BYTE                 pad_0x00[0x0C];
	UINT                 count;     // 0x0C
	PlacedEnemyRecord * records;   // 0x10
};

// The numbers of the object, a record of 0x5C bytes like the walk parameters
// of CKeikan (g_placedEnemyConfig)
struct PlacedEnemyConfig {
	int   unused_0x00;
	float unused_0x04;
	float unused_0x08;
	float unused_0x0C;
	float unused_0x10;
	float unused_0x14;
	float unused_0x18;
	float unused_0x1C;
	float unused_0x20;
	float unused_0x24;
	float unused_0x28;
	float unused_0x2C;
	float nearLimit;   // up to this distance the model shows fully; it fades from the next one to hideDistance
	float fadeDistance;
	float hideDistance;
	float fallAccel;   // the fall acceleration
	float fallLimit;   // and its limit
	float unused_0x44;
	int   unused_0x48;
	int   unused_0x4C;
	int   turnStep;   // the step of the turn towards the player
	int   unused_0x54;
	int   hitFrames;   // the length of the states of the hit, in frames
};

// More numbers (g_placedEnemyDelays, 9 words)
struct PlacedEnemyDelays {
	int   unused_0x00;
	int   unused_0x04;
	float unused_0x08;
	int   unused_0x0C;
	int   shotInterval;    // frames between the shots
	int   unused_0x14;
	int   firstShotFrames;
	int   unused_0x1C;
	int   unused_0x20;
};

// The animations of the file of the object (FileGet type 0x18 or 0x19, 0x33
// entries are read)
struct PlacedEnemyAnims {
	Motion * entries[0x33];
};

struct CPlacedEnemy;
typedef void (CPlacedEnemy::*PlacedEnemyState)();
extern PlacedEnemyState g_placedEnemyAnimationTable[17];   // the functions of the animations, indexed by animState
extern PlacedEnemyState g_placedEnemyStateTable[19];   // the state functions, indexed by state

struct CPlacedEnemy : CActBase, CMissionMember {
	int                  state;          // 0xBC, index of the state function in g_placedEnemyStateTable
	D3DVECTOR            step;       // 0xC0, the step of the last move
	D3DVECTOR            target;         // 0xCC, where the move ends
	int                  counter;        // 0xD8
	BYTE                 pad_0xDC[0xC];
	D3DVECTOR            moveDirection;       // 0xE8
	int                  turnStartHeading;       // 0xF4, the heading before the turn
	BYTE                 pad_0xF8[0xC];
	float                fallStartY;      // 0x104, the height at the start of a fall
	int                  visibility;      // 0x108, how the model was drawn: 0, 1 or 2
	UINT                 blinkCount;    // 0x10C
	float                blink;               // 0x110
	float                fadeLevel;      // 0x114
	PlacedEnemyConfig * config;         // 0x118
	PlacedEnemyDelays * delays;         // 0x11C
	D3DVECTOR            startPosition;      // 0x120, where it starts
	int                  startHeading;      // 0x12C, how it faces at the start
	EnemyModel *  model;          // 0x130
	EnemyModel *  shadowModel;            // 0x134
	PlacedEnemyAnims * file;           // 0x138
	Motion *              animation;      // 0x13C
	Motion *       blendFrom;      // 0x140, the animation to blend from
	Motion *              turnAnim;      // 0x144, a second animation
	Motion *               currentPose;      // 0x148
	Motion *       secondPose;      // 0x14C, a pose
	Motion *       savedPose;      // 0x150
	float                frame;          // 0x154
	float                blendFromFrame;      // 0x158, the frame of blendFrom
	float                turnPoseTime;      // 0x15C
	float                blendWeight;      // 0x160, the blend
	BYTE                 pad_0x164[4];
	int                  animState;      // 0x168
	int                  lastAnimState;      // 0x16C
	int                  animPhase;      // 0x170
	int                  useSecondPose;           // 0x174, 1 while the animation is posed in secondPose and currentPose follows it
	float                turnFrame;      // 0x178
	ColliderSphere *     collider;       // 0x17C
	ColliderSphere *     colliderTemplate;      // 0x180, the template of the collider
	CollisionQuery       query;          // 0x184
	ColliderSphereQuery  sphereQuery;    // 0x1C8
	int                  tag;            // 0x1EC, in g_lpTagManager, -1 for none
	float                tagFraction;            // 0x1F0
	float                tagOffset;            // 0x1F4
	int                  gunSound;              // 0x1F8, a sound of the owner
	int                  secondGunSound;        // 0x1FC

	CPlacedEnemy(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags, PlacedEnemyRecord * record); // 0x000F5E70
	virtual ~CPlacedEnemy();                                       // 0x000F60C0, scalar deleting destructor 0x000F6A10
	virtual void Exec0Default();                                   // 0x000F61D0
	virtual void Exec1Default();                                   // 0x000F62B0
	virtual void DrawListDefault(unsigned phase);                // 0x000F4DD0
	virtual void DrawListFreezeCam(unsigned phase);              // 0x000F4FF0
	virtual void DrawListUncoveredPause(unsigned phase);         // inline, folded into 0x000B3DE0
	virtual void PlaceAtStart();                      // 0x000F51A0
	virtual void WaitUntilOutOfView();                // 0x000F5310
	virtual void Stand();                             // 0x000F5380
	virtual void RaiseGun();                          // 0x000F53E0
	virtual void ShootAhead();                        // 0x000F63E0
	virtual void ShootAtPlayer();                     // 0x000F6480
	virtual void LowerGun();                          // 0x000F6500
	virtual void LieForward();                        // 0x000F54C0
	virtual void GetUpForward();                      // 0x000F5510
	virtual void LieBackward();                       // 0x000F5550
	virtual void GetUpBackward();                      // 0x000F55A0
	virtual void FlyRight();                           // 0x000F6580
	virtual void LandRight();                          // 0x000F55E0
	virtual void FlyLeft();                            // 0x000F6620
	virtual void LandLeft();                           // 0x000F5600
	virtual void Tagged();                             // 0x000F5620
	virtual void StartFatalFall();                     // 0x000F66C0
	virtual void FatalFall();                          // 0x000F6700
	virtual void Vanish();                             // 0x000F5640
	virtual void HandleContacts();                            // 0x000F6770
	virtual void PlayStand();                                  // 0x000F6B70
	virtual void PlayRaiseGun();                               // 0x000F6BF0
	virtual void PlayShoot();                                  // 0x000F6C40
	virtual void PlayShootTurning();                           // 0x000F6C90
	virtual void PlayLowerGun();                               // 0x000F6D60
	virtual void PlayGetUpForward();                           // 0x000F6DD0
	virtual void PlayGetUpBackward();                          // 0x000F6E30
	virtual void PlayFlyRight();                               // 0x000F6E90
	virtual void PlayLandRight();                              // 0x000F6F00
	virtual void PlayFlyLeft();                                // 0x000F6F70
	virtual void PlayLandLeft();                                // 0x000F6FE0
	virtual void PlayTagged();                                  // 0x000F7050
	virtual void HoldLastFrame();                               // 0x000F70E0
	virtual void PlayFallForward();                             // 0x000F7120
	virtual void PlayFallForwardLanding();                      // 0x000F7180
	virtual void PlayFallBackward();                            // 0x000F71D0
	virtual void PlayFallBackwardLanding();                     // 0x000F7230

	// Not virtual
	void TurnTowardPlayer();
	void Shoot(BOOL aimAtPlayer);
	void BounceRight();
	void BounceLeft();
	void AdvanceTarget();
	void MoveAlongGround();
	void SetupCollision();
	void SetSoundsPlaying(BOOL playing);
	void UpdateAnimation();
};

// The sound for an event of the owner (stored in it by the factory 0x000F6930)
int __cdecl PlayPlacedEnemySound(int event, D3DVECTOR * position);

// Makes the objects of a mission object
void __cdecl MakePlacedEnemy(CMissionObject * owner, PlacedEnemyRecords * record);

#endif

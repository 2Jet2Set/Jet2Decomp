/* JSRF Decompilation: JSRF/Actor/CPlacedEnemy.hpp
Declarations for the object at 0x000F4C80 (see CPlacedEnemy.cpp): the mission
object CPlacedEnemy (vtable 0x001CF220, second vtable 0x001CF214 at 0x44, 0x200
bytes), the base of at least one class in another object (CPlacedKigurumi,
CPlacedKigurumi), with the sound callback that its factory stores in the owner.
*/

#ifndef CPLACEDENEMY_HPP
#define CPLACEDENEMY_HPP

#include "CSquadEnemy.hpp" // g_missionPlayer, g_missionGeometry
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

struct CPlacedEnemy;
typedef void (CPlacedEnemy::*PlacedEnemyState)();
extern PlacedEnemyState g_placedEnemyAnimationTable[17];   // the functions of the animations, indexed by animState
extern PlacedEnemyState g_placedEnemyStateTable[19];   // the state functions, indexed by state

struct CPlacedEnemy : CActBase, CMissionMember {
	// By g_placedEnemyAnimationTable
	enum {
		ANIMATION_STAND,
		ANIMATION_RAISE_GUN,
		ANIMATION_SHOOT,
		ANIMATION_SHOOT_TURNING,
		ANIMATION_LOWER_GUN,
		ANIMATION_GET_UP_FORWARD,
		ANIMATION_GET_UP_BACKWARD,
		ANIMATION_FLY_RIGHT,
		ANIMATION_LAND_RIGHT,
		ANIMATION_FLY_LEFT,
		ANIMATION_LAND_LEFT,
		ANIMATION_TAGGED,
		ANIMATION_HOLD_LAST_FRAME,
		ANIMATION_FALL_FORWARD,
		ANIMATION_FALL_FORWARD_LANDING,
		ANIMATION_FALL_BACKWARD,
		ANIMATION_FALL_BACKWARD_LANDING
	};

	// By g_placedEnemyStateTable
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_UNTIL_OUT_OF_VIEW,
		STATE_STAND,
		STATE_RAISE_GUN,
		STATE_SHOOT_AHEAD,
		STATE_SHOOT_AT_PLAYER,
		STATE_LOWER_GUN,
		STATE_LIE_FORWARD,
		STATE_GET_UP_FORWARD,
		STATE_LIE_BACKWARD,
		STATE_GET_UP_BACKWARD,
		STATE_FLY_RIGHT,
		STATE_LAND_RIGHT,
		STATE_FLY_LEFT,
		STATE_LAND_LEFT,
		STATE_TAGGED,
		STATE_START_FATAL_FALL,
		STATE_FATAL_FALL,
		STATE_VANISH
	};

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
	CLayeredModel *  model;          // 0x130
	CModel *  shadowModel;            // 0x134
	Motion **  animations;           // 0x138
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
	UINT                 tag;            // 0x1EC, in g_lpTagManager, -1 for none
	float                tagFraction;            // 0x1F0
	float                tagOffset;            // 0x1F4
	int                  gunSound;              // 0x1F8, a sound of the owner
	int                  secondGunSound;        // 0x1FC

	CPlacedEnemy(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags, PlacedEnemyRecord * record);
	virtual ~CPlacedEnemy();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
	virtual void PlaceAtStart();
	virtual void WaitUntilOutOfView();
	virtual void Stand();
	virtual void RaiseGun();
	virtual void ShootAhead();
	virtual void ShootAtPlayer();
	virtual void LowerGun();
	virtual void LieForward();
	virtual void GetUpForward();
	virtual void LieBackward();
	virtual void GetUpBackward();
	virtual void FlyRight();
	virtual void LandRight();
	virtual void FlyLeft();
	virtual void LandLeft();
	virtual void Tagged();
	virtual void StartFatalFall();
	virtual void FatalFall();
	virtual void Vanish();
	virtual void HandleContacts();
	virtual void PlayStand();
	virtual void PlayRaiseGun();
	virtual void PlayShoot();
	virtual void PlayShootTurning();
	virtual void PlayLowerGun();
	virtual void PlayGetUpForward();
	virtual void PlayGetUpBackward();
	virtual void PlayFlyRight();
	virtual void PlayLandRight();
	virtual void PlayFlyLeft();
	virtual void PlayLandLeft();
	virtual void PlayTagged();
	virtual void HoldLastFrame();
	virtual void PlayFallForward();
	virtual void PlayFallForwardLanding();
	virtual void PlayFallBackward();
	virtual void PlayFallBackwardLanding();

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

// The sound for an event of the owner (stored in it by MakePlacedEnemy)
int __cdecl PlayPlacedEnemySound(int event, D3DVECTOR * position);

// Makes the objects of a mission object
void __cdecl MakePlacedEnemy(CMissionObject * owner, PlacedEnemyRecords * record);

#endif

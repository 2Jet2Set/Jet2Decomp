/* JSRF Decompilation: JSRF/Actor/CPlacedEnemy.hpp
CPlacedEnemy (vtable 0x001CF220, that of CMissionMember 0x001CF214): an enemy that stands at its place and
shoots at the player. CPlacedKigurumi derives from it.
*/

#ifndef CPLACEDENEMY_HPP
#define CPLACEDENEMY_HPP

#include "CSquadEnemy.hpp" // g_missionPlayer, g_missionGeometry
#include "../Files/EnemyFile.hpp"
#include "Shot.hpp" // SpawnShot
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // TagData, g_lpTagManager
#include "../../MUSASHI/MMatrix.hpp"

// What the constructor reads of the record of the mission object
struct PlacedEnemyRecord {
	D3DVECTOR  position;   // 0x00
	Angles angles;     // 0x0C
	UINT       unused_0x18;   // 0x18
};
struct PlacedEnemyRecords {
	DWORD                unused_0x00[3];
	UINT                 count;     // 0x0C
	PlacedEnemyRecord * records;   // 0x10
};

// The numbers, a record like the walk parameters of CKeikan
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
	float nearLimit;   // up to here the model shows fully, from fadeDistance to hideDistance it fades
	float fadeDistance;
	float hideDistance;
	float fallAccel;
	float fallLimit;
	float unused_0x44;
	int   unused_0x48;
	int   unused_0x4C;
	int   turnStep;   // towards the player, in a frame
	int   unused_0x54;
	int   hitFrames;   // of the states of the hit
};

// More numbers
struct PlacedEnemyDelays {
	int   unused_0x00;
	int   unused_0x04;
	float unused_0x08;
	int   unused_0x0C;
	int   shotInterval;    // between the shots
	int   unused_0x14;
	int   firstShotFrames;
	int   unused_0x1C;
	int   unused_0x20;
};

struct CPlacedEnemy;
typedef void (CPlacedEnemy::*PlacedEnemyState)();
extern PlacedEnemyState g_placedEnemyAnimationTable[17];   // by animState
extern PlacedEnemyState g_placedEnemyStateTable[19];   // by state

struct CPlacedEnemy : CActBase, CMissionMember {
	// Bits of flags, beside eMEMBERFLAG
	enum {
		FLAG_ON_OBJECT = 0x4000000 // which nothing reads
	};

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

	int                  state;          // 0xBC, STATE_*
	D3DVECTOR            step;       // 0xC0, of the last move
	D3DVECTOR            target;         // 0xCC, where the move ends
	int                  counter;        // 0xD8
	DWORD                unused_0xDC[3];
	D3DVECTOR            moveDirection;       // 0xE8
	int                  turnStartHeading;       // 0xF4, before the turn
	DWORD                unused_0xF8[3];
	float                fallStartY;      // 0x104, at the start of the fall
	int                  visibility;      // 0x108, eVISIBILITY
	UINT                 blinkCount;    // 0x10C
	float                blink;               // 0x110
	float                fadeLevel;      // 0x114
	PlacedEnemyConfig * config;         // 0x118
	PlacedEnemyDelays * delays;         // 0x11C
	D3DVECTOR            startPosition;      // 0x120
	int                  startHeading;      // 0x12C
	CLayeredModel *  model;          // 0x130
	CModel *  shadowModel;            // 0x134
	Motion **  animations;           // 0x138
	Motion *              animation;      // 0x13C
	Motion *       blendFrom;      // 0x140, blended with the animation
	Motion *              turnAnim;      // 0x144, animation of the turn
	Motion *               currentPose;      // 0x148
	Motion *       secondPose;      // 0x14C
	Motion *       savedPose;      // 0x150
	float                frame;          // 0x154
	float                blendFromFrame;      // 0x158
	float                turnPoseTime;      // 0x15C
	float                blendWeight;      // 0x160, of blendFrom
	DWORD                unused_0x164;
	int                  animState;      // 0x168
	int                  lastAnimState;      // 0x16C
	int                  animPhase;      // 0x170
	int                  useSecondPose;           // 0x174, secondPose is posed and currentPose follows it
	float                turnFrame;      // 0x178
	ColliderSphere *     collider;       // 0x17C
	ColliderSphere *     colliderTemplate;      // 0x180
	CollisionQuery       query;          // 0x184
	ColliderSphereQuery  sphereQuery;    // 0x1C8
	UINT                 tag;            // 0x1EC, in g_lpTagManager, -1 for none
	float                tagFraction;            // 0x1F0
	float                tagOffset;            // 0x1F4
	int                  gunSound;              // 0x1F8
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
	virtual void ReactToContacts();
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

// The sound for an event of the owner
int __cdecl PlayPlacedEnemySound(int event, D3DVECTOR * position);

// Makes the objects of a mission object
void __cdecl MakePlacedEnemy(CMissionObject * owner, PlacedEnemyRecords * record);

// Its body, tag and times
extern TagData g_placedEnemyTagData;
extern ColliderSphere g_placedEnemyCollider;
extern D3DVECTOR g_muzzlePlace;
extern PlacedEnemyConfig g_placedEnemyConfig;
extern PlacedEnemyDelays g_placedEnemyDelays;

#endif

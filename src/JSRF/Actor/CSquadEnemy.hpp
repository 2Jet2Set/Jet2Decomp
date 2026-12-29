/* JSRF Decompilation: JSRF/Actor/CSquadEnemy.hpp
Declarations for the object at 0x000C7240 (see CSquadEnemy.cpp): the
enemy-like mission objects of the stage. CSquadEnemy (vtable 0x001CE1C8, 77
slots) is the base of many classes in other objects (their vtables share
slots 0x000C9280 ... 0x000CBC80); it derives from CActBase and from
CMissionMember (the member of CMissionObject.hpp, vtable 0x001CE1B8), which
sits at offset 0x44 and holds the fields up to 0xBB. Offsets in the comments
of CSquadEnemy are from the start of the whole object.
*/

#ifndef CSQUADENEMY_HPP
#define CSQUADENEMY_HPP

#include "../Files/EnemyFile.hpp"
#include "../Mission/CPaintModel.hpp" // CPaintModel, CLayeredModel, CShadowModel
#include "../Mission/MissionMachine.hpp" // CSquadAttack
#include "../Mission/MissionObjectManager.hpp" // CMissionObject, g_missionPlayer, g_missionGeometry
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry, vProd, vNegate
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Stage/CSysTagManager.hpp" // CEffectManager, g_lpTagManager
#include "../Player/PlayerHelpers.hpp" // vVecProd, vDot, g_pointRegistry
#include "../Player/CPlayer.hpp" // CPlayer, ColliderSphere
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/MMath.hpp"

void FreeAnimation(void * ptr);
void __cdecl SpawnPickupPair(D3DVECTOR * position, D3DVECTOR * direction);
void __cdecl AddMapObject(int kind, D3DVECTOR * position);
struct Motion;
BOOL PoseTreeAtTime(ModelMesh * root, Motion * dst, int frame, Motion * src, float time);
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
void PoseTreeOverlaid(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB);
int rint(float x);
float __fastcall DistanceSquaredXZ(D3DVECTOR * from, D3DVECTOR * to);

struct CRouteWalker;

struct CSquadEnemy;
typedef void (CSquadEnemy::*SquadEnemyState)();

struct CSquadEnemy : CActBase, CMissionMember {
	// By g_keikanAnimationStateTable
	enum {
		ANIMATION_STAND,
		ANIMATION_WALK,
		ANIMATION_DIVE,
		ANIMATION_DIVE_LANDING,
		ANIMATION_LIE_AFTER_DIVE,
		ANIMATION_GET_UP_AFTER_DIVE,
		ANIMATION_IDLE,
		ANIMATION_NOTICE,
		ANIMATION_FLY_FORWARD_SOFT,
		ANIMATION_FLY_FORWARD_HARD,
		ANIMATION_LAND_FORWARD,
		ANIMATION_GET_UP_FORWARD,
		ANIMATION_FLY_BACKWARD_SOFT,
		ANIMATION_FLY_BACKWARD_HARD,
		ANIMATION_LAND_BACKWARD,
		ANIMATION_GET_UP_BACKWARD,
		ANIMATION_FLY_RIGHT,
		ANIMATION_LAND_RIGHT,
		ANIMATION_FLY_LEFT,
		ANIMATION_LAND_LEFT,
		ANIMATION_GRAB,
		ANIMATION_HOLD,
		ANIMATION_DROP_FORWARD,
		ANIMATION_DROP_BACKWARD,
		ANIMATION_TAGGED,
		ANIMATION_HOLD_LAST_FRAME,
		ANIMATION_FALL_FORWARD,
		ANIMATION_FALL_FORWARD_LANDING,
		ANIMATION_FALL_BACKWARD,
		ANIMATION_FALL_BACKWARD_LANDING
	};

	// By g_keikanStateTable
	enum {
		STATE_RESET,
		STATE_WAIT_FOR_PLAYER,
		STATE_WAIT_FOR_ANIM_END,
		STATE_KEEP_FORMATION,
		STATE_START_DIVE,
		STATE_AIRBORNE,
		STATE_LIE_AFTER_DIVE,
		STATE_GET_UP,
		STATE_RETURN_TO_PLACE,
		STATE_FLY_FORWARD_SOFT,
		STATE_FLY_FORWARD_HARD,
		STATE_LAND_FORWARD,
		STATE_LIE_FORWARD,
		STATE_GET_UP_FORWARD,
		STATE_FLY_BACKWARD_SOFT,
		STATE_FLY_BACKWARD_HARD,
		STATE_LAND_BACKWARD,
		STATE_LIE_BACKWARD,
		STATE_GET_UP_BACKWARD,
		STATE_FLY_RIGHT,
		STATE_LAND_RIGHT,
		STATE_FLY_LEFT,
		STATE_LAND_LEFT,
		STATE_CLING_TO_PLAYER,
		STATE_DROP_FORWARD,
		STATE_DROP_BACKWARD,
		STATE_TAGGED,
		STATE_START_FATAL_FALL,
		STATE_FATAL_FALL,
		STATE_VANISH
	};

	int           state;         // 0xBC, index of the state function
	int           unused_0xC0;      // 0xC0
	D3DVECTOR     motion;      // 0xC4
	D3DVECTOR     nextPosition;  // 0xD0
	D3DVECTOR     lastPosition;      // 0xDC
	float         verticalSpeed;      // 0xE8
	int           counter;       // 0xEC
	float         footFall[3];   // 0xF0, a fall speed for each of the feet (PlaceFeet)
	D3DVECTOR     contactNormal;      // 0xFC
	D3DVECTOR     feet[3];       // 0x108
	D3DVECTOR     direction;     // 0x12C
	float         draggedDistance; // 0x138
	int           slot;          // 0x13C, index of the player's hold, -1 for none
	int           jumpsLeft;             // 0x140
	int           typeFlags;     // 0x144
	int           prevHeading;     // 0x148
	float         arriveDistance;     // 0x14C, a distance (WalkToPlace)
	int           turnSpeed;     // 0x150
	int           turnTimer;     // 0x154
	D3DVECTOR     turnStart;     // 0x158, the position when the turn of WalkToPlace was last chosen
	int           turnSide;     // 0x164, toggled by WalkToPlace
	int           stillFrames;     // 0x168
	float         fallStartY;     // 0x16C
	int           visibility;     // 0x170
	int           blinkCount;     // 0x174
	float         blink;    // 0x178
	float         fadeLevel;    // 0x17C
	int           barricadeHits;  // 0x180
	CLayeredModel * model;   // 0x184
	CModel * shadowModel;      // 0x188
	Motion **  animations;        // 0x18C
	Motion *       animation;     // 0x190
	Motion *       blendAnimation;     // 0x194
	Motion *       overlay;     // 0x198
	Motion *       pose1;     // 0x19C
	Motion *        pose2;     // 0x1A0
	Motion *        blendPose;     // 0x1A4
	float         frame;         // 0x1A8
	float         blendFrame;     // 0x1AC
	float         overlayFrame;     // 0x1B0
	float         blendWeight;     // 0x1B4
	float         blendLeft;     // 0x1B8
	int           animation_state; // 0x1BC
	int           lastAnimationState;     // 0x1C0
	int           animationPhase;     // 0x1C4
	int           usePose2;     // 0x1C8
	float         secondFrame;     // 0x1CC
	float         walkBlend;    // 0x1D0
	ColliderSphere * colliderTemplate;  // 0x1D4, the template of the collider
	D3DVECTOR4    sweepFrom;     // 0x1D8, a sphere: centre and radius
	D3DVECTOR4    sweepTo;     // 0x1E8, a sphere: centre and radius
	CollisionQuery queries[6];   // 0x1F8, 0x44 bytes each
	ColliderSphereQuery bodyQuery;   // 0x390, the body sphere of the object
	CRouteWalker * walker;   // 0x3B4, the walk of the squad
	UINT          tag;           // 0x3B8, in g_lpTagManager, -1 for none
	float         tagFraction;           // 0x3BC
	float         tagOffset;           // 0x3C0
	SquadEnemyState * states; // 0x3C4
	SquadEnemyState * animationStates; // 0x3C8, by animation_state

	CSquadEnemy(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual void RemoveFromOwner();
	virtual ~CSquadEnemy();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
	virtual void Reset();
	virtual void WaitForPlayer();
	virtual void WaitForAnimEnd();
	virtual void KeepFormation();
	virtual void StartDive();
	virtual void Airborne();
	virtual void LieAfterDive();
	virtual void GetUp();
	virtual void ReturnToPlace();
	virtual void FlyForwardSoft();
	virtual void FlyForwardHard();
	virtual void LandForward();
	virtual void LieForward();
	virtual void GetUpForward();
	virtual void FlyBackwardSoft();
	virtual void FlyBackwardHard();
	virtual void LandBackward();
	virtual void LieBackward();
	virtual void GetUpBackward();
	virtual void FlyRight();
	virtual void LandRight();
	virtual void FlyLeft();
	virtual void LandLeft();
	virtual void ClingToPlayer();
	virtual void DropForward();
	virtual void DropBackward();
	virtual void Tagged();
	virtual void StartFatalFall();
	virtual void FatalFall();
	virtual void Vanish();
	virtual void HandleContacts();
	virtual void PlayStand();
	virtual void PlayWalk();
	virtual void PlayDive();
	virtual void PlayDiveLanding();
	virtual void PlayLieAfterDive();
	virtual void PlayGetUpAfterDive();
	virtual void PlayIdle();
	virtual void PlayNotice();
	virtual void PlayFlyForwardSoft();
	virtual void PlayFlyForwardHard();
	virtual void PlayLandForward();
	virtual void PlayGetUpForward();
	virtual void PlayFlyBackwardSoft();
	virtual void PlayFlyBackwardHard();
	virtual void PlayLandBackward();
	virtual void PlayGetUpBackward();
	virtual void PlayFlyRight();
	virtual void PlayLandRight();
	virtual void PlayFlyLeft();
	virtual void PlayLandLeft();
	virtual void PlayGrab();
	virtual void PlayHold();
	virtual void PlayDropForward();
	virtual void PlayDropBackward();
	virtual void PlayTagged();
	virtual void HoldLastFrame();
	virtual void PlayFallForward();
	virtual void PlayFallForwardLanding();
	virtual void PlayFallBackward();
	virtual void PlayFallBackwardLanding();

	// Not virtual: the functions that the states and the slots call
	void  BounceForward();
	void  BounceBackward();
	void  BounceRight();
	void  BounceLeft();
	BOOL  TryGrabPlayer();
	void  AdvanceNextPosition();
	void  BounceOffBarricade();
	void  UpdateCollisionQueries();
	void  ResolveSweptSphere();
	void  AddSweepQuery();
	float MoveForward();
	void  FaceTarget();
	void  ApproachSpeed(float targetSpeed);
	void  PushAwayFromContacts(CollisionQuery * query, D3DVECTOR4 * sphere);
	void  StopAtSweepContact(CollisionQuery * query, D3DVECTOR4 * sphere);
	void  AimDive();
	void  MarkPlayerContact();
	float WalkToPlace();
	void  PlaceFeet();
	void  MoveToNextPosition();
	void  UpdateAnimation();
	void  PostAnimation();       // empty in this build
	BOOL  MustStayDown();        // FALSE in this build
};

#endif

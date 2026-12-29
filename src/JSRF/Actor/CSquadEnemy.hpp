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

// The model: a CModel with more fields
struct EnemyModel : CModel {
	float tagFraction;         // 0x74
	float secondTagFraction;   // 0x78
	float tagOffset;           // 0x7C
	float fourthTagFraction;   // 0x80
	DWORD unused_0x84;
	float tagOffsets[4];       // 0x88, the paint of the tags on the model
};

// The file entry of the animations: a table of animation pointers (the index
// is the offset divided by four; 0x3C holds the one that is played at rest)
struct AnimationTable {
	Motion * entries[0x28];
};

struct CRouteWalker;

struct CSquadEnemy;
typedef void (CSquadEnemy::*SquadEnemyState)();

struct CSquadEnemy : CActBase, CMissionMember {
	int           state;         // 0xBC, index of the state function
	int           unused_0xC0;      // 0xC0
	D3DVECTOR     motion;      // 0xC4
	D3DVECTOR     nextPosition;  // 0xD0
	D3DVECTOR     lastPosition;      // 0xDC
	float         verticalSpeed;      // 0xE8
	int           counter;       // 0xEC
	float         footFall[3];   // 0xF0, a fall speed for each of the vectors at 0x108 (PlaceFeet)
	D3DVECTOR     contactNormal;      // 0xFC
	D3DVECTOR     foot0;     // 0x108
	D3DVECTOR     foot1;     // 0x114
	D3DVECTOR     foot2;     // 0x120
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
	EnemyModel * model;   // 0x184
	EnemyModel * shadowModel;      // 0x188
	AnimationTable * file;        // 0x18C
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
	int           tag;           // 0x3B8, in g_lpTagManager, -1 for none
	float         tagFraction;           // 0x3BC
	float         tagOffset;           // 0x3C0
	SquadEnemyState * states; // 0x3C4
	SquadEnemyState * animationStates; // 0x3C8, by animation_state

	CSquadEnemy(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);  // 0x000C8680
	virtual void RemoveFromOwner();                                // 0x000C9EB0, slot 1 of the vtable at 0x44
	virtual ~CSquadEnemy();                                      // 0x000C7240, scalar deleting destructor 0x000C87B0
	virtual void Exec0Default();                                   // 0x000C9280
	virtual void Exec1Default();                                   // 0x000C7330
	virtual void DrawListDefault(unsigned phase);                // 0x000C74B0
	virtual void DrawListFreezeCam(unsigned phase);              // 0x000C7720
	virtual void DrawListUncoveredPause(unsigned phase);         // inline, folded into 0x000B3DE0
	virtual void Reset();                                // 0x000C7910
	virtual void WaitForPlayer();                              // folded into CArmed's, 0x000D47F0
	virtual void WaitForAnimEnd();                                // 0x000C7A70
	virtual void KeepFormation();                             // 0x000C7AB0
	virtual void StartDive();                               // 0x000C7B30
	virtual void Airborne();                                // 0x000C87D0
	virtual void LieAfterDive();                                      // 0x000C7B90
	virtual void GetUp();                                      // 0x000C7BB0
	virtual void ReturnToPlace();                                     // 0x000C7C70
	virtual void FlyForwardSoft();                                      // 0x000C8870
	virtual void FlyForwardHard();                                      // 0x000C88E0
	virtual void LandForward();                                      // 0x000C7CD0
	virtual void LieForward();                                        // 0x000C7CF0
	virtual void GetUpForward();                                        // 0x000C7D40
	virtual void FlyBackwardSoft();                                      // 0x000C8980
	virtual void FlyBackwardHard();                                      // 0x000C89F0
	virtual void LandBackward();                                      // 0x000C7DB0
	virtual void LieBackward();                                        // 0x000C7DD0
	virtual void GetUpBackward();                                        // 0x000C7E20
	virtual void FlyRight();                                      // 0x000C8A90
	virtual void LandRight();                                      // 0x000C7DB0
	virtual void FlyLeft();                                      // 0x000C8B30
	virtual void LandLeft();                                      // 0x000C7CD0
	virtual void ClingToPlayer();                             // 0x000C7E90
	virtual void DropForward();                                      // 0x000C8140
	virtual void DropBackward();                                      // 0x000C81C0
	virtual void Tagged();                                      // 0x000C8240
	virtual void StartFatalFall();                              // 0x000C8BD0
	virtual void FatalFall();                                     // 0x000C8C10
	virtual void Vanish();                                      // 0x000C8300
	virtual void HandleContacts();                                // 0x000C8F30
	virtual void PlayStand();                                  // 0x000CAD70
	virtual void PlayWalk();                                  // 0x000CAED0
	virtual void PlayDive();                                 // 0x000CB130
	virtual void PlayDiveLanding();                           // 0x000CB1A0
	virtual void PlayLieAfterDive();                          // 0x000CB200
	virtual void PlayGetUpAfterDive();                        // 0x000CB250
	virtual void PlayIdle();                                        // 0x000CB2A0
	virtual void PlayNotice();                               // 0x000CB360
	virtual void PlayFlyForwardSoft();                        // 0x000CB3B0
	virtual void PlayFlyForwardHard();                        // 0x000CB410
	virtual void PlayLandForward();                           // 0x000CB470
	virtual void PlayGetUpForward();                         // 0x000CB4D0
	virtual void PlayFlyBackwardSoft();                       // 0x000CB530
	virtual void PlayFlyBackwardHard();                       // 0x000CB590
	virtual void PlayLandBackward();                          // 0x000CB5F0
	virtual void PlayGetUpBackward();                        // 0x000CB650
	virtual void PlayFlyRight();                              // 0x000CB6B0
	virtual void PlayLandRight();                            // 0x000CB720
	virtual void PlayFlyLeft();                              // 0x000CB790
	virtual void PlayLandLeft();                             // 0x000CB800
	virtual void PlayGrab();                                       // 0x000CB870
	virtual void PlayHold();                                       // 0x000CB950
	virtual void PlayDropForward();                                     // 0x000CB9C0
	virtual void PlayDropBackward();                              // 0x000CBA30
	virtual void PlayTagged();                                      // 0x000CBAA0
	virtual void HoldLastFrame();                               // 0x000CBB30
	virtual void PlayFallForward();                          // 0x000CBB70
	virtual void PlayFallForwardLanding();                   // 0x000CBBD0
	virtual void PlayFallBackward();                           // 0x000CBC20
	virtual void PlayFallBackwardLanding();                  // 0x000CBC80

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
	void  PostAnimation();       // empty in this build, folded with CActBase's empty Exec
	BOOL  MustStayDown();        // FALSE in this build, folded with CPlayer::methodReturn0
};

#endif

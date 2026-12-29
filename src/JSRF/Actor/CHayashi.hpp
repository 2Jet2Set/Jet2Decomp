/* JSRF Decompilation: JSRF/Actor/CHayashi.hpp
Declarations for the object at 0x000DC9F0 (see CHayashi.cpp): the state
machine CHayashi (vtable 0x001CE7B8, 0x2DC bytes) of a mission object that
walks a list of points and bounces off the stage, derived from CRouteWalker,
and the helper object that its factory makes with it.
*/

#ifndef CHAYASHI_HPP
#define CHAYASHI_HPP

#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams, CMissionObject
#include "CSquadEnemy.hpp" // EnemyModel, AnimationTable, PoseTreeAtTime, AddMapObject
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CFallingStageObjects.hpp" // ColliderResult
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "ThrownPickup.hpp" // SpawnPickupPair
#include "Shot.hpp" // SpawnShot
#include "../Mission/MissionObjectManager.hpp" // MissionRecord
#include "../Player/PlayerHelpers.hpp" // vVecProd, vDot
#include "../Stage/CPointRegistry.hpp" // vNormalized
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

// What the machine reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_HAYASHI, 0, 0) returns
struct HayashiFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	AnimationTable *         animations;   // 0x18
};

// The object whose four states are at 0x000DF1F0-0x000DF2E0: a point that is
// shown by a scale (0 to 1) and follows the player's place. Its table is at
// 0x00217AA8 (entries 34 to 37 of g_hayashiStates) and its class is not known (no
// vtable or constructor is in this object); the name is its first state.
struct CPlayerPoint : CActBase {
	int       state;      // 0x44
	BYTE      pad_0x48[8];
	D3DVECTOR position;    // 0x50
	float     scale;      // 0x5C

	void FadeIn();
	void MoveToPlayer();
	void StayAtPlayer();
	void FadeOut();
};

struct CHayashi;
typedef void (CHayashi::*HayashiState)();

struct CHayashi : CRouteWalker {
	int                  shotsLeft;      // 0x108
	BYTE                 pad_0x10C[4];
	UINT                 count;         // 0x110, the points
	D3DVECTOR4 *         points;        // 0x114, 16 bytes each
	UINT                 index;         // 0x118, the point that the owner walks to
	int                  angle;         // 0x11C, the owner's turn at the start of the frame
	BYTE                 pad_0x120[4];
	D3DVECTOR            push;          // 0x124, the direction in which the stage pushed the object back
	BYTE                 pad_0x130[0x14];
	D3DVECTOR            previous;      // 0x144, the owner's place at the start of the frame
	D3DVECTOR4           viewSphere;        // 0x150, the model's place in view space
	int                  pickupSpawned;     // 0x160
	int                  visibility;    // 0x164, how visible the model is (GetVisibility)
	UINT                 blinkCount;        // 0x168
	float                blink;         // 0x16C
	float                fadeLevel;     // 0x170
	float                groundHeight;  // 0x174, the height at the last frame on the ground
	int                  effect;           // 0x178, -1
	UINT                 hits;          // 0x17C
	EnemyModel * * models;       // 0x180
	int                  index1;        // 0x184, the models that follow the first
	int                  index2;        // 0x188
	int                  index3;        // 0x18C
	AnimationTable *       file;          // 0x190
	Motion *              animation;     // 0x194
	Motion *               blend;         // 0x198, a second animation or pose to blend with, NULL for none
	Motion *              overlay;       // 0x19C, NULL for none
	Motion *               pose1;         // 0x1A0
	Motion *               pose2;         // 0x1A4
	Motion *               pose3;         // 0x1A8
	float                frame;         // 0x1AC, in the animation
	float                frameBlend;    // 0x1B0, in the blend
	float                frameOverlay;  // 0x1B4
	float                weightBlend;   // 0x1B8
	float                blendLeft;     // 0x1BC, how long the blend lasts
	int                  animationState;      // 0x1C0, the animation that the state plays
	int                  lastAnimation;     // 0x1C4
	int                  animPhase;     // 0x1C8
	float                walkFrame;     // 0x1CC, in the walk animation
	float                walkBlend;     // 0x1D0, how much of the second walk animation
	BYTE                 pad_0x1D4[0xCC];
	ColliderSphereQuery  sphereQuery;   // 0x2A0, the collider is at 0x2A8
	int                  tag;           // 0x2C4, -1 for none
	float                tagFraction;     // 0x2C8
	float                tagOffset;     // 0x2CC
	int                  point;         // 0x2D0, -1 for none
	int                  releasePoint;        // 0x2D4
	BYTE                 pad_0x2D8[4];

	CHayashi(CMissionObject * owner);          // 0x000DCBC0
	virtual ~CHayashi();                             // 0x000DCDD0, scalar deleting destructor 0x000DE030
	virtual void Update();                             // 0x000DE8A0
	virtual void LateUpdate();                                   // 0x000DCE90
	virtual void Draw(unsigned phase);             // 0x000DCFF0
	virtual void DrawFreezeCam(unsigned phase);               // 0x000DD370
	virtual void PlaceAtStart();                             // 0x000DD670
	virtual void WaitForPlayer();                           // 0x000DD7A0
	virtual void LocateInGraph();                             // 0x000DE9E0
	virtual void PatrolRoute();                             // 0x000DEBB0
	virtual void WalkToTarget();                              // 0x000DEC50
	virtual void ApproachTarget();                             // 0x000DECD0
	virtual void ChasePlayer();                             // 0x000DEE50
	virtual void EndChase();                             // 0x000DF070
	virtual void StartLeaving();                               // 0x000DD830
	virtual void Leave();                                   // 0x000DD8A0

	// States, by number in g_hayashiStates (the ones in this object's first part)
	void LandForward();
	void LieForward();
	void LandBackward();
	void LieBackward();
	void Tagged();
	void Vanish();
	void FlyForwardSoft();
	void FlyForwardHard();
	void FlyBackwardSoft();
	void FlyBackwardHard();
	void FlyRight();
	void FlyLeft();
	void StartFatalFall();
	void FatalFall();
	void PlayNothing() {}                              // the empty animation 2, folded into 0x00011C90
	void WaitAtPost();
	void ReturnToGraph();
	void AimAtPlayer();
	void StartRest();
	void Rest();
	void GetUpForward();
	void GetUpBackward();
	void PlayStand();
	void PlayWalk();
	void UpdateWalk();
	void PlayAim();
	void PlayShoot();
	void PlayLower();
	void PlayNotice();
	void PlayIdle();
	void PlayLookAround();
	void PlayFlyForwardSoft();
	void PlayFlyForwardHard();
	void PlayLandForward();
	void PlayGetUpForward();
	void PlayFlyBackwardSoft();
	void PlayFlyBackwardHard();
	void PlayLandBackward();
	void PlayGetUpBackward();
	void PlayFlyRight();
	void PlayLandRight();
	void PlayFlyLeft();
	void PlayLandLeft();
	void PlayKnockedBack();
	void PlayTagged();
	void HoldLastFrame();
	void PlayFallForward();
	void PlayFallForwardLanding();
	void PlayFallBackward();
	void PlayFallBackwardLanding();

	// Not virtual
	void BounceForward();
	void BounceBackward();
	void BounceRight();
	void BounceLeft();
	BOOL WalkToPoint();
	void QueueSphereQuery();
	void MoveAtSpeed();
	void BounceOffBarricade();
	void ReactToBodyHit();
	void UpdateAnimation();
	void slide();
};

// The state functions by state number (66 entries, 0x00217A20; the ones that
// are not in this object's first part are thunks of the base or functions of
// the part after 0x000DEB3F)
extern HayashiState g_hayashiStates[38];
extern HayashiState g_hayashiAnimations[28];

// The place in the model that a thrown object starts from (0x00217A10)
extern D3DVECTOR g_shotOffset;

// The helper object made with the machine (0x1C bytes, vtable 0x001CDDCC)

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayHayashiSound(int event, D3DVECTOR * origin);

// Makes the machine of a mission object
void __cdecl MakeHayashi(CMissionObject * owner, MissionRecord * record);

#endif

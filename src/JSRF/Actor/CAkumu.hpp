/* JSRF Decompilation: JSRF/Actor/CAkumu.hpp
Declarations for the object at 0x000CD8B0 (see CAkumu.cpp): the state
machine CAkumu (vtable 0x001CE3A0, 0x140 bytes) of a mission object that
is drawn from a model and tested against sphere colliders, derived from the
abstract base CMissionComponent. The offsets of the fields come from the states.
*/

#ifndef CAKUMU_HPP
#define CAKUMU_HPP

#include "CPointWalker.hpp"  // CMissionComponent through CRouteWalker.hpp, CMissionObject, g_missionPlayer
#include "../Stage/CSysTagManager.hpp"  // CEffectManager, g_lpTagManager
#include "../Effect/CLensFlare.hpp"  // CModel
#include "../Player/CPlayer.hpp"  // ColliderSphereQuery, CClothGrid, CPlayer
#include "../Stage/CFallingStageObjects.hpp"  // ColliderResult
#include "CSquadEnemy.hpp"  // AddMapObject, PoseTreeAtTime, FreeAnimation
#include "../Player/Motion.hpp"
#include "CExpandingBlast.hpp"  // MakeExpandingBlast, vNormalized, MakeHomingTrail through CHomingTrail.hpp
#include "../Stage/CPointRegistry.hpp"  // DistanceXZ
#include "../Event/Action.hpp"         // g_lpActMan
#include "../../MUSASHI/MMatrix.hpp"

// Makes an empty animation with the bones of anim
struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

// The callback of the mission object (slot 0xE8 of CMissionObject): returns -1
// for the kinds that it does not know
int __cdecl PlayAkumuSound(int kind, D3DVECTOR * position);

// The data that the states read: the constants of the tags and colliders
// (g_akumuTag, g_bodySphere, g_handSphere), the places on the model
// (g_headOffset, g_beamOffset, g_clothPoint2, g_clothPoint1) and, by the field
// at 0x40, the state, the timer and the animation to go to
extern TagData         g_akumuTag;
extern ColliderSphere  g_bodySphere;
extern ColliderSphere  g_handSphere;
extern D3DVECTOR       g_headOffset;
extern D3DVECTOR       g_beamOffset;
extern D3DVECTOR       g_clothPoint2;
extern D3DVECTOR       g_clothPoint1;
extern int             g_sequenceStates[5];
extern int             g_sequenceTimers[5];
extern int             g_sequenceAnimations[5];

struct CAkumu : CMissionComponent {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_NOTICED = 0x1000000, // the player, who is up at its height
		FLAG_THROWN  = 0x4000000, // by a boost, until it gets up
		FLAG_PAINTED = 0x8000000
	};

	// By g_akumuAnimationStates
	enum {
		ANIMATION_STAND,
		ANIMATION_WALK,
		ANIMATION_PUNCH,
		ANIMATION_START_TRAIL,
		ANIMATION_CHARGE_TRAIL,
		ANIMATION_FIRE_TRAIL,
		ANIMATION_END_TRAIL,
		ANIMATION_START_BLAST,
		ANIMATION_CHARGE_BLAST,
		ANIMATION_FIRE_BLAST,
		ANIMATION_REST,
		ANIMATION_GET_UP_BACKWARD,
		ANIMATION_GET_UP_FORWARD,
		ANIMATION_FLY_BACKWARD,
		ANIMATION_LAND_BACKWARD,
		ANIMATION_FLY_FORWARD,
		ANIMATION_LAND_FORWARD,
		ANIMATION_FLY_RIGHT,
		ANIMATION_LAND_RIGHT,
		ANIMATION_FLY_LEFT,
		ANIMATION_LAND_LEFT
	};

	// By g_akumuStates
	enum {
		STATE_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_RETURN_HOME,
		STATE_PAUSE,
		STATE_CHASE_PLAYER,
		STATE_WIND_UP_PUNCH,
		STATE_PUNCH,
		STATE_START_TRAIL,
		STATE_CHARGE_TRAIL,
		STATE_FIRE_TRAIL,
		STATE_END_TRAIL,
		STATE_START_BLAST,
		STATE_CHARGE_BLAST,
		STATE_FIRE_BLAST,
		STATE_REST,
		STATE_GET_UP_BACKWARD,
		STATE_GET_UP_FORWARD,
		STATE_FLY_BACKWARD,
		STATE_LAND_BACKWARD,
		STATE_LIE_FORWARD,
		STATE_FLY_FORWARD,
		STATE_LAND_FORWARD,
		STATE_LIE_BACKWARD,
		STATE_FLY_RIGHT,
		STATE_LAND_RIGHT,
		STATE_FLY_LEFT,
		STATE_LAND_LEFT,
		STATE_TAGGED,
		STATE_VANISH
	};

	D3DVECTOR           ownerPosition; // 0x30, taken from the owner every frame
	int                 angle;        // 0x3C, the same
	UINT                sequenceIndex;     // 0x40
	UINT                hits;         // 0x44
	int                 timer;        // 0x48
	D3DVECTOR           pushDirection;     // 0x4C
	CModel * *        models;         // 0x58, the model, then parts by animation from 4
	CModel *          face;                    // 0x5C, one of parts 4-7, chosen by the animation state
	CClothGrid *   cloth1;                 // 0x60
	CClothGrid *   cloth2;                 // 0x64
	Motion **      animations;   // 0x68
	Motion *             currentAnimation;     // 0x6C
	Motion *      blend;     // 0x70, a second animation to blend with, NULL for none
	Motion *      overlay;   // 0x74
	Motion *              pose1;     // 0x78
	Motion *      pose2;     // 0x7C
	float               frame;     // 0x80
	float               blendFrame;     // 0x84
	float               overlayFrame;     // 0x88
	float               blendWeight;     // 0x8C
	float               approachFrame;     // 0x90
	int                 animationState;     // 0x94, the state of the animation machine
	int                 previousAnimationState;     // 0x98
	int                 animationPhase;     // 0x9C, 0 starts the animation state, 1 plays it, 2 is done
	int                 usePose2;     // 0xA0
	ColliderSphereQuery body;         // 0xA4
	ColliderSphereQuery handL;        // 0xC8
	ColliderSphereQuery handR;        // 0xEC
	UINT                tag;          // 0x110
	float               tagFraction;          // 0x114
	float               tagOffset;          // 0x118
	int                 point;        // 0x11C
	DWORD               releasePoint; // 0x120
	int                 trailId;    // 0x124
	eACTID              blastId;      // 0x128
	int                 handEffectA;          // 0x12C
	int                 handEffectB;          // 0x130
	int                 headEffect;          // 0x134
	int                 soundHandle;    // 0x138
	UINT                tagStage;    // 0x13C

	CAkumu(CMissionObject * owner);
	virtual ~CAkumu();
	virtual void Update();
	virtual void LateUpdate();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);

	// States (g_akumuStates)
	void Start();
	void Punch();
	void FireBlast();
	void LieForward();
	void LieBackward();
	void LandForward();
	void LandBackward();
	void Tagged();
	void Vanish();
	void WaitForPlayer();
	void ReturnHome();
	void Pause();
	void ChasePlayer();
	void WindUpPunch();
	void StartTrail();
	void ChargeTrail();
	void FireTrail();
	void EndTrail();
	void StartBlast();
	void ChargeBlast();
	void Rest();
	void GetUpBackward();
	void GetUpForward();
	void FlyBackward();
	void FlyForward();
	void FlyRight();
	void FlyLeft();

	// Not states
	BOOL  ReactToBoostTouch();
	void  UpdateColliders();
	void  TurnToward(D3DVECTOR * target);
	float MoveTowardPoint(D3DVECTOR * target);
	void  StepWithFall();

	// The animation machine (AnimationMachine.cpp): PoseModel runs the animation
	// state by number and poses the model
	void PoseModel();
	void PlayStand();
	void PlayWalk();
	void PlayPunch();
	void PlayStartTrail();
	void PlayChargeTrail();
	void PlayFireTrail();
	void PlayEndTrail();
	void PlayStartBlast();
	void PlayChargeBlast();
	void PlayFireBlast();
	void PlayRest();
	void PlayGetUpBackward();
	void PlayGetUpForward();
	void PlayFlyBackward();
	void PlayLandBackward();
	void PlayFlyForward();
	void PlayLandForward();
	void PlayFlyRight();
	void PlayLandRight();
	void PlayFlyLeft();
	void PlayLandLeft();
};

typedef void (CAkumu::*AkumuState)();
extern AkumuState g_akumuStates[29];

// The factory that g_missionSpawnFuncs lists for this kind of mission object
void __cdecl MakeAkumu(CMissionObject * object, MissionRecord * record);

#endif

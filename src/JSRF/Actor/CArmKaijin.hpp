/* JSRF Decompilation: JSRF/Actor/CArmKaijin.hpp
CArmKaijin (vtable 0x001CE450): the component of an enemy that stands on floors, walls and ceilings and
travels along its extending arm.
*/

#ifndef CARMKAIJIN_HPP
#define CARMKAIJIN_HPP

#include "CRouteWalker.hpp" // CMissionComponent, CMissionObject, CMissionGeometry, vAddProd
#include "CPointWalker.hpp" // WalkPoint
#include "CSquadEnemy.hpp" // CModel, PoseTreeAtTime, PoseTreeBlend, g_missionPlayer, g_missionGeometry
#include "../Files/EnemyFile.hpp"
#include "../Player/CPlayer.hpp" // CPlayer
#include "../Stage/CFallingStageObjects.hpp" // ColliderResult
#include "../Event/Action.hpp"         // g_lpActMan
#include "../Player/PlayerCollision.hpp" // ObjectGrindPathNode
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);
float __fastcall DistanceXZ(float * from, float * to);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);

// The sound for an event of the owner
int __cdecl PlayArmKaijinSound(int event, D3DVECTOR * position);

// Makes the machine of a mission object
struct MissionRecord;
void __cdecl MakeArmKaijin(CMissionObject * object, MissionRecord * record);

// By g_armKaijinStates. RIGHT and LEFT are the sides that a hit throws it to.
enum {
	STATE_PLACE_AT_START, STATE_CHOOSE_NEXT_ARM, STATE_WAIT_FOR_TURN, STATE_START_ARM, STATE_EXTEND_ARM, STATE_FOLLOW_ARM,
	STATE_RETRACT_ARM, STATE_END_WAYPOINT_ARM, STATE_WALK_ARM, STATE_FALL, STATE_WAIT_FOR_MOTION_END,
	STATE_SWAP_ARMS, STATE_WAIT_FOR_FACING, STATE_START_ARM_AT_PLAYER, STATE_EXTEND_ARM_TO_PLAYER,
	STATE_HOLD_ARM, STATE_RETRACT_ARM_SLOWLY, STATE_RETRACT_CLOSED_ARM, STATE_END_PLAYER_ARM,
	STATE_GET_UP_LEFT, STATE_GET_UP_RIGHT, STATE_FLY_RIGHT, STATE_LIE_RIGHT, STATE_FLY_LEFT,
	STATE_LIE_LEFT, STATE_THROWN_UP, STATE_LIE_THROWN, STATE_FADE_OUT
};

// By g_motionStates
enum {
	MOTION_STAND, MOTION_RESTART_STAND, MOTION_BEFORE_ARM, MOTION_EXTEND_ARM, MOTION_ON_ARM,
	MOTION_ARM_END, MOTION_FALL, MOTION_LAND_ON_SURFACE, MOTION_START_SURFACE_LOOP, MOTION_BEFORE_ARM_AT_PLAYER,
	MOTION_EXTEND_ARM_TO_PLAYER, MOTION_HOLD_ARM, MOTION_RETRACT_ARM, MOTION_RETRACTED, MOTION_GET_UP_LEFT,
	MOTION_GET_UP_RIGHT, MOTION_FLY_RIGHT, MOTION_LAND_RIGHT, MOTION_FLY_LEFT, MOTION_LAND_LEFT,
	MOTION_THROWN_UP, MOTION_LAND_THROWN, MOTION_SPRAYED, MOTION_HOLD_LAST_FRAME
};

struct CArmKaijin : CMissionComponent {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_LIES     = 0x8000,    // and its tag can be painted
		FLAG_THROWN   = 0x1000000,
		FLAG_ARM_NEAR = 0x2000000, // what it reaches for: it holds where it hits
		FLAG_ARM_HIT  = 0x4000000,
		FLAG_ARM_OUT  = 0x8000000,
		FLAG_NOTICED  = 0x10000000 // the player
	};

	// What the arm ended on
	enum {
		SURFACE_FLOOR,
		SURFACE_WALL,
		SURFACE_CEILING
	};

	// What AddArmPoint returns
	enum {
		ARM_GROWS,
		ARM_NEAR,  // less than 30 from its target
		ARM_FULL,  // no room for another point
		ARM_CLOSED // it ran into itself or the owner
	};

	DWORD                 waypointCount;        // 0x30
	WalkPoint *           waypoints;            // 0x34
	int                   waypointIndex;        // 0x38, where the walk goes
	int                   waypointStep;         // 0x3C, +1 or -1: the way through the places
	D3DVECTOR             hitDirection;         // 0x40, away from what the body hit
	int                   angle;         // 0x4C
	D3DVECTOR             normal;        // 0x50
	D3DVECTOR4            boundSphere;          // 0x5C, of the model, for GetVisibility
	int                   pickupsSpawned;       // 0x6C
	int                   visibility;           // 0x70, eVISIBILITY
	UINT                  blinkCount;           // 0x74, once it is beaten
	float                 blink;                // 0x78, the scale of the model while it blinks
	float                 fadeLevel;                 // 0x7C, the scale that the blinking falls to
	int                   armBone;              // 0x80, the bone that the arm comes out of (0xE or 0x12)
	UINT                  stage;                // 0x84, 0: the next arm goes to a waypoint, 1 to 3: at the player
	int                   surface;              // 0x88, SURFACE_*
	int                   holdFrames;           // 0x8C, that the arm stays out
	D3DVECTOR             points[300];          // 0x90, of the arm, pointCount are in use
	D3DVECTOR             endDirection;         // 0xEA0, of the arm
	D3DVECTOR             startDirection;       // 0xEAC, of the arm
	int                   pointCount;         // 0xEB8
	int                   walkIndex;            // 0xEBC, the point of the arm that he stands at
	int                   walkEnd;              // 0xEC0, the point the walk along the arm ends at
	MGLROTATE             rotation;      // 0xEC4
	D3DVECTOR             hitPoint;             // 0xED4, where the end of the arm hit the stage
	float                 extendSpeed;       // 0xEE0, grows while the arm does
	int                   handles[4];    // 0xEE4
	CModel * *          models;          // 0xEF4
	CModel *            shadowModel;     // 0xEF8
	int                   layerIndex;       // 0xEFC, the model drawn with the first
	Motion * *             animations;    // 0xF00
	Motion *               animation;     // 0xF04
	Motion *               blend;         // 0xF08
	Motion *               overlay;       // 0xF0C
	Motion *                pose1;         // 0xF10
	Motion *                pose2;         // 0xF14
	void *                pose3;         // 0xF18
	float                 frame;         // 0xF1C
	float                 blendFrame;    // 0xF20
	float                 overlayFrame;  // 0xF24
	float                 blendWeight;   // 0xF28
	BYTE                  pad_0xF2C[4];
	int                   motion;        // 0xF30, MOTION_*
	int                   previous;      // 0xF34
	int                   phase;         // 0xF38, eANIMATIONPHASE
	int                   usePose2;        // 0xF3C
	CollisionQuery        query;         // 0xF40
	ColliderSphereQuery   body;          // 0xF84
	ColliderSphereQuery   feet;          // 0xFA8
	D3DVECTOR             bounds[2];     // 0xFCC
	int                   rail;                 // 0xFE4, from MakeRail
	UINT                  tag;           // 0xFE8
	float                 tagFraction;   // 0xFEC, how far the tag is painted
	float                 tagOffset;      // 0xFF0, of the tag's texture
	int                   pointId;              // 0xFF4, in g_pointRegistry
	int                   releasePoint;         // 0xFF8, asks the draw to release the point
	int                   handle;        // 0xFFC

	CArmKaijin(CMissionObject * owner);
	virtual ~CArmKaijin();
	virtual void Update();
	virtual void LateUpdate();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);

	void PlaceAtStart();
	void Fall();
	void WaitForMotionEnd();
	void SwapArms();
	void FadeOut();
	void QueryCollisions();
	void ResolveCollisions();
	BOOL TurnTo(D3DVECTOR * target, int step);
	BOOL TurnToward(D3DVECTOR * target, int step, int limit);
	BOOL IsArmClosed();
	void DrawArm();
	void CreateEffects();
	void DeleteEffects();
	void FollowArm();
	void ReactToBodyHit();
	int  AddArmPoint(D3DVECTOR * target, int unused);
	void ShortenArm(UINT count);

	// The states
	void ChooseNextArm();
	void WaitForTurn();
	void StartArm();
	void ExtendArm();
	void RetractArm();
	void EndWaypointArm();
	void WalkArm();
	void WaitForFacing();
	void StartArmAtPlayer();
	void ExtendArmToPlayer();
	void HoldArm();
	void RetractArmSlowly();
	void RetractClosedArm();
	void EndPlayerArm();
	void GetUpLeft();
	void GetUpRight();
	void FlyRight();
	void FlyLeft();
	void LieLeft();
	void ThrownUp();
	void LieRight();
	void UpdateAnimation();
	void UpdateFacingBlend();
	void LoopWithBlend();
	void StartStanding();
	void PlayExtendArm();
	void LoopOnArm();
	void PlayArmEnd();
	void PlayFall();
	void PlayLandOnSurface();
	void StartSurfaceLoop();
	void PlayBeforeArm();
	void PlayHoldArm();
	void PlayAfterRetract();
	void PlayGetUpLeft();
	void PlayGetUpRight();
	void PlayFlyRight();
	void PlayLandRight();
	void PlayFlyLeft();
	void PlayLandLeft();
	void PlayThrownUp();
	void PlayLandThrown();
	void PlayTagged();
	void HoldLastFrame();
};

#endif

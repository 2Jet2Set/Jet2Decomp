/* JSRF Decompilation: JSRF/Actor/CRouteWalker.hpp
CRouteWalker (vtable 0x001CE320): the machine that walks a mission object along its route and over the ground.
*/

#ifndef CROUTEWALKER_HPP
#define CROUTEWALKER_HPP

#include "../Mission/MissionMachine.hpp" // MissionStateParams, CMissionObject, MissionPlayerState, CMissionGeometry
#include "../Mission/MissionObjectManager.hpp" // g_graphSearch, g_missionPlayer, g_missionGeometry
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry, vAddProd
#include "CMissionObject.hpp" // CMissionObject, CMissionMember
#include "../Player/PlayerHelpers.hpp" // vDiff, vNorm, vAdd
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include "../../MUSASHI/MMatrix.hpp"

// What the movement states read of their parameters; each kind of squad has its own
struct RouteWalkerParams {
	int   waitFrames;   // 0x00, of the state that waits
	float walkSpeed;   // 0x04
	float chaseSpeed;   // 0x08
	float catchUpSpeed;       // 0x0C
	float accelStep;   // 0x10, of the speed, in a frame
	float decelStep;   // 0x14, of the speed, in a frame
	float seeDistance;   // 0x18, from here the player is seen
	float placeDistance;        // 0x1C
	float followDistance;         // 0x20
	float nearDistance;         // 0x24
	float arriveDistance;         // 0x28
	float leaveDistance;              // 0x2C
	float nearLimit;      // 0x30, up to here the model shows fully
	float fadeDistance;   // 0x34, from here it fades
	float goneDistance;   // 0x38, from here it is gone
	float fallStep;   // 0x3C
	float maxFallSpeed;   // 0x40
	float hopDistance;   // 0x44
	int   hopFrames;   // 0x48, also how far ahead the player's way is read
	int   turnStep;   // 0x4C, how fast it turns
	int   turnAccel;   // 0x50, how fast the turn grows
	int   idleFrames;         // 0x54
	int   stateFrames;   // 0x58
};

#include "MissionComponent.hpp"

// Layout: stand-in (the constructor 0x000CC620 comes out one pass late, as the first function to use a constructor
// the compiler writes does, and nothing it uses leaves code: an empty class between the base and the walk is the
// smallest thing that gives that; which class or member it really was is not known)
struct CRouteWalkerBase : CMissionComponent {
};

// A mission object's walk
struct CRouteWalker : CRouteWalkerBase {
	// By g_routeWalkerStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_LOCATE_IN_GRAPH,
		STATE_SLOW_AND_WAIT,
		STATE_PATROL_ROUTE,
		STATE_WALK_TO_TARGET,
		STATE_APPROACH_TARGET,
		STATE_CHASE_PLAYER = 9,
		STATE_END_CHASE,
		STATE_START_LEAVING,
		STATE_LEAVE,
		STATE_WAIT_IDLE = 14
	};

	RouteWalkerParams * params;      // 0x30
	D3DVECTOR        contactNormal;   // 0x34
	BYTE             pad_0x40[0x10];
	D3DVECTOR        heading;     // 0x50
	float            arriveLimit;          // 0x5C
	D3DVECTOR        lastGraphPosition; // 0x60
	int              handle;      // 0x6C, the sound, -1 for none
	CollisionQuery   floor;       // 0x70
	CollisionQuery   around;      // 0xB4
	D3DVECTOR        center;      // 0xF8
	float            radius;      // 0x104

	CRouteWalker();
	virtual ~CRouteWalker();
	virtual void Update();
	virtual void LateUpdate();
	virtual void PlaceAtStart();
	virtual void WaitForPlayer();
	virtual void LocateInGraph();
	virtual void SlowAndWait();
	virtual void PatrolRoute();
	virtual void WalkToTarget();
	virtual void ApproachTarget();
	virtual void ChasePlayer();
	virtual void EndChase();
	virtual void StartLeaving();
	virtual void Leave();
	virtual void WaitIdle();

	BOOL  WalkRoute();
	void  JoinChain();
	void  QueueCollisionQueries();
	void  PushAwayFromContacts();
	void  RaiseSpeedToLimit(float limit);
	BOOL  IsFacingPlayerDirection();
	float StepTowardTarget();
	void  AccelerateTowardTarget();
	void  PlaceOnFloor();
	void  stopSound();
};

typedef void (CRouteWalker::*RouteWalkerState)();
extern RouteWalkerState g_routeWalkerStates[16];


#endif

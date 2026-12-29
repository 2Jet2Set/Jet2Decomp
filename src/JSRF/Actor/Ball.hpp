/* JSRF Decompilation: JSRF/Actor/Ball.hpp
CBall (vtable 0x001CD0C0): a ball that falls, bounces off the stage and follows or homes on a player.
*/

#ifndef BALL_HPP
#define BALL_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include <xtl.h>

// Movement parameters of CBall, selected by state (the default is
// g_ballParams; the others are g_ballRiseParams and g_ballHighLaunchParams).
struct BallParams {
	float speed;        // 0x00, initial horizontal speed
	float speedY;       // 0x04, initial vertical speed (state 1 scales it by the distance to the player)
	float gravity;      // 0x08, subtracted from the vertical speed each frame
	int   turnLimit;    // 0x0C, largest turn per frame while homing (angle)
	float bounceFactor; // 0x10, factor applied to the speed after a bounce
};

// Global object that CBall notifies
#include "../Player/CCarriedBall.hpp"

struct CBall;
typedef void (CBall::*BallStateFunc)();

#include "CBall.hpp"

// Functions of the state tables: five entries each, indexed by state
extern BallStateFunc g_ballEnterStates[5];
extern BallStateFunc g_ballMoveStates[5];
extern BallStateFunc g_ballPlacedStates[5];
extern BallStateFunc g_ballResolveStates[5];

// Creates the object
void CreateBall(CActBase * parent, eACTID type);

#endif

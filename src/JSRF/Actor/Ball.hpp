/* JSRF Decompilation: JSRF/Actor/Ball.hpp
CBall (vtable 0x001CD0C0): a ball that falls, bounces off the stage and follows or homes on a player.
*/

#ifndef BALL_HPP
#define BALL_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include <xtl.h>

// The flight of a CBall, by its state: g_ballParams, g_ballRiseParams or g_ballHighLaunchParams
struct BallParams {
	float speed;        // 0x00, at the start, along the ground
	float speedY;       // 0x04, at the start, upwards; in STATE_HOMING times the distance to the player
	float gravity;      // 0x08, taken off the vertical speed each frame
	int   turnLimit;    // 0x0C, the largest of a frame while homing, an angle
	float bounceFactor; // 0x10, times the speed after a bounce
};

// The ball as the players carry it, which CBall tells where it is
#include "../Player/CCarriedBall.hpp"

struct CBall;
typedef void (CBall::*BallStateFunc)();

#include "CBall.hpp"

// By state
extern BallStateFunc g_ballEnterStates[5];
extern BallStateFunc g_ballMoveStates[5];
extern BallStateFunc g_ballPlacedStates[5];
extern BallStateFunc g_ballResolveStates[5];

void CreateBall(CActBase * parent, eACTID type);

#endif

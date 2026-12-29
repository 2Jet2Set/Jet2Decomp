/* JSRF Decompilation: JSRF/Player/PlayerCollision.hpp
What PlayerCollision.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERCOLLISION_HPP
#define PLAYERCOLLISION_HPP

#include "PlayerHelpers.hpp"
#include "../Actor/CProjectile.hpp" // ThrowProjectile (the projectiles)

// The methods in the tables of the player's states: by the way the walls pushed the player (ePLAYERPUSH), by
// the kind of a contact (with the side it came from and the speed of what hit the player), and by the result of
// a move. The contact methods that set invulnerableTimer last give no result and are cast into their tables
typedef void (CPlayer::*PlayerMethod)();
typedef int  (CPlayer::*PlayerContactMethod)(int side, float hitSpeed);
typedef void (CPlayer::*PlayerPushMethod)(int push);

// What rollVsItem chooses from
extern int g_vsItems[8];

// The parts of the player's sphere collider
extern UINT g_sphereColliderPartIds[];

#endif

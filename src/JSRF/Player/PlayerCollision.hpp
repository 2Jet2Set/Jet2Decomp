/* JSRF Decompilation: JSRF/Player/PlayerCollision.hpp
What PlayerCollision.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERCOLLISION_HPP
#define PLAYERCOLLISION_HPP

#include "PlayerHelpers.hpp"
#include "../Actor/CProjectile.hpp" // ThrowProjectile (the projectiles)

// The methods in the tables of the player's states: by where a contact pushed the player (DirectionClass), by
// the kind of a contact (with the side it came from and the speed of what hit the player), and by the result of
// a move. The contact methods that set invulnerableTimer last give no result and are cast into their tables
typedef void (CPlayer::*PlayerMethod)();
typedef int  (CPlayer::*PlayerContactMethod)(int side, float hitSpeed);
typedef void (CPlayer::*PlayerAngleMethod)(int angle);

// rollVsItem reads the weights of the items from it
void FillPauseSummary(struct MissionStats * out);
extern int g_vsItems[8];

// The window of the player
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode);
void __cdecl StartWindowCanAnimation(UINT ActID);

// The angle of (x, y)
int xyToAngle(float x, float y);

// The parts of the player's sphere collider
extern UINT g_sphereColliderPartIds[];

#endif

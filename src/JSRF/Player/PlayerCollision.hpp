/* JSRF Decompilation: JSRF/Player/PlayerCollision.hpp
Declarations for the second object of CPlayer methods (0x000870B0-0x0008E124).
The class itself is in JSRF/Player/CPlayer.hpp; the helpers shared with the
first object (PlayerHelpers) are declared in JSRF/PlayerHelpers.hpp.
*/

#ifndef PLAYERCOLLISION_HPP
#define PLAYERCOLLISION_HPP

#include "PlayerHelpers.hpp"
#include "../Actor/CProjectile.hpp" // ThrowProjectile (the projectiles)

// Methods called through the tables of the player's states: by the direction of the stick, by the kind of a contact
// (with the side it came from and the speed of what hit the player) and by the result of a move. The contact
// methods that set invulnerableTimer last give no result and are cast into their tables.
typedef void (CPlayer::*PlayerMethod)();
typedef int  (CPlayer::*PlayerContactMethod)(int side, float hitSpeed);
typedef void (CPlayer::*PlayerAngleMethod)(int angle);

// The vs. settings block of FillPauseSummary (MissionStats, 0x118 bytes) as
// rollVsItem reads it: item weights by level, for players with and without a camera
void FillPauseSummary(struct MissionStats * out);
extern int g_vsItems[8];

// Overlay helpers of the player camera (cdecl)
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode);
void __cdecl StartWindowCanAnimation(UINT ActID);

// Angle of the direction (x, y) (cdecl)
int xyToAngle(float x, float y);

// The plane through three points (cdecl: the callers clean the
// stack)
// A race line from two points, the other way round than MakeSegment (cdecl)

// The id bits of the parts of the player's sphere collider (g_sphereColliderPartIds)
extern UINT g_sphereColliderPartIds[];

#endif

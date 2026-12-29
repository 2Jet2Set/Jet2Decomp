/* JSRF Decompilation: JSRF/Player/PlayerGrind.hpp
What PlayerGrind.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERGRIND_HPP
#define PLAYERGRIND_HPP

#include "PlayerHits.hpp" // PlayerMethod and the other method types
#include "../Stage/CSysTagManager.hpp" // CSysTagManager
#include "AirborneState.hpp" // ComboList, g_comboLists, AIR
#include "../Event/PlayerCameraModes.hpp" // TurnAngle, fmin
#include "../../MUSASHI/MMath.hpp"

// Tables of CPlayer methods of UpdateGrindState: by the first kind of contact of
// FindPriorityContact, by the result of AdvanceGrind (the dispatchers DispatchGrindInAir
// to DispatchGrindOnWall), and the four tables those dispatchers read
extern PlayerContactMethod g_grindContactMethods[12];
extern PlayerAngleMethod   g_grindMoveResultMethods[4];
extern PlayerMethod        g_grindFallOffMethods[8];
extern PlayerMethod        g_grindLandMethods[8];
extern PlayerMethod        g_grindRunMethods[8];
extern PlayerMethod        g_grindWallrideMethods[8];

// The same for the halfpipe air state handler UpdateHalfpipeAirState (the
// dispatchers DispatchHalfpipeJumpInAir to DispatchHalfpipeJumpOnWall)
extern PlayerContactMethod g_halfpipeAirContactMethods[12];
extern PlayerAngleMethod   g_halfpipeAirMoveResultMethods[4];
extern PlayerMethod        g_halfpipeItemMethods[8];
extern PlayerMethod        g_halfpipeLandingMethods[8];
extern PlayerMethod        g_halfpipeGrindMethods[8];
extern PlayerMethod        g_halfpipeWallrideMethods[8];

int __cdecl ATan(float a, float b);

#endif

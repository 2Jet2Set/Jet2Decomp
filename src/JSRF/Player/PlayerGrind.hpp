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

// For UpdateGrindState: by ePLAYERCONTACT, by ePLAYERMOVE, and for each of those by DirectionClass
extern PlayerContactMethod g_grindContactMethods[12];
extern PlayerAngleMethod   g_grindMoveResultMethods[4];
extern PlayerMethod        g_grindFallOffMethods[8];
extern PlayerMethod        g_grindLandMethods[8];
extern PlayerMethod        g_grindRunMethods[8];
extern PlayerMethod        g_grindWallrideMethods[8];

// The same for UpdateHalfpipeAirState
extern PlayerContactMethod g_halfpipeAirContactMethods[12];
extern PlayerAngleMethod   g_halfpipeAirMoveResultMethods[4];
extern PlayerMethod        g_halfpipeItemMethods[8];
extern PlayerMethod        g_halfpipeLandingMethods[8];
extern PlayerMethod        g_halfpipeGrindMethods[8];
extern PlayerMethod        g_halfpipeWallrideMethods[8];

int __cdecl ATan(float a, float b);

#endif

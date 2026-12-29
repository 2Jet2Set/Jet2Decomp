/* JSRF Decompilation: JSRF/Player/AirborneState.hpp
What AirborneState.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef AIRBORNESTATE_HPP
#define AIRBORNESTATE_HPP

#include "PlayerCollision.hpp"
#include "PlayerMovement.hpp" // CAttachedEffect

#include "../../MUSASHI/CurveBase.hpp"

extern UINT          g_jumpFlags[10];  // eJUMPFLAG, by eJUMP
extern PlayerContactMethod g_airborneContactMethods[12]; // by ePLAYERCONTACT
extern PlayerPushMethod    g_airborneMoveResultMethods[4]; // by ePLAYERMOVE
extern PlayerMethod  g_airItemMethods[8]; // these four by ePLAYERPUSH
extern PlayerMethod  g_airLandingMethods[8];
extern PlayerMethod  g_airGrindMethods[8];
extern PlayerMethod  g_airWallrideMethods[8];
extern float         g_airTrickSpeedFactor;      // for the speed when an air trick starts
extern int           g_dialogueAnimations[10];  // by CPlayerInput::dialogueAnimation

// Animations of which one is picked at random
struct ComboList {
	int * values;
	UINT  count;
};
extern ComboList g_comboLists[5];
extern UINT g_comboListCount;

#endif

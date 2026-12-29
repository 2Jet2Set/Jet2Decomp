/* JSRF Decompilation: JSRF/Player/PlayerCombo.hpp
What PlayerCombo.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERCOMBO_HPP
#define PLAYERCOMBO_HPP

#include "PlayerCollision.hpp"
#include "PlayerMovement.hpp" // ShowWindowPopup

// Plays a remark of Professor K
void playProfKClip(UINT clipID, UINT character, UINT flagsLeft);

// Whether Professor K remarks on this: a bit of CMission::profKModeSettings
BOOL testProfKMode(UINT index, UINT mask);

// By the length of the combo, up to 8; the second is for tricks of the kind 3
extern int comboMultipliers[9][2];

// The names that ShowWindowPopup takes, by the values of CPlayer::popupTable
extern UINT g_trickNameIds[98];

#endif

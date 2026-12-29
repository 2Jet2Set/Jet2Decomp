/* JSRF Decompilation: JSRF/Player/PlayerMovement.hpp
What PlayerMovement.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERMOVEMENT_HPP
#define PLAYERMOVEMENT_HPP

#include "PlayerCollision.hpp"

#include "PlayerEffects.hpp" // CAttachedEffect
#include "../Files/CFlagList.hpp"
#include "../Graffiti/GraffitiSoulViews.hpp"
#include "../Menu/PauseMap.hpp"

void createMysteryTapeCollectView(DWORD dwTapeID);

extern D3DVECTOR g_bodyPoint6Offset;

#endif

/* JSRF Decompilation: JSRF/Player/PlayerMovement.hpp
What PlayerMovement.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERMOVEMENT_HPP
#define PLAYERMOVEMENT_HPP

#include "PlayerCollision.hpp"

#include "PlayerEffects.hpp" // CAttachedEffect

extern GraffitiSoulList g_graffitiSoulList;

void createMysteryTapeCollectView(DWORD dwTapeID);
void createGraffitiSoulCollectView(CActBase * lpParent, DWORD dwSoulID);
void ShowWindowPopup(UINT ActID, UINT type, int first, int second, int third);
void MakeWindowThrowOrFall(UINT ActID, int type, int modelKind, float throwAngle);
BOOL GiveActiveFlag(UINT controllerIndex, int team, UINT flagIndex);

extern D3DVECTOR g_bodyPoint6Offset;

#endif

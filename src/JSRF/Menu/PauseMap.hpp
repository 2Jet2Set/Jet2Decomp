/* JSRF Decompilation: JSRF/Menu/PauseMap.hpp
What PauseMap.cpp needs; the class is in CPauseMap.hpp. The map of a running mission is CMissionMap.
*/

#ifndef PAUSEMAP_HPP
#define PAUSEMAP_HPP

#include "../Hud/CCaption.hpp"   // CCaption, CModel, FileGet
#include "../Mission/MissionMap.hpp"   // CMissionMap and the map file it shares with this class
#include "../Stage/CSysTagManager.hpp"   // CSysTagManagerChild, g_lpTagManager
#include "CUncoveredPauseMenu.hpp"   // RacePathManager (LightStack, g_talkRegistry)
#include "../../MUSASHI/MMatrix.hpp"

#include "CPauseScreen.hpp"
#include "../SharedTables.hpp"


extern CCarriedBall g_CarriedBall;
extern struct GraffitiSoulList g_graffitiSoulList;
int __cdecl CurrentFlagPosition(D3DVECTOR * out);
DWORD __cdecl StageIndex(DWORD dwStageId);
int __cdecl ATan(float a, float b);

#include "CPauseMap.hpp"

#endif

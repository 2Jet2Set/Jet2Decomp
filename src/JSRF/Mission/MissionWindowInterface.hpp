/* JSRF Decompilation: JSRF/Mission/MissionWindowInterface.hpp
The functions that reach a CMissionWindow by its action id: one window for each player and one that they
share.
*/

#ifndef MISSIONWINDOWINTERFACE_HPP
#define MISSIONWINDOWINTERFACE_HPP

#include "CMissionWindow.hpp"   // CMissionWindow
#include "CMission.hpp"   // CMission, MissionStats, CmdArg

void __cdecl SetWindowPartFlags(UINT ActID, UINT mask, int on);
void __cdecl SetWindowParts(UINT ActID, UINT mask, int make);
void __cdecl SetWindowExitName(UINT ActID, UINT entry, D3DVECTOR * point, int on);
void __cdecl SetWindowFlagMarker(UINT ActID, D3DVECTOR * point, int on);
void __cdecl MakeWindowCounter(UINT ActID, int part, int count, int total, int unused);
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode);
void __cdecl ShowWindowPopup(UINT ActID, UINT type, int first, int second, int third);
void __cdecl ShowWindowClearScreen(UINT ActID, UINT clearType);
void __cdecl ShowWindowMenu(UINT ActID, int kind);
int  __cdecl IsWindowClearScreenGone(UINT ActID);
int  __cdecl WindowMenuSelection(UINT windowID);
void __cdecl UpdatePlayerWindowSprite(UINT playerId, UINT key, UINT operation);
void __cdecl UpdateWindowSprite(UINT ActID, UINT key, D3DVECTOR * point, UINT operation);
void __cdecl StartWindowCanAnimation(UINT ActID);
void __cdecl UseCanPowerUp(UINT ActID, int count);
void __cdecl MakeWindowThrowOrFall(UINT ActID, int type, int modelKind, float throwAngle);
void __cdecl SetWindowItemRoulette(UINT ActID, int stop);
BOOL __cdecl IsWindowItemRouletteDone(UINT ActID);

// The mission script commands that go through the windows and the overlays (CmdArg is in
// CMission.hpp; this unit declares its own copy, see the .cpp)
union CmdArg;
void ShowPlayerCountdown(CmdArg * args);
void __cdecl SetPlayerOverlay0(CmdArg * args, int flag);
void ScriptShowOverlay(CmdArg * lpArg);
void __cdecl SetScreenElement(CmdArg * args, int flag);

#endif

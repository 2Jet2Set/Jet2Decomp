/* JSRF Decompilation: JSRF/Hud/MessageWindowCalls.hpp
Declarations for the object at 0x000FEA80 (see MessageWindowCalls.cpp): the global
functions that find the mission manager's drawing children by id and call a
method of them.
*/

#ifndef MESSAGEWINDOWCALLS_HPP
#define MESSAGEWINDOWCALLS_HPP

#include "CMessageWindowManager.hpp" // CMessageWindowManager
#include "../Mission/MissionOverlay.hpp" // CMissionOverlay, eOVERLAY
#include "../Menu/MissionStartWindow.hpp"


// Calls CMessageWindowManager::ShowKindMessage on the action 0x1165
void ShowTextMessage(int kind, int iconCharacter, UINT charDelay, char * str, int canSkip);
void ShowMessageWithResponses(int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices);

// Call methods of the action 0x1163: SetObjects, SetObjectFlags, ShowOverlay and AddMapObject
void SetOverlayObjects(int kinds, DWORD unused, int make);
void SetOverlayObjectFlags(UINT kinds, int on);
void ShowOverlay(eOVERLAY Type, UINT unused1, UINT unused2, int unused3);
void MakeMissionStartWindow(int confirmFlags);
DWORD IsMissionStartWindowClosed();
void AddMapObject(int kind, D3DVECTOR * position);

#endif

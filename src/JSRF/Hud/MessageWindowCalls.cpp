/* JSRF Decompilation: JSRF/Hud/MessageWindowCalls.cpp
Object 0x000FEA80-0x000FEC5F: eight global functions that find one of the
mission manager's drawing children by its id (0x1165 or 0x1163) and call a
method of it.

*/

#include "MessageWindowCalls.hpp"

// Address: 0x000FEA80
// Status: matching
void ShowTextMessage(int kind, int iconCharacter, UINT charDelay, char * str, int canSkip) {
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		manager->ShowKindMessage(kind, iconCharacter, charDelay, str, canSkip, NULL);
	}
}

// Address: 0x000FEAC0
// Status: matching
void ShowMessageWithResponses(int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices) {
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		manager->ShowKindMessage(kind, iconCharacter, charDelay, str, canSkip, choices);
	}
}

// Address: 0x000FEB00
// Status: matching
void SetOverlayObjects(int kinds, DWORD unused, int make) {
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->SetObjects(kinds, unused, make);
	}
}

// Address: 0x000FEB30
// Status: matching
void SetOverlayObjectFlags(UINT kinds, int on) {
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->SetObjectFlags(kinds, on);
	}
}

// Address: 0x000FEB60
// Status: matching
void ShowOverlay(eOVERLAY Type, UINT unused1, UINT unused2, int unused3) {
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->ShowOverlay(Type, unused1, unused2, unused3);
	}
}

// Address: 0x000FEB90
// Status: matching
// Makes the action 0x1168 (the mission start window) as a child of the drawing child
// 0x1163 and covers the pause for the next frame.
void MakeMissionStartWindow(int confirmFlags) {
	CActBase * manager = g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		g_lpActMan->setCoveredPauseNextFrame(TRUE);
		new CMissionStartWindow(manager, eACTID_MISSIONSTARTWINDOW, eACTFLAG_SORTED2, confirmFlags, 0);
	}
}

// Address: 0x000FEC10
// Status: matching
DWORD IsMissionStartWindowClosed() {
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		return manager->missionStartWindowClosed;
	}
	return 0;
}

// Address: 0x000FEC30
// Status: matching
void AddMapObject(int kind, D3DVECTOR * position) {
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->AddMapObject(kind, position);
	}
}

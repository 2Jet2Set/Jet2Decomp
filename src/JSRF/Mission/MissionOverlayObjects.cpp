/* JSRF Decompilation: JSRF/Mission/MissionOverlayObjects.cpp
The methods of CMissionOverlay that make and delete the clocks and the rows of markers.
*/

#include "MissionOverlay.hpp"
#include "MissionClock.hpp"
#include "../Hud/CPlayerBadges.hpp"
#include "CLapMarkers.hpp"
#include "CRaceMarkers.hpp"

// Address: 0x000FF390
// Status: matching
// Makes or deletes the objects of the kinds given; the three rows of markers share children[4]. The second
// argument is not read. eOVERLAYOBJECT_WINDOWS, only for deleting, clears the windows.
void CMissionOverlay::SetObjects(int kinds, DWORD unused, int make) {
	if (make != 0) {
		if ((kinds & eOVERLAYOBJECT_CLOCK) && this->children[0] == eACTID_ACTSEQUENCE) {
			this->children[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CMissionClock(this, this->children[0], eACTFLAG_SORTED2, 0, CMissionClock::KIND_COUNTDOWN, 0, this->m_ActID, 0);
		}
		if ((kinds & eOVERLAYOBJECT_BLUECLOCK) && this->children[1] == eACTID_ACTSEQUENCE) {
			this->children[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CMissionClock(this, this->children[1], eACTFLAG_SORTED2, 0, CMissionClock::KIND_BLUE, 0, this->m_ActID, 0);
		}
		if (kinds & eOVERLAYOBJECT_BADGES) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBadges(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if (kinds & eOVERLAYOBJECT_LAPMARKERS) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CLapMarkers(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if (kinds & eOVERLAYOBJECT_RACEMARKERS) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CRaceMarkers(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if ((kinds & eOVERLAYOBJECT_BALLMARKER) && this->children[3] == eACTID_ACTSEQUENCE) {
			this->children[3] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CBallMarker(g_lpActMan->GetAction(eACTID_MISSION), this->children[3], eACTFLAG_OPAQUE1);
		}
		if (kinds & eOVERLAYOBJECT_PAUSECITY) {
			SetPauseMenuFlag(ePAUSEMENU_CITY, 1);
		}
		if (kinds & eOVERLAYOBJECT_PAUSEMISSION) {
			SetPauseMenuFlag(ePAUSEMENU_MISSION, 1);
		}
		if (kinds & eOVERLAYOBJECT_PAUSEUNCOVERED) {
			SetPauseMenuFlag(ePAUSEMENU_UNCOVERED, 1);
		}
	} else {
		if ((kinds & eOVERLAYOBJECT_CLOCK) && this->children[0] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[0]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[0]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[0] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & eOVERLAYOBJECT_BLUECLOCK) && this->children[1] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[1]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[1]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[1] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & (eOVERLAYOBJECT_BADGES | eOVERLAYOBJECT_LAPMARKERS | eOVERLAYOBJECT_RACEMARKERS)) && this->children[4] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[4]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[4]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[4] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & eOVERLAYOBJECT_BALLMARKER) && this->children[3] != eACTID_ACTSEQUENCE) {
			// a defect: GetGlobal where GetAction is meant; it reads past the action manager, and a 0 there
			// keeps the marker
			if (g_lpActMan->GetGlobal((eGLOBAL)this->children[3]) != 0) {
				CActBase * action = g_lpActMan->GetAction(this->children[3]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[3] = eACTID_ACTSEQUENCE;
		}
		if (kinds & eOVERLAYOBJECT_PAUSECITY) {
			SetPauseMenuFlag(ePAUSEMENU_CITY, 0);
		}
		if (kinds & eOVERLAYOBJECT_PAUSEMISSION) {
			SetPauseMenuFlag(ePAUSEMENU_MISSION, 0);
		}
		if (kinds & eOVERLAYOBJECT_PAUSEUNCOVERED) {
			SetPauseMenuFlag(ePAUSEMENU_UNCOVERED, 0);
		}
		if (kinds & eOVERLAYOBJECT_WINDOWS) {
			ClearWindows();
		}
	}
}

// Address: 0x000FF820
// Status: matching
// Deletes every kind but the pad ones when there is one player or when every
// player confirmed.
void CMissionOverlay::ClearObjectsIfReady() {
	if (g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) <= 1) {
		this->SetObjects(eOVERLAYOBJECT_ALLBUTBALL, 0, 0);
	} else if (this->allConfirmed != 0) {
		this->SetObjects(eOVERLAYOBJECT_ALLBUTBALL, 0, 0);
	}
}

// Address: 0x000FF860
// Status: matching
// Turns the kinds on or off and makes or deletes their objects. Turning any on also allows cancelling, or
// forbids it if eOVERLAYOBJECT_CANCEL is not among them.
void CMissionOverlay::SetObjectFlags(UINT kinds, int on) {
	if (on != 0) {
		this->flags |= kinds;
		this->SetObjects(kinds & (eOVERLAYOBJECT_PAUSEMENUS | eOVERLAYOBJECT_CLOCKS), 0, 1);
		if (kinds & eOVERLAYOBJECT_CANCEL) {
			SetCancelAllowed(1);
		} else {
			SetCancelAllowed(0);
		}
	} else {
		this->flags &= ~kinds;
		this->SetObjects(kinds & eOVERLAYOBJECT_ALLBUTBALL, 0, 0);
	}
}

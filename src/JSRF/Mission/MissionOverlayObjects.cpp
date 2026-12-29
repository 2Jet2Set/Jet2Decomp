/* JSRF Decompilation: JSRF/Mission/MissionOverlayObjects.cpp
Object 0x000FF390-0x000FF8DF: three more methods of CMissionOverlay
(class in MissionOverlay.hpp) as their own object: SetObjects, which makes
and deletes the objects of the screen by kinds, and its two callers
ClearObjectsIfReady and SetObjectFlags.

*/

#include "MissionOverlay.hpp"
#include "MissionClock.hpp"
#include "../Hud/CPlayerBadges.hpp"
#include "CLapMarkers.hpp"
#include "CRaceMarkers.hpp"

// Address: 0x000FF390
// Status: matching
// Makes or deletes the objects of the kinds given: 0x80000000 and 0x40000000 the two CMissionClock, 0x6600000
// the CPlayerBadges, 0x1100000 the CLapMarkers and 0x880000 the CRaceMarkers (these three share children[4]),
// 2 the CBallMarker; 0x20000000, 0x10000000 and 0x8000000 set the pause menu flags 0, 2 and 3; 1 (only to
// delete) clears the windows. The second argument is not read.
void CMissionOverlay::SetObjects(int kinds, DWORD unused, int make) {
	if (make != 0) {
		if ((kinds & 0x80000000) && this->children[0] == eACTID_ACTSEQUENCE) {
			this->children[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CMissionClock(this, this->children[0], eACTFLAG_SORTED2, 0, 2, 0, this->m_ActID, 0);
		}
		if ((kinds & 0x40000000) && this->children[1] == eACTID_ACTSEQUENCE) {
			this->children[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CMissionClock(this, this->children[1], eACTFLAG_SORTED2, 0, 3, 0, this->m_ActID, 0);
		}
		if (kinds & 0x6600000) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBadges(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if (kinds & 0x1100000) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CLapMarkers(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if (kinds & 0x880000) {
			this->SetVersusGlobals();
			if (this->children[4] == eACTID_ACTSEQUENCE) {
				this->children[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CRaceMarkers(this, this->children[4], eACTFLAG_SORTED2, this->m_ActID);
			}
		}
		if ((kinds & 2) && this->children[3] == eACTID_ACTSEQUENCE) {
			this->children[3] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CBallMarker(g_lpActMan->GetAction(eACTID_MISSION), this->children[3], eACTFLAG_OPAQUE1);
		}
		if (kinds & 0x20000000) {
			SetPauseMenuFlag(0, 1);
		}
		if (kinds & 0x10000000) {
			SetPauseMenuFlag(2, 1);
		}
		if (kinds & 0x8000000) {
			SetPauseMenuFlag(3, 1);
		}
	} else {
		if ((kinds & 0x80000000) && this->children[0] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[0]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[0]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[0] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & 0x40000000) && this->children[1] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[1]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[1]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[1] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & 0x7F80000) && this->children[4] != eACTID_ACTSEQUENCE) {
			if (g_lpActMan->GetAction(this->children[4]) != NULL) {
				CActBase * action = g_lpActMan->GetAction(this->children[4]);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
			this->children[4] = eACTID_ACTSEQUENCE;
		}
		if ((kinds & 2) && this->children[3] != eACTID_ACTSEQUENCE) {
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
		if (kinds & 0x20000000) {
			SetPauseMenuFlag(0, 0);
		}
		if (kinds & 0x10000000) {
			SetPauseMenuFlag(2, 0);
		}
		if (kinds & 0x8000000) {
			SetPauseMenuFlag(3, 0);
		}
		if (kinds & 1) {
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
		this->SetObjects(0xFFF80001, 0, 0);
	} else if (this->allConfirmed != 0) {
		this->SetObjects(0xFFF80001, 0, 0);
	}
}

// Address: 0x000FF860
// Status: matching
// Turns the given kinds on (on not zero) or off in flags and makes or
// deletes the objects of those that SetObjects makes. Bit 18 tells
// SetCancelAllowed which way.
void CMissionOverlay::SetObjectFlags(UINT kinds, int on) {
	if (on != 0) {
		this->flags |= kinds;
		this->SetObjects(kinds & 0xF8000000, 0, 1);
		if (kinds & 0x40000) {
			SetCancelAllowed(1);
		} else {
			SetCancelAllowed(0);
		}
	} else {
		this->flags &= ~kinds;
		this->SetObjects(kinds & 0xFFF80001, 0, 0);
	}
}

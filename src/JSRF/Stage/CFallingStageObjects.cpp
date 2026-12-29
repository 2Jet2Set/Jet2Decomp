/* JSRF Decompilation: JSRF/Stage/CFallingStageObjects.cpp
Object 0x000A82D0-0x000A873F: CPlayerSlots. Its
scalar deleting destructor waits for the destructor, defined behind the
constructor, and ends the object.
*/

#include <string.h>
#include "CFallingStageObjects.hpp"
#include "../Menu/CUncoveredPauseMenu.hpp" // IsMissionLoaded

// Address: 0x000A82D0
// Status: matching
CPlayerSlots::CPlayerSlots(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags)
	: CActBase(lpParent, ActID, (eACTFLAG)Flags) {
	for (int i = 0; i < 32; i++) {
		memset(&this->arr[i], 0, sizeof(PlayerSetup));
		memset(&this->perPlayer[i], 0, sizeof(PlayerStart));
		memset(&this->perPlayer[i + 32], 0, sizeof(PlayerStart));
		this->arr[i].member = &this->perPlayer[i];
		this->stateIDs[i] = eACTID_NOTINDEXED;
	}
}

// Address: 0x000A8360
// Status: matching
CPlayerSlots::~CPlayerSlots() {
}

// Address: 0x000A8370
// Status: matching
// Starts the players whose globals hold a PlayerStart: fills the slot's PlayerSetup from the slot's other globals
// and hands it to the slot's CPlayerInput, which is made when there is none. Clears the start and the end
// position afterwards, so each is used once.
void CPlayerSlots::Exec0Default() {
	UINT controllerCount = 0;
	for (UINT i = 0; i < 32; i++) {
		PlayerStart * src = (PlayerStart *)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_PLAYERSTART_BASE + i));
		UINT charId = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_BASE + i));
		CPlayerInput * playerState = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(eACTID_PLAYERINPUT_MIN + i));
		if (src != NULL && (charId != (UINT)-1 || playerState != NULL)) {
			int ctrl = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CONTROLLER_BASE + i));
			if (src->state == ePLAYERINPUT_VICTORY) {
				this->perPlayer[i + 32] = *src;
				this->arr[i].member = &this->perPlayer[i + 32];
			} else {
				this->perPlayer[i] = *src;
				this->arr[i].member = &this->perPlayer[i];
			}
			this->arr[i].charId = charId;
			this->arr[i].unused_0x08 = 0;
			this->arr[i].controller = ctrl;
			this->arr[i].controllerIndex = i;
			this->arr[i].team = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CONTROLLER_BASE + 0x60 + i));
			this->arr[i].hasBackTag = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CONTROLLER_BASE + 0x80 + i));
			this->arr[i].willPlayVictoryDance = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CONTROLLER_BASE + 0x20 + i));
			if (ctrl != -1) {
				if (i < 4) {
					this->arr[i].screenIndex = controllerCount;
					controllerCount++;
				}
			} else {
				this->arr[i].screenIndex = 4;
			}
			if (playerState != NULL) {
				playerState->RestartFromSlot(&this->arr[i]);
			} else {
				this->stateIDs[i] = (eACTID)(eACTID_PLAYERINPUT_MIN + i);
				CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
				playerState = new CPlayerInput(mission, this->stateIDs[i], eFLAGLIST_MISSION, &this->arr[i]);
			}
			D3DVECTOR * target = (D3DVECTOR *)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_ENDPOS + i));
			if (target != NULL) {
				playerState->setAutoskate(target);
			}
		}
		g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_PLAYERSTART_BASE + i), 0);
		g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_ENDPOS + i), 0);
	}
	UINT players = g_lpActMan->GetGlobal(eGLOBAL_MISSIONMODE);
	if (players >= eMISSIONMODE_KEYRECORDER && players <= eMISSIONMODE_KEYRECORDERMISSION) {
		eACTID id = eACTID_PLAYERINPUT_MIN;
		for (UINT k = 0; k < 4; k++) {
			PlayerStart * src = (PlayerStart *)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_KEYRECORD_BASE + k));
			UINT charId = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_BASE + k));
			if (src != NULL && charId != (UINT)-1) {
				CActBase * mission;
				if (g_lpActMan->GetAction(id) == NULL && (mission = g_lpActMan->GetAction(eACTID_MISSION)) != NULL && IsMissionLoaded()) {
					this->perPlayer[k] = *src;
					this->arr[k].charId = charId;
					this->arr[k].unused_0x08 = 0;
					this->arr[k].controller = -1;
					this->arr[k].screenIndex = 4;
					this->stateIDs[k] = id;
					new CPlayerInput(mission, this->stateIDs[k], eFLAGLIST_MISSION, &this->arr[k]);
				}
			}
			id = (eACTID)(id + 1);
		}
	}
	UINT cameras = 0;
	for (int cam = eACTID_PLAYERCAMERA_MIN; cam <= eACTID_PLAYERCAMERA_MAX; cam++) {
		if (g_lpActMan->GetAction((eACTID)cam) != NULL) {
			cameras++;
		}
	}
	if (cameras <= 4) {
		g_lpActMan->SetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED, cameras);
	}
}

// Address: 0x000A8720
// Status: matching
// CPlayerSlots::`scalar_deleting_destructor', generated with the
// vtable by the constructor.

// Slot 4: not in this object's code; folded into the identical body at
// 0x000AECC0 (CActBase::callExec0Default)
inline void CPlayerSlots::Exec0Event() {
	this->Exec0Default();
}

/* JSRF Decompilation: JSRF/Mission/MissionWindowParts.cpp
The methods of CMissionWindow that make, close and delete its parts.
*/

#include "CMissionWindow.hpp"
#include "CTalkEvent.hpp"   // PlayerCamera
#include "../Menu/CClearScreen.hpp"   // CClearScreen, CMissionOverlay
#include "../Menu/CMissionEndMenu.hpp"   // CMissionEndMenu
#include "../Hud/CTargetMarker.hpp"   // CTargetMarker, CPlayerBubble
#include "../Menu/CItemPicture.hpp"   // CItemPicture
#include "../Hud/CDirectionArrow.hpp"   // CDirectionArrow
#include "../Hud/TrickName.hpp"   // CTrickName
#include "../Hud/TrickCounter.hpp"   // CTrickCounter
#include "../Hud/SoulNumber.hpp"   // CSoulNumber
#include "../Stage/CFlyingModel.hpp"   // CFlyingModel
#include "../Hud/CNumberPair.hpp"   // CNumberPair
#include "../Hud/CTagStaminaGauge.hpp"   // CTagStaminaGauge
#include "../Hud/CStaminaGauge.hpp"   // CStaminaGauge
#include "../Hud/CRacePlace.hpp"   // CRacePlace
#include "../Hud/CLapCounter.hpp"   // CLapCounter
#include "../Hud/CScoreCounter.hpp"   // CScoreCounter
#include "../Hud/SpeedGauge.hpp"   // CSpeedGauge
#include "../Hud/CCanCounter.hpp"   // CCanCounter
#include "Countdown.hpp"   // CCountdown
#include "MissionWindowInterface.hpp"   // SetWindowFlagMarker


// Deletes the part with the id in the slot, when the id is set and the part still exists (the id
// stays).
// Quality: stand-in (forced inline; plain inline does not give the bytes)
__forceinline void SetDeletePart(eACTID * slot) {
	if (*slot != eACTID_NOTINDEXED) {
		if (g_lpActMan->GetAction(*slot) != NULL) {
			CActBase * part = g_lpActMan->GetAction(*slot);
			if (part != NULL) {
				part->SetDelete(part);
				part->SetDeleteChild(part->m_lpChild);
			}
		}
	}
}

// Deletes the part and forgets the id.
// Quality: stand-in (forced inline; plain inline does not give the bytes)
__forceinline void DeletePart(eACTID * slot) {
	if (*slot != eACTID_NOTINDEXED) {
		SetDeletePart(slot);
		*slot = eACTID_NOTINDEXED;
	}
}
inline void ClosePart(CMissionWindow * window, int index, int how) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(window->parts[index]);
	if (part != NULL) {
		part->SetState(how);
		if ((UINT)how >= 6 && (UINT)how <= 7) {
			window->parts[index] = eACTID_NOTINDEXED;
		}
	}
}
inline void SetPartMask(CMissionWindow * window, UINT index, UINT mask, BOOL on) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(window->parts[index]);
	if (part != NULL) {
		part->SetFlagBits(mask, on);
	}
}

// Address: 0x00108840
// Status: matching
// While an exit's sign is shown, the caption of part 8 fades out.
void CMissionWindow::Exec0Default() {
	if (this->windowFlags & WINDOW_EXIT_SHOWN) {
		CCaption * part = (CCaption *)g_lpActMan->GetAction(this->parts[8]);
		if (part != NULL) {
			part->SetFlagBits(CCaption::DRAW_FADES_OUT, 1);
		}
	}
}

// Address: 0x00108870
// Status: matching
// Makes (enabled set) or deletes the parts named by the bits of mask. The caption of part 8 is made only while
// its bit is also in partFlags.
void CMissionWindow::SetParts(UINT mask, int enabled) {
	if (enabled != 0) {
		if ((mask & eWINDOWPART_SPEED) != 0 && this->parts[0] == eACTID_NOTINDEXED) {
			this->parts[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CSpeedGauge(this, this->parts[0], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_STAMINA) != 0 && this->parts[1] == eACTID_NOTINDEXED) {
			this->parts[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CStaminaGauge(this, this->parts[1], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TAGSTAMINA) != 0 && this->parts[2] == eACTID_NOTINDEXED) {
			this->parts[2] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CTagStaminaGauge(this, this->parts[2], eACTFLAG_SORTED2);
		}
		if ((mask & eWINDOWPART_CANS) != 0 && this->parts[4] == eACTID_NOTINDEXED) {
			this->parts[4] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCanCounter(this, this->parts[4], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TAGSIZE) != 0) {
			if (this->parts[5] == eACTID_NOTINDEXED) {
				this->parts[5] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[5], eACTFLAG_SORTED2, this->m_ActID, 0);
			}
			this->playerBubbleFlags |= BUBBLE_TAGSIZE;
		}
		if ((mask & eWINDOWPART_SCORE) != 0 && this->parts[6] == eACTID_NOTINDEXED) {
			this->parts[6] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CScoreCounter(this, this->parts[6], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_DISC) != 0 && this->parts[7] == eACTID_NOTINDEXED) {
			this->parts[7] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCaption(this, this->parts[7], eACTFLAG_SORTED2, eCAPTION_DISC, NULL, eCAPTIONFLAG_PULSES | eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFWINDOW, 0xFFFFFFFF);
		}
		if ((mask & eWINDOWPART_WRONGWAY) != 0 && (this->partFlags & eWINDOWPART_WRONGWAY) != 0 && this->parts[8] == eACTID_NOTINDEXED) {
			this->parts[8] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCaption(this, this->parts[8], eACTFLAG_SORTED2, eCAPTION_BAR, NULL, eCAPTIONFLAG_PULSES | eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFWINDOW, 0xFFFFFFFF);
		}
		if ((mask & eWINDOWPART_RACEPLACE) != 0 && this->parts[10] == eACTID_NOTINDEXED) {
			this->parts[10] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CRacePlace(this, this->parts[10], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_LAPS) != 0 && this->parts[11] == eACTID_NOTINDEXED) {
			this->parts[11] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CLapCounter(this, this->parts[11], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TALK) != 0) {
			if (this->parts[13] == eACTID_NOTINDEXED) {
				this->parts[13] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[13], eACTFLAG_SORTED2, this->m_ActID, 1);
			}
			this->playerBubbleFlags |= BUBBLE_TALK;
		}
		if ((mask & eWINDOWPART_STARTBUTTON) != 0) {
			if (this->parts[14] == eACTID_NOTINDEXED) {
				this->parts[14] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[14], eACTFLAG_SORTED2, this->m_ActID, 2);
			}
			this->playerBubbleFlags |= BUBBLE_START;
		}
		if ((mask & eWINDOWPART_FLAGMARKER) != 0) {
			SetWindowFlagMarker(this->m_ActID, NULL, 1);
		}
		if ((mask & eWINDOWPART_ITEM) != 0 && this->parts[3] == eACTID_NOTINDEXED) {
			this->parts[3] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CItemPicture(this, this->parts[3], eACTFLAG_SORTED2, this->m_ActID);
		}
	} else {
		if ((mask & eWINDOWPART_SPEED) != 0) {
			DeletePart(&this->parts[0]);
		}
		if ((mask & eWINDOWPART_STAMINA) != 0) {
			DeletePart(&this->parts[1]);
		}
		if ((mask & eWINDOWPART_TAGSTAMINA) != 0) {
			DeletePart(&this->parts[2]);
		}
		if ((mask & eWINDOWPART_ITEM) != 0) {
			DeletePart(&this->parts[3]);
		}
		if ((mask & eWINDOWPART_CANS) != 0) {
			DeletePart(&this->parts[4]);
		}
		// a defect: only the flag is cleared, the part stays
		if ((mask & eWINDOWPART_TAGSIZE) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_TAGSIZE;
		}
		if ((mask & eWINDOWPART_SCORE) != 0 && this->parts[6] != eACTID_NOTINDEXED) {
			// a defect: this deletes the race place, not the score counter
			if (g_lpActMan->GetAction(this->parts[10]) != NULL) {
				CActBase * part = g_lpActMan->GetAction(this->parts[10]);
				if (part != NULL) {
					part->SetDelete(part);
					part->SetDeleteChild(part->m_lpChild);
				}
			}
			this->parts[10] = eACTID_NOTINDEXED;
		}
		if ((mask & eWINDOWPART_DISC) != 0) {
			if (this->parts[7] != eACTID_NOTINDEXED) {
				ClosePart(this, 7, 6);
				this->parts[7] = eACTID_NOTINDEXED;
			}
			this->windowFlags &= ~WINDOW_EXIT_SHOWN;
			if (this->parts[8] != eACTID_NOTINDEXED) {
				SetPartMask(this, 8, CCaption::DRAW_FADES_OUT, FALSE);
				SetPartMask(this, 8, CCaption::DRAW_FADES_IN, TRUE);
			}
		}
		if ((mask & eWINDOWPART_WRONGWAY) != 0 && this->parts[8] != eACTID_NOTINDEXED) {
			ClosePart(this, 8, 6);
			this->parts[8] = eACTID_NOTINDEXED;
		}
		if ((mask & eWINDOWPART_RACEPLACE) != 0) {
			DeletePart(&this->parts[10]);
		}
		if ((mask & eWINDOWPART_LAPS) != 0) {
			DeletePart(&this->parts[11]);
		}
		if ((mask & eWINDOWPART_TALK) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_TALK;
		}
		if ((mask & eWINDOWPART_STARTBUTTON) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_START;
		}
		if ((mask & eWINDOWPART_EXITMARKER) != 0) {
			DeletePart(&this->parts[9]);
			this->windowFlags &= ~WINDOW_EXIT_SHOWN;
			if (this->parts[8] != eACTID_NOTINDEXED) {
				SetPartMask(this, 8, CCaption::DRAW_FADES_OUT, FALSE);
				SetPartMask(this, 8, CCaption::DRAW_FADES_IN, TRUE);
			}
		}
		if ((mask & eWINDOWPART_FLAGMARKER) != 0) {
			DeletePart(&this->parts[15]);
		}
	}
}

// Address: 0x001091D0
// Status: matching
// Closes the window: every part goes (SetParts), the messages of the manager (id 0x1163) are
// cleared, and the three parts that SetParts does not know (the counter, the counter of
// CNumberPair and the CCaption of the clear screen) are deleted by hand.
void CMissionWindow::CloseWindow() {
	this->partFlags = 0;
	SetParts(-1, 0);
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->ClearObjectsIfReady();
	}
	DeletePart(&this->parts[17]);
	DeletePart(&this->parts[12]);
	DeletePart(&this->parts[16]);
	this->windowFlags &= ~WINDOW_EXIT_SHOWN;
}

// Address: 0x00109300
// Status: matching
// Shows the clear screen of the kind (1-21) and closes the old one and the menu; does nothing if it is shown
// already. The kinds 16 and 17 belong to the overlay and close the other windows too.
void CMissionWindow::ShowClearScreen(UINT clearType) {
	CActBase * parent = this;
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (this->parts[18] != eACTID_NOTINDEXED) {
		if (this->shownKind == clearType) {
			return;
		}
		CActBase * clear = g_lpActMan->GetAction(this->parts[18]);
		if (clear != NULL) {
			((CClearScreen *)clear)->Close();
		}
	}
	if (this->parts[19] != eACTID_NOTINDEXED) {
		CMissionEndMenu * menu = (CMissionEndMenu *)g_lpActMan->GetAction(this->parts[19]);
		if (menu != NULL) {
			menu->CloseFromOwner();
		}
		if (clearType >= 16 && clearType <= 17) {
			this->windowFlags |= WINDOW_MENU_CLOSED;
			this->parts[19] = eACTID_NOTINDEXED;
		}
	}
	CloseWindow();
	manager->CloseClearScreen(0);
	this->windowFlags &= ~WINDOW_CLEAR_SCREEN_GONE;
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART18_MIN, eACTID_MISSIONWINDOWPART18_MAX);
	UINT flags;
	switch (clearType) {
	case 1:
		flags = eCLEAROPTION_STAGENAME | eCLEAROPTION_GRAFFITICLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 2:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA |
			eCLEAROPTION_CANS | eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 5:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA |
			eCLEAROPTION_CANS | eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 3:
	case 4:
	case 6:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA | eCLEAROPTION_CANS |
			eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 8:
		flags = eCLEAROPTION_TOTAL | eCLEAROPTION_SCORERANK | eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_TIMEUP;
		this->parts[18] = id;
		break;
	case 7:
	case 9:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_TIME | eCLEAROPTION_TIMERANK | eCLEAROPTION_CLOSESITSELF |
			eCLEAROPTION_LARGECLOCK;
		this->parts[18] = id;
		break;
	case 10:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_TIME | eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_LARGECLOCK;
		this->parts[18] = id;
		break;
	case 11:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 12:
		flags = eCLEAROPTION_GRAFFITICLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 13:
		flags = eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_FINISH | eCLEAROPTION_GIVESPADBACK |
			eCLEAROPTION_CLOCKINWINDOW;
		this->parts[18] = id;
		break;
	case 14:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_GIVESPADBACK |
			eCLEAROPTION_CLOCKINWINDOW;
		this->parts[18] = id;
		break;
	case 20:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_GIVESPADBACK | eCLEAROPTION_CLOCKINWINDOW;
		this->parts[18] = id;
		break;
	case 21:
		flags = eCLEAROPTION_FINISH | eCLEAROPTION_GIVESPADBACK | eCLEAROPTION_CLOCKINWINDOW;
		this->parts[18] = id;
		break;
	case 15:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 16:
		for (int i = eACTID_MISSIONWINDOW_MIN; i < eACTID_MISSIONWINDOW_MAX; i++) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)i);
			if (window != NULL) {
				window->CloseWindow();
				window->CloseClearAndMenu();
			}
		}
		manager->SetObjects(0xFFF80001, 0, 0);
		manager->children[2] = id;
		flags = eCLEAROPTION_TAGCOUNTS | eCLEAROPTION_NOBUTTON | eCLEAROPTION_TIMEUP;
		parent = manager;
		break;
	case 17:
		for (int i = eACTID_MISSIONWINDOW_MIN; i < eACTID_MISSIONWINDOW_MAX; i++) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)i);
			if (window != NULL) {
				window->CloseWindow();
				window->CloseClearAndMenu();
			}
		}
		manager->SetObjects(0xFFF80001, 0, 0);
		manager->children[2] = id;
		flags = eCLEAROPTION_FLAGCOUNTS | eCLEAROPTION_NOBUTTON | eCLEAROPTION_GAMESET;
		parent = manager;
		break;
	case 18:
		flags = eCLEAROPTION_STAGENAME | eCLEAROPTION_GRAFFITICOMPLETE | eCLEAROPTION_CLOSESITSELF;
		this->parts[18] = id;
		break;
	case 19:
		flags = eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_PERFECT;
		this->parts[18] = id;
		break;
	default:
		flags = 0;
		break;
	}
	this->lastClearType = clearType;
	if ((flags & eCLEAROPTION_GIVESPADBACK) != 0) {
		manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		manager->SetPadAction(this->parts[18], this->pad);
	}
	new CClearScreen(parent, id, eACTFLAG_SORTED2, this->m_ActID, flags);
}

// Address: 0x00109690
// Status: matching
// Shows the menu CMissionEndMenu of the given kind (2-11; the flag word of the menu is chosen by the
// kind), after closing the old menu and the clear screen. Does nothing when that kind is already
// shown.
void CMissionWindow::ShowMenu(int kind) {
	if (this->parts[19] != eACTID_NOTINDEXED) {
		if (this->shownKind == kind) {
			return;
		}
		CMissionEndMenu * menu = (CMissionEndMenu *)g_lpActMan->GetAction(this->parts[19]);
		if (menu != NULL) {
			menu->CloseFromOwner();
		}
	}
	if (this->parts[18] != eACTID_NOTINDEXED) {
		CActBase * clear = g_lpActMan->GetAction(this->parts[18]);
		if (clear != NULL) {
			((CClearScreen *)clear)->Close();
		}
	}
	UINT flags;
	switch (kind) {
	case 2:
		flags = eENDOPTION_TIMEOVER | eENDOPTION_LABEL;
		break;
	case 3:
		flags = eENDOPTION_YOULOSE | eENDOPTION_LABEL;
		break;
	case 4:
		flags = eENDOPTION_DISC | eENDOPTION_BARS | eENDOPTION_LABEL;
		break;
	case 5:
		flags = eENDOPTION_GAMEOVER | eENDOPTION_CLOSESITSELF;
		break;
	case 6:
		flags = eENDOPTION_DISC | eENDOPTION_BARS | eENDOPTION_CHOICE;
		break;
	case 7:
		flags = eENDOPTION_YOULOSE | eENDOPTION_CLOSESITSELF | eENDOPTION_LABEL;
		break;
	case 8:
		flags = eENDOPTION_GAMEOVER | eENDOPTION_GIVESPADBACK;
		break;
	case 9:
		flags = eENDOPTION_YOULOSE | eENDOPTION_GIVESPADBACK | eENDOPTION_RANK;
		break;
	case 10:
		flags = eENDOPTION_GIVESPADBACK | eENDOPTION_RANK;
		break;
	case 11:
		flags = eENDOPTION_YOULOSE | eENDOPTION_GIVESPADBACK;
		break;
	default:
		flags = eENDOPTION_GAMEOVER | eENDOPTION_LABEL;
		break;
	}
	this->shownKind = kind;
	CloseWindow();
	this->windowFlags &= ~(WINDOW_MENU_GONE | WINDOW_MENU_CLOSED);
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->CloseClearScreen(0);
	}
	this->parts[19] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART19_MIN, eACTID_MISSIONWINDOWPART19_MAX);
	if ((flags & eENDOPTION_GIVESPADBACK) != 0) {
		manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		manager->SetPadAction(this->parts[19], this->pad);
	}
	new CMissionEndMenu(this, this->parts[19], eACTFLAG_SORTED2, this->m_ActID, flags);
}

// Address: 0x00109850
// Status: matching
// Sets the number of spray cans that the HUD shows: through the part with the index 4 when it
// exists, otherwise in the data of the player.
void CMissionWindow::SetSprayCans(UINT cans) {
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[4]);
	if (part != NULL) {
		part->SetCanCount(cans);
		return;
	}
	CActBase * camera = g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL && camera->m_lpParent != NULL) {
		((CPlayer *)camera->m_lpParent)->cans = cans;
	}
}

// Address: 0x001098A0
// Status: matching
// Turns parts on or off in partFlags; only the bits passed to SetParts also make or delete a part.
void CMissionWindow::SetPartFlags(UINT mask, int enabled) {
	if (enabled != 0) {
		this->partFlags |= mask;
		SetParts(mask & (eWINDOWPART_STAMINA | eWINDOWPART_SCORE | eWINDOWPART_ITEM | eWINDOWPART_CANS | eWINDOWPART_SPEED | eWINDOWPART_RACEPLACE |
			eWINDOWPART_ITEMFLIGHT | eWINDOWPART_THROWNMODEL | eWINDOWPART_LAPS | eWINDOWPART_FLAGMARKER | eWINDOWPART_TAGSTAMINA), 1);
	} else {
		this->partFlags &= ~mask;
		SetParts(mask & 0x80881, 0);
	}
}

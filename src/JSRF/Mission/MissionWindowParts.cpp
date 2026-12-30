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


// Deletes the action of a part, if it still exists. Each call tests the part's id and forgets it afterwards: SetParts
// has the three apart for the score. The test and the reset inside the macro give the same code elsewhere.
#define DELETE_PART(part) \
	do { \
		if (g_lpActMan->GetAction(this->parts[part]) != NULL) { \
			CActBase * action = g_lpActMan->GetAction(this->parts[part]); \
			if (action != NULL) { \
				action->SetDelete(action); \
				action->SetDeleteChild(action->m_lpChild); \
			} \
		} \
	} while (0)

inline void ClosePart(CMissionWindow * window, int index, int how) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(window->parts[index]);
	if (part != NULL) {
		part->SetState(how);
		switch (how) {
		case CCaption::STATE_FADE_OUT:
		case CCaption::STATE_DELETE:
			window->parts[index] = eACTID_NOTINDEXED;
			break;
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
// While an exit's sign is shown, the caption of the wrong way fades out.
void CMissionWindow::Exec0Default() {
	if (this->windowFlags & WINDOW_EXIT_SHOWN) {
		CCaption * part = (CCaption *)g_lpActMan->GetAction(this->parts[PART_WRONGWAY]);
		if (part != NULL) {
			part->SetFlagBits(CCaption::DRAW_FADES_OUT, 1);
		}
	}
}

// Address: 0x00108870
// Status: matching
// Makes (enabled set) or deletes the parts named by the bits of mask. The caption of the wrong way is made only while
// its bit is also in partFlags.
void CMissionWindow::SetParts(UINT mask, int enabled) {
	if (enabled != 0) {
		if ((mask & eWINDOWPART_SPEED) != 0 && this->parts[PART_SPEED] == eACTID_NOTINDEXED) {
			this->parts[PART_SPEED] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CSpeedGauge(this, this->parts[PART_SPEED], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_STAMINA) != 0 && this->parts[PART_STAMINA] == eACTID_NOTINDEXED) {
			this->parts[PART_STAMINA] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CStaminaGauge(this, this->parts[PART_STAMINA], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TAGSTAMINA) != 0 && this->parts[PART_TAGSTAMINA] == eACTID_NOTINDEXED) {
			this->parts[PART_TAGSTAMINA] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CTagStaminaGauge(this, this->parts[PART_TAGSTAMINA], eACTFLAG_SORTED2);
		}
		if ((mask & eWINDOWPART_CANS) != 0 && this->parts[PART_CANS] == eACTID_NOTINDEXED) {
			this->parts[PART_CANS] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCanCounter(this, this->parts[PART_CANS], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TAGSIZE) != 0) {
			if (this->parts[PART_TAGSIZE] == eACTID_NOTINDEXED) {
				this->parts[PART_TAGSIZE] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[PART_TAGSIZE], eACTFLAG_SORTED2, this->m_ActID, CPlayerBubble::KIND_TAG_SIZE);
			}
			this->playerBubbleFlags |= BUBBLE_TAGSIZE;
		}
		if ((mask & eWINDOWPART_SCORE) != 0 && this->parts[PART_SCORE] == eACTID_NOTINDEXED) {
			this->parts[PART_SCORE] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CScoreCounter(this, this->parts[PART_SCORE], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_DISC) != 0 && this->parts[PART_DISC] == eACTID_NOTINDEXED) {
			this->parts[PART_DISC] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCaption(this, this->parts[PART_DISC], eACTFLAG_SORTED2, eCAPTION_DISC, NULL, eCAPTIONFLAG_PULSES | eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFWINDOW, 0xFFFFFFFF);
		}
		if ((mask & eWINDOWPART_WRONGWAY) != 0 && (this->partFlags & eWINDOWPART_WRONGWAY) != 0 && this->parts[PART_WRONGWAY] == eACTID_NOTINDEXED) {
			this->parts[PART_WRONGWAY] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CCaption(this, this->parts[PART_WRONGWAY], eACTFLAG_SORTED2, eCAPTION_BAR, NULL, eCAPTIONFLAG_PULSES | eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFWINDOW, 0xFFFFFFFF);
		}
		if ((mask & eWINDOWPART_RACEPLACE) != 0 && this->parts[PART_RACEPLACE] == eACTID_NOTINDEXED) {
			this->parts[PART_RACEPLACE] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CRacePlace(this, this->parts[PART_RACEPLACE], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_LAPS) != 0 && this->parts[PART_LAPS] == eACTID_NOTINDEXED) {
			this->parts[PART_LAPS] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CLapCounter(this, this->parts[PART_LAPS], eACTFLAG_SORTED2, this->m_ActID);
		}
		if ((mask & eWINDOWPART_TALK) != 0) {
			if (this->parts[PART_TALK] == eACTID_NOTINDEXED) {
				this->parts[PART_TALK] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[PART_TALK], eACTFLAG_SORTED2, this->m_ActID, CPlayerBubble::KIND_TALK);
			}
			this->playerBubbleFlags |= BUBBLE_TALK;
		}
		if ((mask & eWINDOWPART_STARTBUTTON) != 0) {
			if (this->parts[PART_STARTBUTTON] == eACTID_NOTINDEXED) {
				this->parts[PART_STARTBUTTON] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
				new CPlayerBubble(this, this->parts[PART_STARTBUTTON], eACTFLAG_SORTED2, this->m_ActID, CPlayerBubble::KIND_START_BUTTON);
			}
			this->playerBubbleFlags |= BUBBLE_START;
		}
		if ((mask & eWINDOWPART_FLAGMARKER) != 0) {
			SetWindowFlagMarker(this->m_ActID, NULL, 1);
		}
		if ((mask & eWINDOWPART_ITEM) != 0 && this->parts[PART_ITEM] == eACTID_NOTINDEXED) {
			this->parts[PART_ITEM] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CItemPicture(this, this->parts[PART_ITEM], eACTFLAG_SORTED2, this->m_ActID);
		}
	} else {
		if ((mask & eWINDOWPART_SPEED) != 0) {
			if (this->parts[PART_SPEED] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_SPEED);
				this->parts[PART_SPEED] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_STAMINA) != 0) {
			if (this->parts[PART_STAMINA] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_STAMINA);
				this->parts[PART_STAMINA] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_TAGSTAMINA) != 0) {
			if (this->parts[PART_TAGSTAMINA] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_TAGSTAMINA);
				this->parts[PART_TAGSTAMINA] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_ITEM) != 0) {
			if (this->parts[PART_ITEM] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_ITEM);
				this->parts[PART_ITEM] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_CANS) != 0) {
			if (this->parts[PART_CANS] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_CANS);
				this->parts[PART_CANS] = eACTID_NOTINDEXED;
			}
		}
		// a defect: only the flag is cleared, the part stays
		if ((mask & eWINDOWPART_TAGSIZE) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_TAGSIZE;
		}
		if ((mask & eWINDOWPART_SCORE) != 0 && this->parts[PART_SCORE] != eACTID_NOTINDEXED) {
			// a defect: this deletes the race place, not the score counter
			DELETE_PART(PART_RACEPLACE);
			this->parts[PART_RACEPLACE] = eACTID_NOTINDEXED;
		}
		if ((mask & eWINDOWPART_DISC) != 0) {
			if (this->parts[PART_DISC] != eACTID_NOTINDEXED) {
				ClosePart(this, PART_DISC, CCaption::STATE_FADE_OUT);
				this->parts[PART_DISC] = eACTID_NOTINDEXED;
			}
			this->windowFlags &= ~WINDOW_EXIT_SHOWN;
			if (this->parts[PART_WRONGWAY] != eACTID_NOTINDEXED) {
				SetPartMask(this, PART_WRONGWAY, CCaption::DRAW_FADES_OUT, FALSE);
				SetPartMask(this, PART_WRONGWAY, CCaption::DRAW_FADES_IN, TRUE);
			}
		}
		if ((mask & eWINDOWPART_WRONGWAY) != 0 && this->parts[PART_WRONGWAY] != eACTID_NOTINDEXED) {
			ClosePart(this, PART_WRONGWAY, CCaption::STATE_FADE_OUT);
			this->parts[PART_WRONGWAY] = eACTID_NOTINDEXED;
		}
		if ((mask & eWINDOWPART_RACEPLACE) != 0) {
			if (this->parts[PART_RACEPLACE] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_RACEPLACE);
				this->parts[PART_RACEPLACE] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_LAPS) != 0) {
			if (this->parts[PART_LAPS] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_LAPS);
				this->parts[PART_LAPS] = eACTID_NOTINDEXED;
			}
		}
		if ((mask & eWINDOWPART_TALK) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_TALK;
		}
		if ((mask & eWINDOWPART_STARTBUTTON) != 0) {
			this->playerBubbleFlags &= ~BUBBLE_START;
		}
		if ((mask & eWINDOWPART_EXITMARKER) != 0) {
			if (this->parts[PART_EXITMARKER] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_EXITMARKER);
				this->parts[PART_EXITMARKER] = eACTID_NOTINDEXED;
			}
			this->windowFlags &= ~WINDOW_EXIT_SHOWN;
			if (this->parts[PART_WRONGWAY] != eACTID_NOTINDEXED) {
				SetPartMask(this, PART_WRONGWAY, CCaption::DRAW_FADES_OUT, FALSE);
				SetPartMask(this, PART_WRONGWAY, CCaption::DRAW_FADES_IN, TRUE);
			}
		}
		if ((mask & eWINDOWPART_FLAGMARKER) != 0) {
			if (this->parts[PART_FLAGMARKER] != eACTID_NOTINDEXED) {
				DELETE_PART(PART_FLAGMARKER);
				this->parts[PART_FLAGMARKER] = eACTID_NOTINDEXED;
			}
		}
	}
}

// Address: 0x001091D0
// Status: matching
// Closes the window: every part goes (SetParts), the messages of the manager (id 0x1163) are
// cleared, and the three parts that SetParts does not know are deleted by hand.
void CMissionWindow::CloseWindow() {
	this->partFlags = 0;
	SetParts(-1, 0);
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (manager != NULL) {
		manager->ClearObjectsIfReady();
	}
	if (this->parts[PART_COUNTDOWN] != eACTID_NOTINDEXED) {
		DELETE_PART(PART_COUNTDOWN);
		this->parts[PART_COUNTDOWN] = eACTID_NOTINDEXED;
	}
	if (this->parts[PART_NUMBERPAIR] != eACTID_NOTINDEXED) {
		DELETE_PART(PART_NUMBERPAIR);
		this->parts[PART_NUMBERPAIR] = eACTID_NOTINDEXED;
	}
	if (this->parts[PART_FINALLAP] != eACTID_NOTINDEXED) {
		DELETE_PART(PART_FINALLAP);
		this->parts[PART_FINALLAP] = eACTID_NOTINDEXED;
	}
	this->windowFlags &= ~WINDOW_EXIT_SHOWN;
}

// Address: 0x00109300
// Status: matching
// Shows the clear screen of the kind (eCLEARSCREEN) and closes the old one and the menu; does nothing if it is shown
// already. The counts of the tags and of the flags belong to the overlay and close the other windows too.
void CMissionWindow::ShowClearScreen(UINT clearType) {
	CActBase * parent = this;
	CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (this->parts[PART_CLEARSCREEN] != eACTID_NOTINDEXED) {
		if (this->shownKind == clearType) {
			return;
		}
		CActBase * clear = g_lpActMan->GetAction(this->parts[PART_CLEARSCREEN]);
		if (clear != NULL) {
			((CClearScreen *)clear)->Close();
		}
	}
	if (this->parts[PART_ENDMENU] != eACTID_NOTINDEXED) {
		CMissionEndMenu * menu = (CMissionEndMenu *)g_lpActMan->GetAction(this->parts[PART_ENDMENU]);
		if (menu != NULL) {
			menu->CloseFromOwner();
		}
		switch (clearType) {
		case eCLEARSCREEN_TAGCOUNTS:
		case eCLEARSCREEN_FLAGCOUNTS:
			this->windowFlags |= WINDOW_MENU_CLOSED;
			this->parts[PART_ENDMENU] = eACTID_NOTINDEXED;
			break;
		}
	}
	CloseWindow();
	manager->CloseClearScreen(0);
	this->windowFlags &= ~WINDOW_CLEAR_SCREEN_GONE;
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART18_MIN, eACTID_MISSIONWINDOWPART18_MAX);
	UINT flags;
	switch (clearType) {
	case eCLEARSCREEN_STAGEGRAFFITICLEARED:
		flags = eCLEAROPTION_STAGENAME | eCLEAROPTION_GRAFFITICLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_CLEAREDANDTOTAL:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA |
			eCLEAROPTION_CANS | eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_YOUWINRANKANDTOTAL:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA |
			eCLEAROPTION_CANS | eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case 3:
	case 4:
	case 6:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_TIME | eCLEAROPTION_SCORE | eCLEAROPTION_STAMINA | eCLEAROPTION_CANS |
			eCLEAROPTION_ITEMS | eCLEAROPTION_TOTAL | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_TIMEUPANDTOTAL:
		flags = eCLEAROPTION_TOTAL | eCLEAROPTION_SCORERANK | eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_TIMEUP;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case 7:
	case 9:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_TIME | eCLEAROPTION_TIMERANK | eCLEAROPTION_CLOSESITSELF |
			eCLEAROPTION_LARGECLOCK;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_YOUWINANDTIME:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_TIME | eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_LARGECLOCK;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_CLEARED:
		flags = eCLEAROPTION_CLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_GRAFFITICLEARED:
		flags = eCLEAROPTION_GRAFFITICLEARED | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_FINISHANDRANK:
		flags = eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_FINISH | eCLEAROPTION_GIVESPADBACK |
			eCLEAROPTION_CLOCKINWINDOW;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_YOUWINANDRANK:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_RANK | eCLEAROPTION_TIME | eCLEAROPTION_GIVESPADBACK |
			eCLEAROPTION_CLOCKINWINDOW;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_YOUWIN:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_GIVESPADBACK | eCLEAROPTION_CLOCKINWINDOW;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_FINISH:
		flags = eCLEAROPTION_FINISH | eCLEAROPTION_GIVESPADBACK | eCLEAROPTION_CLOCKINWINDOW;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_YOUWINCLOSES:
		flags = eCLEAROPTION_YOUWIN | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_TAGCOUNTS:
		for (int i = eACTID_MISSIONWINDOW_MIN; i < eACTID_MISSIONWINDOW_MAX; i++) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)i);
			if (window != NULL) {
				window->CloseWindow();
				window->CloseClearAndMenu();
			}
		}
		manager->SetObjects(eOVERLAYOBJECT_ALLBUTBALL, 0, 0);
		manager->children[2] = id;
		flags = eCLEAROPTION_TAGCOUNTS | eCLEAROPTION_NOBUTTON | eCLEAROPTION_TIMEUP;
		parent = manager;
		break;
	case eCLEARSCREEN_FLAGCOUNTS:
		for (int i = eACTID_MISSIONWINDOW_MIN; i < eACTID_MISSIONWINDOW_MAX; i++) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)i);
			if (window != NULL) {
				window->CloseWindow();
				window->CloseClearAndMenu();
			}
		}
		manager->SetObjects(eOVERLAYOBJECT_ALLBUTBALL, 0, 0);
		manager->children[2] = id;
		flags = eCLEAROPTION_FLAGCOUNTS | eCLEAROPTION_NOBUTTON | eCLEAROPTION_GAMESET;
		parent = manager;
		break;
	case eCLEARSCREEN_STAGEGRAFFITICOMPLETE:
		flags = eCLEAROPTION_STAGENAME | eCLEAROPTION_GRAFFITICOMPLETE | eCLEAROPTION_CLOSESITSELF;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	case eCLEARSCREEN_PERFECT:
		flags = eCLEAROPTION_CLOSESITSELF | eCLEAROPTION_PERFECT;
		this->parts[PART_CLEARSCREEN] = id;
		break;
	default:
		flags = 0;
		break;
	}
	this->lastClearType = clearType;
	if ((flags & eCLEAROPTION_GIVESPADBACK) != 0) {
		manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		manager->SetPadAction(this->parts[PART_CLEARSCREEN], this->pad);
	}
	new CClearScreen(parent, id, eACTFLAG_SORTED2, this->m_ActID, flags);
}

// Address: 0x00109690
// Status: matching
// Shows the menu of the kind (eENDMENU) and closes the old one and the clear screen; does nothing if it is shown
// already.
void CMissionWindow::ShowMenu(int kind) {
	if (this->parts[PART_ENDMENU] != eACTID_NOTINDEXED) {
		if (this->shownKind == kind) {
			return;
		}
		CMissionEndMenu * menu = (CMissionEndMenu *)g_lpActMan->GetAction(this->parts[PART_ENDMENU]);
		if (menu != NULL) {
			menu->CloseFromOwner();
		}
	}
	if (this->parts[PART_CLEARSCREEN] != eACTID_NOTINDEXED) {
		CActBase * clear = g_lpActMan->GetAction(this->parts[PART_CLEARSCREEN]);
		if (clear != NULL) {
			((CClearScreen *)clear)->Close();
		}
	}
	UINT flags;
	switch (kind) {
	case eENDMENU_TIMEOVERCHOICE:
		flags = eENDOPTION_TIMEOVER | eENDOPTION_LABEL;
		break;
	case eENDMENU_YOULOSECHOICE:
		flags = eENDOPTION_YOULOSE | eENDOPTION_LABEL;
		break;
	case eENDMENU_DISCCHOICE:
		flags = eENDOPTION_DISC | eENDOPTION_BARS | eENDOPTION_LABEL;
		break;
	case eENDMENU_GAMEOVERCLOSES:
		flags = eENDOPTION_GAMEOVER | eENDOPTION_CLOSESITSELF;
		break;
	case eENDMENU_DISCCONTINUE:
		flags = eENDOPTION_DISC | eENDOPTION_BARS | eENDOPTION_CHOICE;
		break;
	case eENDMENU_YOULOSECLOSES:
		flags = eENDOPTION_YOULOSE | eENDOPTION_CLOSESITSELF | eENDOPTION_LABEL;
		break;
	case eENDMENU_GAMEOVER:
		flags = eENDOPTION_GAMEOVER | eENDOPTION_GIVESPADBACK;
		break;
	case eENDMENU_YOULOSEANDRANK:
		flags = eENDOPTION_YOULOSE | eENDOPTION_GIVESPADBACK | eENDOPTION_RANK;
		break;
	case eENDMENU_RANK:
		flags = eENDOPTION_GIVESPADBACK | eENDOPTION_RANK;
		break;
	case eENDMENU_YOULOSE:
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
	this->parts[PART_ENDMENU] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART19_MIN, eACTID_MISSIONWINDOWPART19_MAX);
	if ((flags & eENDOPTION_GIVESPADBACK) != 0) {
		manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		manager->SetPadAction(this->parts[PART_ENDMENU], this->pad);
	}
	new CMissionEndMenu(this, this->parts[PART_ENDMENU], eACTFLAG_SORTED2, this->m_ActID, flags);
}

// Address: 0x00109850
// Status: matching
// Sets the number of spray cans that the HUD shows: through its part when it
// exists, otherwise in the data of the player.
void CMissionWindow::SetSprayCans(UINT cans) {
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[PART_CANS]);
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

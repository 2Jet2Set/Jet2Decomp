/* JSRF Decompilation: JSRF/Menu/CMissionEndMenu.cpp
CMissionEndMenu, the menu at the end of a mission.
*/

#include "CMissionEndMenu.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"

BOOL IsMessageBoxAbsent();
void showReconnectNMessage(UINT controllerId);
void SetMenuOpen(UINT val);
void __cdecl SetBarsTarget(int target);
void SetBarsFrames(float frames);
void SetBarsAlpha(float alpha);

// The retry prompt, which nothing reads, and the continue prompt in each language.
// Address: 0x0020CFA8
char * g_continueTexts[6] = {
	"Retry",
	"\203Q\201[\203\200\202\360\221\261\202\257\202\351?",
	"Continue?",
	"Continue?(FR)",
	"Continue?(GR)",
	"Continue?(ESP"
};

// Address: 0x000740A0
// Status: matching
// Takes the pad and the rank from the window it belongs to. Only the first two entries can be chosen; the
// cursor starts on the second when flag 1 or 4 is set.
CMissionEndMenu::CMissionEndMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID creator, DWORD flags) :
	CActBase(lpParent, ActID, ActFlag), creatorId(creator) {
	this->flags = flags;
	CMissionWindow * owner = (CMissionWindow *)this->getParentAction();
	if (owner != NULL) {
		owner->CloseHudPart(CMissionWindow::PART_DISC, CCaption::STATE_DELETE);
		owner->CloseHudPart(CMissionWindow::PART_WRONGWAY, CCaption::STATE_DELETE);
		this->controller = owner->controller;
		this->pad = owner->pad;
		this->rank = owner->GetPlayerWord(ePLAYERWORD_RANK);
	} else {
		this->controller = 0;
		this->pad = -1;
		this->rank = 1;
	}
	this->menuFlags = 0;
	this->state = STATE_MAKE_CAPTION;
	this->cursor = 0;
	for (int i = 0; i < 10; i++) {
		this->repeats[i].count = 0;
		this->repeats[i].delay = 15;
	}
	this->repeats[eREPEAT_STICKUP].count = -1;
	this->repeats[eREPEAT_STICKDOWN].count = -1;
	for (int i = 0; i < 10; i++) {
		this->entryEnabled[i] = 0;
	}
	for (int i = 0; i < 2; i++) {
		this->entryEnabled[i] = 1;
	}
	// two tests: in one the layout differs
	if ((this->flags & eENDOPTION_LABEL) || (this->flags & eENDOPTION_CHOICE)) {
		this->cursor = 1;
	} else {
		this->cursor = 0;
	}
	SetMenuOpen(1);
}

// Address: 0x00074660
// Status: matching
// CMissionEndMenu::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00074680
// Status: matching
// Runs the menu while its pad is connected. State 0 makes the bars and the caption, 1 waits for the caption,
// 2 for the caption of the rank; 3 reads the pad and, with flag 2, closes the menu after 420 frames; 4 waits
// for the choice box; 5 has given the pad back.
void CMissionEndMenu::Exec0Default() {
	if (!IsMessageBoxAbsent()) {
		return;
	}
	if (g_inputs[this->controller].connected == 0) {
		showReconnectNMessage(this->controller);
		return;
	}
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->creatorId);
	if (owner != NULL) {
		owner->CloseWindow();
	}
	switch (this->state) {
	case STATE_MAKE_CAPTION: {
		this->stateFrames = 0;
		if ((this->flags & eENDOPTION_BARS) && g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) == 1) {
			if (g_lpActMan->GetAction(eACTID_SCREENBARS) == NULL) {
				new CScreenBars(this, eACTID_SCREENBARS, eACTFLAG_SORTED2, 0, 4.0f, 0);
			}
			SetBarsTarget(2);
			SetBarsFrames(1.0f);
			SetBarsAlpha(0.5f);
		}
		UINT type;
		if (this->flags & eENDOPTION_TIMEOVER) {
			type = eCAPTION_TIMEOVER;
		} else if (this->flags & eENDOPTION_YOULOSE) {
			type = eCAPTION_YOULOSE;
		} else if (this->flags & eENDOPTION_DISC) {
			type = eCAPTION_DISC;
		} else if (this->flags & eENDOPTION_GAMEOVER) {
			type = eCAPTION_GAMEOVER;
		} else {
			type = eCAPTION_FINISH;
		}
		if (type != eCAPTION_FINISH) {
			new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, type, &this->childDone, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFENDMENU, -1);
			this->state = STATE_CAPTION;
		} else if (this->flags & eENDOPTION_RANK) {
			this->childDone = 0;
			new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, this->rank + eCAPTION_1ST - 1, &this->childDone, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFENDMENU, -1);
			this->state = STATE_RANK;
		} else if (this->flags & eENDOPTION_LABEL) {
			new CMissionEndLabel(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2);
			if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
				this->state = STATE_READ_PAD;
			} else {
				this->state = STATE_PAD_GIVEN_BACK;
				this->ConfirmPad();
			}
		} else if (this->flags & eENDOPTION_CHOICE) {
			this->state = STATE_CHOICE;
			this->childDone = 0;
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
			this->state = STATE_READ_PAD;
		} else {
			this->state = STATE_PAD_GIVEN_BACK;
			this->ConfirmPad();
		}
	}
	case STATE_CAPTION:
		if (this->childDone != 1) {
			break;
		}
		if (this->flags & eENDOPTION_RANK) {
			this->childDone = 0;
			new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, this->rank + eCAPTION_1ST - 1, &this->childDone, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFENDMENU, -1);
			this->state = STATE_RANK;
			return;
		}
		if (this->flags & eENDOPTION_LABEL) {
			new CMissionEndLabel(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2);
			if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
				this->state = STATE_READ_PAD;
			} else {
				this->state = STATE_PAD_GIVEN_BACK;
				this->ConfirmPad();
			}
		} else if (this->flags & eENDOPTION_CHOICE) {
			this->state = STATE_CHOICE;
			this->childDone = 0;
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
			this->state = STATE_READ_PAD;
		} else {
			this->state = STATE_PAD_GIVEN_BACK;
			this->ConfirmPad();
		}
		break;
	case STATE_RANK:
		if (this->childDone != 1) {
			break;
		}
		if (this->flags & eENDOPTION_LABEL) {
			new CMissionEndLabel(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2);
			if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
				this->state = STATE_READ_PAD;
			} else {
				this->state = STATE_PAD_GIVEN_BACK;
				this->ConfirmPad();
			}
		} else if (this->flags & eENDOPTION_CHOICE) {
			this->state = STATE_CHOICE;
			this->childDone = 0;
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & eENDOPTION_GIVESPADBACK)) {
			this->state = STATE_READ_PAD;
		} else {
			this->state = STATE_PAD_GIVEN_BACK;
			this->ConfirmPad();
		}
		break;
	case STATE_READ_PAD:
		this->stateFrames++;
		this->PollPad();
		if ((this->flags & eENDOPTION_CLOSESITSELF) && this->stateFrames >= 0x1a4) {
			this->cursor = 0;
			this->CloseMenu();
		}
		break;
	case STATE_CHOICE:
		if (this->childDone == 1) {
			this->CloseMenu();
		}
		break;
	}
}

inline void CMissionEndMenu::Exec0Event() {
	this->Exec0Default();
}

inline void CMissionEndMenu::DrawListEvent(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CMissionEndMenu::Exec0CoveredPause() {
	this->Exec0Default();
}

inline void CMissionEndMenu::DrawListCoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x00074200
// Status: matching
// Hands the pad to the CMissionOverlay once (SetPadAction and ConfirmPad with
// the actor id and pad), like CClearScreen::ConfirmPad.
void CMissionEndMenu::ConfirmPad() {
	if (!(this->menuFlags & MENU_PAD_GIVEN_BACK)) {
		CMissionOverlay * child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		if (child != NULL) {
			child->SetPadAction(this->m_ActID, this->pad);
			child->ConfirmPad(this->m_ActID, this->pad);
			this->menuFlags |= MENU_PAD_GIVEN_BACK;
		}
	}
}

// Address: 0x00074260
// Status: matching
// Closes the menu, once (menuFlags bit 31): hands on the pad with flag 0x4000000, leaves the cursor in the
// window (menuEntry), and tells it to forget the menu unless the window itself closed it (bit 30).
void CMissionEndMenu::CloseMenu() {
	if (!(this->menuFlags & MENU_CLOSED)) {
		if (this->flags & eENDOPTION_GIVESPADBACK) {
			this->ConfirmPad();
		}
		CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->creatorId);
		if (owner != NULL) {
			owner->menuEntry = this->cursor;
			if (!(this->menuFlags & MENU_CLOSED_BY_WINDOW)) {
				owner->ForgetPart(0x13);
				owner->windowFlags |= CMissionWindow::WINDOW_MENU_GONE;
			}
		}
		this->menuFlags |= MENU_CLOSED;
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000742F0
// Status: matching
// Cursor up: steps back to the next enabled entry 
// (entryEnabled), wrapping to 1. The wrap tests the cursor before the step, as the
// original does; entry -1 is read when the cursor is 0 and entry 0 is off.
void CMissionEndMenu::CursorUp() {
	int cursor = this->cursor - 1;
	this->stateFrames = 0;
	this->cursor = cursor;
	if (cursor < 0) {
		this->cursor = 1;
	}
	while (this->entryEnabled[this->cursor] == 0) {
		if (this->cursor < 0) {
			this->cursor = 1;
		} else {
			this->cursor--;
		}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
}

// Address: 0x00074360
// Status: matching
// Cursor down: steps forward to the next enabled entry, wrapping to 0 when
// it is past entry 1 (the first step is not checked).
void CMissionEndMenu::CursorDown() {
	int cursor = this->cursor + 1;
	this->stateFrames = 0;
	this->cursor = cursor;
	while (this->entryEnabled[this->cursor] == 0) {
		if (this->cursor > 1) {
			this->cursor = 0;
		} else {
			this->cursor++;
		}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
}

// Address: 0x000743C0
// Status: matching
// Marks the menu as closed by its owner (0x40000000) and closes it.
void CMissionEndMenu::CloseFromOwner() {
	this->menuFlags |= MENU_CLOSED_BY_WINDOW;
	this->CloseMenu();
}

// Address: 0x000743D0
// Status: matching
// Deletes the bars it made, closes the menu if it is still open and takes back the SetMenuOpen of the
// constructor.
CMissionEndMenu::~CMissionEndMenu() {
	CActBase * act = g_lpActMan->GetAction(eACTID_SCREENBARS);
	if (act != NULL) {
		act->SetDelete(act);
		act->SetDeleteChild(act->m_lpChild);
	}
	this->CloseMenu();
	SetMenuOpen(0);
}

// Address: 0x00074460
// Status: matching
// Reads the pad. A and start close the menu, B and back only start the 420 frames again. With flag
// 1 the d-pad and the stick move the cursor; a held direction repeats after 15 frames, one sooner each time
// down to 10.
void CMissionEndMenu::PollPad() {
	UINT pressed = g_inputs[this->controller].pressedButtonMask;
	if (pressed & ePAD_A) {
		playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
		this->stateFrames = 0;
		this->CloseMenu();
		return;
	}
	if (pressed & ePAD_START) {
		playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
		this->stateFrames = 0;
		this->CloseMenu();
		return;
	}
	if (pressed & ePAD_B) {
		this->stateFrames = 0;
		return;
	}
	if (pressed & ePAD_BACK) {
		this->stateFrames = 0;
		return;
	}
	if (this->flags & eENDOPTION_LABEL) {
		if (pressed & ePAD_UP) {
			this->CursorUp();
		}
		if (g_inputs[this->controller].heldButtonMask & ePAD_UP) {
			if (++this->repeats[eREPEAT_UP].count > this->repeats[eREPEAT_UP].delay) {
				this->CursorUp();
				int lim = this->repeats[eREPEAT_UP].delay - 1;
				this->repeats[eREPEAT_UP].count = 0;
				this->repeats[eREPEAT_UP].delay = lim;
				if (this->repeats[eREPEAT_UP].delay < 10) {
					this->repeats[eREPEAT_UP].delay = 10;
				}
			}
		} else {
			this->repeats[eREPEAT_UP].count = 0;
			this->repeats[eREPEAT_UP].delay = 15;
		}
		if (g_inputs[this->controller].lStickY <= -0.5f) {
			if (this->repeats[eREPEAT_STICKUP].count == -1) {
				this->repeats[eREPEAT_STICKUP].count = 0;
				this->CursorUp();
			} else if (++this->repeats[eREPEAT_STICKUP].count > this->repeats[eREPEAT_STICKUP].delay) {
				this->CursorUp();
				int lim = this->repeats[eREPEAT_STICKUP].delay - 1;
				this->repeats[eREPEAT_STICKUP].count = 0;
				this->repeats[eREPEAT_STICKUP].delay = lim;
				if (this->repeats[eREPEAT_STICKUP].delay < 10) {
					this->repeats[eREPEAT_STICKUP].delay = 10;
				}
			}
		} else {
			this->repeats[eREPEAT_STICKUP].count = -1;
			this->repeats[eREPEAT_STICKUP].delay = 15;
		}
		if (g_inputs[this->controller].pressedButtonMask & ePAD_DOWN) {
			this->CursorDown();
		}
		if (g_inputs[this->controller].heldButtonMask & ePAD_DOWN) {
			if (++this->repeats[eREPEAT_DOWN].count > this->repeats[eREPEAT_DOWN].delay) {
				this->CursorDown();
				int lim = this->repeats[eREPEAT_DOWN].delay - 1;
				this->repeats[eREPEAT_DOWN].count = 0;
				this->repeats[eREPEAT_DOWN].delay = lim;
				if (this->repeats[eREPEAT_DOWN].delay < 10) {
					this->repeats[eREPEAT_DOWN].delay = 10;
				}
			}
		} else {
			this->repeats[eREPEAT_DOWN].count = 0;
			this->repeats[eREPEAT_DOWN].delay = 15;
		}
		if (g_inputs[this->controller].lStickY >= 0.5f) {
			if (this->repeats[eREPEAT_STICKDOWN].count == -1) {
				this->repeats[eREPEAT_STICKDOWN].count = 0;
				this->CursorDown();
			} else if (++this->repeats[eREPEAT_STICKDOWN].count > this->repeats[eREPEAT_STICKDOWN].delay) {
				this->CursorDown();
				int lim = this->repeats[eREPEAT_STICKDOWN].delay - 1;
				this->repeats[eREPEAT_STICKDOWN].count = 0;
				this->repeats[eREPEAT_STICKDOWN].delay = lim;
				if (this->repeats[eREPEAT_STICKDOWN].delay < 10) {
					this->repeats[eREPEAT_STICKDOWN].delay = 10;
				}
			}
		} else {
			this->repeats[eREPEAT_STICKDOWN].count = -1;
			this->repeats[eREPEAT_STICKDOWN].delay = 15;
		}
	}
}

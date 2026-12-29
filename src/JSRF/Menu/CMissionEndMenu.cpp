/* JSRF Decompilation: JSRF/Menu/CMissionEndMenu.cpp
Object 0x000740A0-0x00074BB2: CMissionEndMenu, a menu object
made by its parent. The scalar
deleting destructor 0x00074660 is generated with the vtable by the
constructor; it sits between PollPad and Exec0Default in the original,
where the compiled object has it in a section of its own.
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
// The parent (the class CClearScreen calls CMissionWindow) is asked twice
// through CloseHudPart and gives the player (+0xA4), a value (+0xA8) and a
// count (+0xAC); without a parent they are 0, -1 and 1. All ten repeat
// counters start at 0 with the delay 15 (the two stick counters at -1: idle).
// Of the ten entries only the first two are enabled, and the cursor starts on
// entry 1 when bit 0 or bit 2 of the flags is set. The tests of the flag word
// have to be two single-bit tests: one test of both bits gets a different
// layout.
CMissionEndMenu::CMissionEndMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID creator, DWORD flags) :
	CActBase(lpParent, ActID, ActFlag), creatorId(creator) {
	this->flags = flags;
	CMissionWindow * owner = (CMissionWindow *)this->getParentAction();
	if (owner != NULL) {
		owner->CloseHudPart(7, 7);
		owner->CloseHudPart(8, 7);
		this->controller = owner->controller;
		this->pad = owner->pad;
		this->rank = owner->GetPlayerWord(8);
	} else {
		this->controller = 0;
		this->pad = -1;
		this->rank = 1;
	}
	this->menuFlags = 0;
	this->state = 0;
	this->cursor = 0;
	for (int i = 0; i < 10; i++) {
		this->repeats[i].count = 0;
		this->repeats[i].delay = 15;
	}
	this->repeats[4].count = -1;
	this->repeats[5].count = -1;
	for (int i = 0; i < 10; i++) {
		this->entryEnabled[i] = 0;
	}
	for (int i = 0; i < 2; i++) {
		this->entryEnabled[i] = 1;
	}
	if ((this->flags & 1) || (this->flags & 4)) {
		this->cursor = 1;
	} else {
		this->cursor = 0;
	}
	SetMenuOpen(1);
}

// Address: 0x00074660
// Status: matching
// CMissionEndMenu::`scalar_deleting_destructor', generated here with the vtable
// by the constructor 0x000740A0.

// Address: 0x00074680
// Status: matching
// Runs the menu while its pad is connected; otherwise asks for the pad. State 0 makes the bars and the
// caption, 1 waits for the caption and 2 for the rank caption, each followed by what the flags still ask for.
// State 3 reads the pad and, with flag 2, closes the menu after 420 frames; 4 waits for the choice box; 5 has
// given the pad back.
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
	case 0: {
		this->stateFrames = 0;
		if ((this->flags & 0x8000000) && g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) == 1) {
			if (g_lpActMan->GetAction(eACTID_SCREENBARS) == NULL) {
				new CScreenBars(this, eACTID_SCREENBARS, (eACTFLAG)0x100, 0, 4.0f, 0);
			}
			SetBarsTarget(2);
			SetBarsFrames(1.0f);
			SetBarsAlpha(0.5f);
		}
		UINT type;
		if (this->flags & 0x40000000) {
			type = 6;
		} else if (this->flags & 0x20000000) {
			type = 3;
		} else if (this->flags & 0x10000000) {
			type = 8;
		} else if (this->flags & 0x80000000) {
			type = 1;
		} else {
			type = 0;
		}
		if (type != 0) {
			new CCaption(this, (eACTID)-1, (eACTFLAG)0x100, type, &this->childDone, 0x12000000, -1);
			this->state = 1;
		} else if (this->flags & 0x2000000) {
			this->childDone = 0;
			new CCaption(this, (eACTID)-1, (eACTFLAG)0x100, this->rank + 0x27, &this->childDone, 0x12000000, -1);
			this->state = 2;
		} else if (this->flags & 1) {
			new CMissionEndLabel(this, (eACTID)-1, (eACTFLAG)0x100);
			if (!(this->flags & 0x4000000)) {
				this->state = 3;
			} else {
				this->state = 5;
				this->ConfirmPad();
			}
		} else if (this->flags & 4) {
			this->state = 4;
			this->childDone = 0;
			new CChoiceBox(this, (eACTID)-1, (eACTFLAG)0x100, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & 0x4000000)) {
			this->state = 3;
		} else {
			this->state = 5;
			this->ConfirmPad();
		}
	}
	case 1:
		if (this->childDone != 1) {
			break;
		}
		if (this->flags & 0x2000000) {
			this->childDone = 0;
			new CCaption(this, (eACTID)-1, (eACTFLAG)0x100, this->rank + 0x27, &this->childDone, 0x12000000, -1);
			this->state = 2;
			return;
		}
		if (this->flags & 1) {
			new CMissionEndLabel(this, (eACTID)-1, (eACTFLAG)0x100);
			if (!(this->flags & 0x4000000)) {
				this->state = 3;
			} else {
				this->state = 5;
				this->ConfirmPad();
			}
		} else if (this->flags & 4) {
			this->state = 4;
			this->childDone = 0;
			new CChoiceBox(this, (eACTID)-1, (eACTFLAG)0x100, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & 0x4000000)) {
			this->state = 3;
		} else {
			this->state = 5;
			this->ConfirmPad();
		}
		break;
	case 2:
		if (this->childDone != 1) {
			break;
		}
		if (this->flags & 1) {
			new CMissionEndLabel(this, (eACTID)-1, (eACTFLAG)0x100);
			if (!(this->flags & 0x4000000)) {
				this->state = 3;
			} else {
				this->state = 5;
				this->ConfirmPad();
			}
		} else if (this->flags & 4) {
			this->state = 4;
			this->childDone = 0;
			new CChoiceBox(this, (eACTID)-1, (eACTFLAG)0x100, (int *)&this->childDone, (int *)&this->cursor, 0, g_continueTexts[1 + g_Language.Get()], 0);
		} else if (!(this->flags & 0x4000000)) {
			this->state = 3;
		} else {
			this->state = 5;
			this->ConfirmPad();
		}
		break;
	case 3:
		this->stateFrames++;
		this->PollPad();
		if ((this->flags & 2) && this->stateFrames >= 0x1a4) {
			this->cursor = 0;
			this->CloseMenu();
		}
		break;
	case 4:
		if (this->childDone == 1) {
			this->CloseMenu();
		}
		break;
	}
}

// Slots 4 and 7: not in this object's code; folded into the identical body at
// 0x000AECC0 (a virtual call of slot 1). Slots 6 and 9: folded into 0x000B3DE0
// (a virtual call of slot 3).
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
	if (!(this->menuFlags & 0x20000000)) {
		CMissionOverlay * child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		if (child != NULL) {
			child->SetPadAction(this->m_ActID, this->pad);
			child->ConfirmPad(this->m_ActID, this->pad);
			this->menuFlags |= 0x20000000;
		}
	}
}

// Address: 0x00074260
// Status: matching
// Closes the menu once (bit 31 of menuFlags is the closed mark): hands on the pad when
// bit 0x4000000 of the flags is set, stores the cursor in the window that
// made it (menuEntry) and calls its ForgetPart unless CloseFromOwner closed the
// menu, then deletes itself and its children.
void CMissionEndMenu::CloseMenu() {
	if (!(this->menuFlags & 0x80000000)) {
		if (this->flags & 0x4000000) {
			this->ConfirmPad();
		}
		CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->creatorId);
		if (owner != NULL) {
			owner->menuEntry = this->cursor;
			if (!(this->menuFlags & 0x40000000)) {
				owner->ForgetPart(0x13);
				owner->windowFlags |= 0x40000000;
			}
		}
		this->menuFlags |= 0x80000000;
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
	playSound(eSFXFILE_SYS, 3, NULL);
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
	playSound(eSFXFILE_SYS, 3, NULL);
}

// Address: 0x000743C0
// Status: matching
// Marks the menu as closed by its owner (0x40000000) and closes it.
void CMissionEndMenu::CloseFromOwner() {
	this->menuFlags |= 0x40000000;
	this->CloseMenu();
}

// Address: 0x000743D0
// Status: matching
// Deletes the object with the id 0x1164 (the one 0x00074680 makes), closes the
// menu if that did not happen yet and undoes the call of
// SetMenuOpen the constructor makes.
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
// Reads the pad in state 3. A and start close the menu, B and back only start the 420 frames again. With flag
// 1 the d-pad and the left stick move the cursor; a held direction repeats after 15 frames, each time one
// frame sooner down to 10. repeats 0, 1, 4 and 5 are d-pad up and down and stick up and down; a count of -1
// is a stick at rest.
void CMissionEndMenu::PollPad() {
	UINT pressed = g_inputs[this->controller].pressedButtonMask;
	if (pressed & ePAD_A) {
		playSound(eSFXFILE_SYS, 0, NULL);
		this->stateFrames = 0;
		this->CloseMenu();
		return;
	}
	if (pressed & ePAD_START) {
		playSound(eSFXFILE_SYS, 0, NULL);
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
	if (this->flags & 1) {
		if (pressed & ePAD_UP) {
			this->CursorUp();
		}
		if (g_inputs[this->controller].heldButtonMask & ePAD_UP) {
			if (++this->repeats[0].count > this->repeats[0].delay) {
				this->CursorUp();
				int lim = this->repeats[0].delay - 1;
				this->repeats[0].count = 0;
				this->repeats[0].delay = lim;
				if (this->repeats[0].delay < 10) {
					this->repeats[0].delay = 10;
				}
			}
		} else {
			this->repeats[0].count = 0;
			this->repeats[0].delay = 15;
		}
		if (g_inputs[this->controller].lStickY <= -0.5f) {
			if (this->repeats[4].count == -1) {
				this->repeats[4].count = 0;
				this->CursorUp();
			} else if (++this->repeats[4].count > this->repeats[4].delay) {
				this->CursorUp();
				int lim = this->repeats[4].delay - 1;
				this->repeats[4].count = 0;
				this->repeats[4].delay = lim;
				if (this->repeats[4].delay < 10) {
					this->repeats[4].delay = 10;
				}
			}
		} else {
			this->repeats[4].count = -1;
			this->repeats[4].delay = 15;
		}
		if (g_inputs[this->controller].pressedButtonMask & ePAD_DOWN) {
			this->CursorDown();
		}
		if (g_inputs[this->controller].heldButtonMask & ePAD_DOWN) {
			if (++this->repeats[1].count > this->repeats[1].delay) {
				this->CursorDown();
				int lim = this->repeats[1].delay - 1;
				this->repeats[1].count = 0;
				this->repeats[1].delay = lim;
				if (this->repeats[1].delay < 10) {
					this->repeats[1].delay = 10;
				}
			}
		} else {
			this->repeats[1].count = 0;
			this->repeats[1].delay = 15;
		}
		if (g_inputs[this->controller].lStickY >= 0.5f) {
			if (this->repeats[5].count == -1) {
				this->repeats[5].count = 0;
				this->CursorDown();
			} else if (++this->repeats[5].count > this->repeats[5].delay) {
				this->CursorDown();
				int lim = this->repeats[5].delay - 1;
				this->repeats[5].count = 0;
				this->repeats[5].delay = lim;
				if (this->repeats[5].delay < 10) {
					this->repeats[5].delay = 10;
				}
			}
		} else {
			this->repeats[5].count = -1;
			this->repeats[5].delay = 15;
		}
	}
}

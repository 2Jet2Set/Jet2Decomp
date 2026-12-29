/* JSRF Decompilation: JSRF/Menu/CSaveMenu.cpp
CSaveMenu, its states, input and cursor, with the messages of saving and loading. The rest is in SaveMenu.cpp and
Input/Rumble.cpp.
*/

#include <string.h>
#include "../Mission/RacePathManager.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern UINT g_objectCount;

// The vertex shader contexts of CMusashi used by the model drawing code

// Address: 0x00067E90
// Status: matching
void CSaveMenu::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_OPENS;
		break;
	case STATE_OPENS:
		if (IsFadeOver()) {
			SetFadeEndColour(0, 1.0f / 12.0f);
			this->state = STATE_CHOOSES;
		}
		break;
	case STATE_CHOOSES:
		if (this->inputEnabled) {
			InputMenu();
		}
		break;
	case STATE_SAVES:
		if (this->noSaveFile == 1) {
			AllocSaveFile(SOURCE_NEW);
		}
		RecordSlot(this->menus[eSAVEMENU_SLOTS].cursor);
		if (Save()) {
			this->noSaveFile = 0;
			SetSlotsUsed(SOURCE_FILE);
			ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_SAVED], -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
		} else {
			ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_SAVEFAILED], -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
		}
		this->state = STATE_MESSAGE;
		this->counter++;
		break;
	case STATE_LOADS:
		if (!LoadSlot(this->menus[eSAVEMENU_SLOTS].cursor)) {
			ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_LOADED], 0x78, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
			g_lpActMan->SetGlobal(eGLOBAL_GAMELOADED, 1);
			for (int i = 0; i < 4; i++) {
				g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i), -1);
			}
			this->state = STATE_LOADED;
			this->counter++;
		} else {
			ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_CANTLOAD], -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
			this->state = STATE_MESSAGE;
			this->counter++;
		}
		break;
	case STATE_MESSAGE:
		if (IsMessageBoxAbsent()) {
			this->state = STATE_CHOOSES;
		}
		break;
	case 6:
		if (IsMessageBoxAbsent()) {
			ShowMenu(eSAVEMENU_SLOTS, FALSE);
			this->current = eSAVEMENU_MEDIA;
			ShowMenu(eSAVEMENU_MEDIA, TRUE);
			this->menus[this->current].cursor = 0;
			while (this->lists[this->current][this->menus[this->current].cursor].enabled == FALSE) {
				this->menus[this->current].cursor++;
			}
			this->state = STATE_CHOOSES;
		}
		break;
	case STATE_LOADED:
		if (IsMessageBoxAbsent()) {
			this->state = STATE_CLOSES;
			SetFadeEndColour(0xFF000000, 1.0f / 12.0f);
		}
		break;
	case STATE_CLOSES:
		if (IsFadeOver()) {
			SetFadeEndColour(0, 1.0f / 12.0f);
			for (int i = 0; i < 3; i++) {
				if (this->children[i] > 0) {
					CActBase * child = g_lpActMan->GetAction(this->children[i]);
					if (child != NULL) {
						child->SetDelete(child);
						child->SetDeleteChild(child->m_lpChild);
					}
					this->children[i] = (eACTID)0;
				}
			}
			SetDelete(this);
			SetDeleteChild(this->m_lpChild);
		}
		break;
	}
}

// Address: 0x000681C0
// Status: matching
void CreateSaveMenu(int mode, void * headers) {
	if (g_lpActMan->GetAction(eACTID_SAVEMENU) == NULL) {
		new CSaveMenu(g_lpActMan->GetAction(eACTID_ACTSEQUENCE), eACTID_SAVEMENU, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), mode,
			(SXboxSaveInfoHeader *)headers);
	}
}

// Address: 0x00068250
// Status: matching
// Confirms the item under the cursor of the current menu.
void CSaveMenu::ConfirmItem() {
	char text[0x100];
	char name[0x40];
	CActBase * child;
	switch (this->current) {
	case eSAVEMENU_CONFIRM:
		child = g_lpActMan->GetAction(this->children[eSAVEMENU_CONFIRM]);
		if (child != NULL) {
			((CSaveConfirmMenu *)child)->SetMessage(-1);
		}
		if (this->menus[this->current].cursor == 0) {
			if (this->mode == eSAVEMODE_SAVE) {
				int item = this->menus[eSAVEMENU_MEDIA].cursor;
				if (item == 0) {
					ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_SAVING], -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
					this->state = STATE_SAVES;
				} else {
					int header = item - 1;
					// not reached, as only the hard disk can be chosen: Nop3Arg does nothing and leaves name unset
					g_XboxSaveManager.Nop3Arg(header, (int)this->headers[header].saveName, name);
					wsprintf(text, ioMessages[g_Language.Get()][eIOMESSAGE_SAVINGTOUNIT], name);
					ShowMessage(text, -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
					this->state = STATE_SAVES;
				}
				this->counter = 0;
			} else {
				ShowMessage(ioMessages[g_Language.Get()][eIOMESSAGE_LOADING], -1, eMESSAGEFLAG_STARTCLOSES | eMESSAGEFLAG_ACLOSES, -1);
				this->state = STATE_LOADS;
				this->counter = 0;   // set in each arm: once behind them it compiles differently
			}
		}
		ShowMenu(this->current, FALSE);
		this->current = eSAVEMENU_SLOTS;
		break;
	case eSAVEMENU_SLOTS:
		this->current = this->lists[eSAVEMENU_SLOTS][this->menus[eSAVEMENU_SLOTS].cursor].next;
		this->menus[this->current].cursor = 1;
		ShowMenu(this->current, TRUE);
		child = g_lpActMan->GetAction(this->children[eSAVEMENU_CONFIRM]);
		if (child != NULL) {
			if (this->mode == eSAVEMODE_SAVE) {
				if (this->slots[this->menus[eSAVEMENU_SLOTS].cursor].used == TRUE) {
					((CSaveConfirmMenu *)child)->SetMessage(eSAVETEXT_OVERWRITE);
				} else {
					((CSaveConfirmMenu *)child)->SetMessage(eSAVETEXT_CREATENEW);
				}
			} else {
				((CSaveConfirmMenu *)child)->SetMessage(eSAVETEXT_LOADTHIS);
			}
		}
		break;
	case eSAVEMENU_MEDIA:
		if (this->headers[GetHeaderIndex(this->menus[eSAVEMENU_MEDIA].cursor)].signState > 0) {
			this->noSaveFile = 0;
			AllocSaveFile(SOURCE_FILE);
		} else {
			this->noSaveFile = 1;
			SetSlotsUsed(SOURCE_NEW);
		}
		ShowMenu(this->current, FALSE);
		this->current = this->lists[eSAVEMENU_MEDIA][this->menus[eSAVEMENU_MEDIA].cursor].next;
		ShowMenu(this->current, TRUE);
		FillSlotMenu(this->noSaveFile);
		this->menus[this->current].cursor = 0;
		if (this->mode == eSAVEMODE_LOAD) {
			while (this->lists[eSAVEMENU_SLOTS][this->menus[this->current].cursor].enabled == FALSE) {
				this->menus[this->current].cursor++;
			}
		}
		break;
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
}

// Address: 0x00068570
// Status: matching
// Cancel: closes the confirmation menu, or leaves the save menu.
void CSaveMenu::CancelMenu() {
	switch (this->current) {
	case eSAVEMENU_CONFIRM:
		ShowMenu(eSAVEMENU_CONFIRM, FALSE);
		this->current = eSAVEMENU_SLOTS;
		break;
	case eSAVEMENU_MEDIA:
		this->state = STATE_CLOSES;
		SetFadeEndColour(0xFF000000, 1.0f / 12.0f);
		break;
	case eSAVEMENU_SLOTS:
		this->state = STATE_CLOSES;
		SetFadeEndColour(0xFF000000, 1.0f / 12.0f);
		break;
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
}

// Whether the cursor can stand on an item
static inline BOOL itemEnabled(SaveMenuItem & item) {
	return item.enabled;
}

// Address: 0x000685E0
// Status: matching
// To the item above in the menu of the places, or to the previous enabled slot. When no other enabled place
// lies that way, the search goes on to the right from the neighbour.
void CSaveMenu::MoveCursorUp() {
	switch (this->current) {
	case eSAVEMENU_SLOTS: {
		SaveMenuList * menus = this->menus;
		int c = menus[eSAVEMENU_SLOTS].cursor;
		if (--c < 0) {
			c = menus[eSAVEMENU_SLOTS].count - 1;
		}
		while (this->lists[eSAVEMENU_SLOTS][c].enabled == FALSE) {
			if (--c < 0) {
				c = menus[eSAVEMENU_SLOTS].count - 1;
			}
		}
		menus[eSAVEMENU_SLOTS].cursor = c;
		break;
	}
	case eSAVEMENU_MEDIA: {
		SaveMenuItem * items = this->lists[eSAVEMENU_MEDIA];
		SaveMenuList * menus = this->menus;
		int start = menus[eSAVEMENU_MEDIA].cursor;
		int n = items[start].link[eITEMLINK_UP];
		while (!itemEnabled(items[n])) {
			n = items[n].link[eITEMLINK_UP];
		}
		if (n != start) {
			menus[eSAVEMENU_MEDIA].cursor = n;
			return;
		}
		int k = items[n != 0 ? items[start].link[eITEMLINK_UP] : 2].link[eITEMLINK_RIGHT];
		while (!itemEnabled(items[k])) {
			k = items[k].link[eITEMLINK_RIGHT];
			if (n != 0) {
				if (k == items[start].link[eITEMLINK_UP]) {
					goto keep;
				}
			} else if (k == items[2].link[eITEMLINK_RIGHT]) {
				goto keep;
			}
		}
		if (k != -1) {
			menus[eSAVEMENU_MEDIA].cursor = k;
			return;
		}
	keep:
		menus[eSAVEMENU_MEDIA].cursor = n;
		break;
	}
	}
}

// Address: 0x000686D0
// Status: matching
void CSaveMenu::MoveCursorDown() {
	switch (this->current) {
	case eSAVEMENU_SLOTS: {
		SaveMenuList * menus = this->menus;
		int c = menus[eSAVEMENU_SLOTS].cursor;
		if (++c >= menus[eSAVEMENU_SLOTS].count) {
			c = 0;
		}
		while (this->lists[eSAVEMENU_SLOTS][c].enabled == FALSE) {
			if (++c >= menus[eSAVEMENU_SLOTS].count) {
				c = 0;
			}
		}
		menus[eSAVEMENU_SLOTS].cursor = c;
		break;
	}
	case eSAVEMENU_MEDIA: {
		SaveMenuItem * items = this->lists[eSAVEMENU_MEDIA];
		SaveMenuList * menus = this->menus;
		int start = menus[eSAVEMENU_MEDIA].cursor;
		int n = items[start].link[eITEMLINK_DOWN];
		while (!itemEnabled(items[n])) {
			n = items[n].link[eITEMLINK_DOWN];
		}
		if (n != start) {
			menus[eSAVEMENU_MEDIA].cursor = n;
			return;
		}
		int k = items[n != 0 ? items[start].link[eITEMLINK_DOWN] : 2].link[eITEMLINK_RIGHT];
		while (!itemEnabled(items[k])) {
			k = items[k].link[eITEMLINK_RIGHT];
			if (n != 0) {
				if (k == items[start].link[eITEMLINK_UP]) {
					goto keep;
				}
			} else if (k == items[2].link[eITEMLINK_RIGHT]) {
				goto keep;
			}
		}
		if (k != -1) {
			menus[eSAVEMENU_MEDIA].cursor = k;
			return;
		}
	keep:
		menus[eSAVEMENU_MEDIA].cursor = n;
		break;
	}
	}
}

// Address: 0x000687D0
// Status: matching
void CSaveMenu::MoveCursorLeft() {
	switch (this->current) {
	case eSAVEMENU_CONFIRM:
		this->menus[this->current].cursor--;
		if (this->menus[this->current].cursor < 0) {
			this->menus[this->current].cursor = this->menus[this->current].count - 1;
		}
		break;
	case eSAVEMENU_MEDIA: {
		SaveMenuItem * items = this->lists[eSAVEMENU_MEDIA];
		SaveMenuList * menus = this->menus;
		int start = menus[eSAVEMENU_MEDIA].cursor;
		int n = items[start].link[eITEMLINK_LEFT];
		while (!itemEnabled(items[n])) {
			n = items[n].link[eITEMLINK_LEFT];
		}
		if (n != start) {
			menus[eSAVEMENU_MEDIA].cursor = n;
			return;
		}
		int k = items[n != 0 ? items[start].link[eITEMLINK_UP] : 2].link[eITEMLINK_LEFT];
		while (!itemEnabled(items[k])) {
			k = items[k].link[eITEMLINK_RIGHT];
			if (n != 0) {
				if (k == items[start].link[eITEMLINK_LEFT]) {
					goto keep;
				}
			} else if (k == items[2].link[eITEMLINK_LEFT]) {
				goto keep;
			}
		}
		if (k != -1) {
			menus[eSAVEMENU_MEDIA].cursor = k;
			return;
		}
	keep:
		menus[eSAVEMENU_MEDIA].cursor = n;
		break;
	}
	}
}

// Address: 0x000688B0
// Status: matching
void CSaveMenu::MoveCursorRight() {
	switch (this->current) {
	case eSAVEMENU_CONFIRM:
		this->menus[this->current].cursor++;
		if (this->menus[this->current].cursor > this->menus[this->current].count - 1) {
			this->menus[this->current].cursor = 0;
		}
		break;
	case eSAVEMENU_MEDIA: {
		SaveMenuItem * items = this->lists[eSAVEMENU_MEDIA];
		SaveMenuList * menus = this->menus;
		int start = menus[eSAVEMENU_MEDIA].cursor;
		int n = items[start].link[eITEMLINK_RIGHT];
		while (!itemEnabled(items[n])) {
			n = items[n].link[eITEMLINK_RIGHT];
		}
		if (n != start) {
			menus[eSAVEMENU_MEDIA].cursor = n;
			return;
		}
		int k = items[n != 0 ? items[start].link[eITEMLINK_UP] : 8].link[eITEMLINK_RIGHT];
		while (!itemEnabled(items[k])) {
			k = items[k].link[eITEMLINK_RIGHT];
			if (n != 0) {
				if (k == items[start].link[eITEMLINK_UP]) {
					goto keep;
				}
			} else if (k == items[8].link[eITEMLINK_RIGHT]) {
				goto keep;
			}
		}
		if (k != -1) {
			menus[eSAVEMENU_MEDIA].cursor = k;
			return;
		}
	keep:
		menus[eSAVEMENU_MEDIA].cursor = n;
		break;
	}
	}
}

// Whether any of the four pads has a button of mask pressed or held, or its stick pushed
// Quality: stand-in (a static __forceinline helper; a macro that ends in `? TRUE : FALSE` gives the bytes and takes the helper's copy out of the fold)
static __forceinline BOOL anyPressed(UINT mask) {
	return (g_inputs[0].pressedButtonMask & mask) || (g_inputs[1].pressedButtonMask & mask) ||
	       (g_inputs[2].pressedButtonMask & mask) || (g_inputs[3].pressedButtonMask & mask);
}
// Quality: stand-in (as anyPressed)
static __forceinline BOOL anyHeld(UINT mask) {
	return (g_inputs[0].heldButtonMask & mask) || (g_inputs[1].heldButtonMask & mask) ||
	       (g_inputs[2].heldButtonMask & mask) || (g_inputs[3].heldButtonMask & mask);
}
#define ANY_STICK(field, cond) ((g_inputs[0].field cond) || (g_inputs[1].field cond) || 	(g_inputs[2].field cond) || (g_inputs[3].field cond))

// Address: 0x000689A0
// Status: matching
// The input of the load screen, from any pad. A held direction repeats after delay frames, one sooner each
// time down to 10.
void CSaveMenu::InputLoad() {
	UINT i;
	if (anyPressed(ePAD_A)) {
		ConfirmItem();
		for (i = 0; i < 4; i++) {
			if (g_inputs[i].pressedButtonMask & (ePAD_A | ePAD_START)) {
				goto found;
			}
		}
		return;
	}
	if (anyPressed(ePAD_START)) {
		ConfirmItem();
		for (i = 0; i < 4; i++) {
			if (g_inputs[i].pressedButtonMask & (ePAD_A | ePAD_START)) {
				goto found;
			}
		}
		return;
	}
	if (anyPressed(ePAD_B)) {
		CancelMenu();
		return;
	}
	if (anyPressed(ePAD_BACK)) {
		CancelMenu();
		return;
	}

	if (anyPressed(ePAD_UP)) {
		MoveCursorUp();
		return;
	}
	if (anyHeld(ePAD_UP)) {
		if (++this->repeat[eREPEAT_UP].count > this->repeat[eREPEAT_UP].delay) {
			MoveCursorUp();
			this->repeat[eREPEAT_UP].count = 0;
			if (--this->repeat[eREPEAT_UP].delay < 10) {
				this->repeat[eREPEAT_UP].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_UP].count = 0;
		this->repeat[eREPEAT_UP].delay = 15;
	}
	if (ANY_STICK(lStickY, <= -0.5f)) {
		if (this->repeat[eREPEAT_STICKUP].count == -1) {
			this->repeat[eREPEAT_STICKUP].count = 0;
			MoveCursorUp();
			return;
		}
		if (++this->repeat[eREPEAT_STICKUP].count > this->repeat[eREPEAT_STICKUP].delay) {
			MoveCursorUp();
			this->repeat[eREPEAT_STICKUP].count = 0;
			if (--this->repeat[eREPEAT_STICKUP].delay < 10) {
				this->repeat[eREPEAT_STICKUP].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKUP].count = -1;
		this->repeat[eREPEAT_STICKUP].delay = 15;
	}

	if (anyPressed(ePAD_DOWN)) {
		MoveCursorDown();
		return;
	}
	if (anyHeld(ePAD_DOWN)) {
		if (++this->repeat[eREPEAT_DOWN].count > this->repeat[eREPEAT_DOWN].delay) {
			MoveCursorDown();
			this->repeat[eREPEAT_DOWN].count = 0;
			if (--this->repeat[eREPEAT_DOWN].delay < 10) {
				this->repeat[eREPEAT_DOWN].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_DOWN].count = 0;
		this->repeat[eREPEAT_DOWN].delay = 15;
	}
	if (ANY_STICK(lStickY, >= 0.5f)) {
		if (this->repeat[eREPEAT_STICKDOWN].count == -1) {
			this->repeat[eREPEAT_STICKDOWN].count = 0;
			MoveCursorDown();
			return;
		}
		if (++this->repeat[eREPEAT_STICKDOWN].count > this->repeat[eREPEAT_STICKDOWN].delay) {
			MoveCursorDown();
			this->repeat[eREPEAT_STICKDOWN].count = 0;
			if (--this->repeat[eREPEAT_STICKDOWN].delay < 10) {
				this->repeat[eREPEAT_STICKDOWN].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKDOWN].count = -1;
		this->repeat[eREPEAT_STICKDOWN].delay = 15;
	}

	if (anyPressed(ePAD_LEFT)) {
		MoveCursorLeft();
		return;
	}
	if (anyHeld(ePAD_LEFT)) {
		if (++this->repeat[eREPEAT_LEFT].count > this->repeat[eREPEAT_LEFT].delay) {
			MoveCursorLeft();
			this->repeat[eREPEAT_LEFT].count = 0;
			if (--this->repeat[eREPEAT_LEFT].delay < 10) {
				this->repeat[eREPEAT_LEFT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_LEFT].count = 0;
		this->repeat[eREPEAT_LEFT].delay = 15;
	}
	if (ANY_STICK(lStickX, <= -0.5f)) {
		if (this->repeat[eREPEAT_STICKLEFT].count == -1) {
			this->repeat[eREPEAT_STICKLEFT].count = 0;
			MoveCursorLeft();
			return;
		}
		if (++this->repeat[eREPEAT_STICKLEFT].count > this->repeat[eREPEAT_STICKLEFT].delay) {
			MoveCursorLeft();
			this->repeat[eREPEAT_STICKLEFT].count = 0;
			if (--this->repeat[eREPEAT_STICKLEFT].delay < 10) {
				this->repeat[eREPEAT_STICKLEFT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKLEFT].count = -1;
		this->repeat[eREPEAT_STICKLEFT].delay = 15;
	}

	if (anyPressed(ePAD_RIGHT)) {
		MoveCursorRight();
		return;
	}
	if (anyHeld(ePAD_RIGHT)) {
		if (++this->repeat[eREPEAT_RIGHT].count > this->repeat[eREPEAT_RIGHT].delay) {
			MoveCursorRight();
			this->repeat[eREPEAT_RIGHT].count = 0;
			if (--this->repeat[eREPEAT_RIGHT].delay < 10) {
				this->repeat[eREPEAT_RIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_RIGHT].count = 0;
		this->repeat[eREPEAT_RIGHT].delay = 15;
	}
	if (ANY_STICK(lStickX, >= 0.5f)) {
		if (this->repeat[eREPEAT_STICKRIGHT].count == -1) {
			this->repeat[eREPEAT_STICKRIGHT].count = 0;
			MoveCursorRight();
			return;
		}
		if (++this->repeat[eREPEAT_STICKRIGHT].count > this->repeat[eREPEAT_STICKRIGHT].delay) {
			MoveCursorRight();
			this->repeat[eREPEAT_STICKRIGHT].count = 0;
			if (--this->repeat[eREPEAT_STICKRIGHT].delay < 10) {
				this->repeat[eREPEAT_STICKRIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKRIGHT].count = -1;
		this->repeat[eREPEAT_STICKRIGHT].delay = 15;
	}
	return;
found:
	g_activeController = i;
}

// Address: 0x00069040
// Status: matching
// Menu input from the active controller only (save mode).
void CSaveMenu::InputSave() {
	if (g_activeControllerInput.pressedButtonMask & ePAD_A) {
		ConfirmItem();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_START) {
		ConfirmItem();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_B) {
		CancelMenu();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_BACK) {
		CancelMenu();
		return;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_UP) {
		MoveCursorUp();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		if (++this->repeat[eREPEAT_UP].count > this->repeat[eREPEAT_UP].delay) {
			MoveCursorUp();
			this->repeat[eREPEAT_UP].count = 0;
			if (--this->repeat[eREPEAT_UP].delay < 10) {
				this->repeat[eREPEAT_UP].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_UP].count = 0;
		this->repeat[eREPEAT_UP].delay = 15;
	}
	if (g_activeControllerInput.lStickY <= -0.5f) {
		if (this->repeat[eREPEAT_STICKUP].count == -1) {
			this->repeat[eREPEAT_STICKUP].count = 0;
			MoveCursorUp();
			return;
		}
		if (++this->repeat[eREPEAT_STICKUP].count > this->repeat[eREPEAT_STICKUP].delay) {
			MoveCursorUp();
			this->repeat[eREPEAT_STICKUP].count = 0;
			if (--this->repeat[eREPEAT_STICKUP].delay < 10) {
				this->repeat[eREPEAT_STICKUP].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKUP].count = -1;
		this->repeat[eREPEAT_STICKUP].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_DOWN) {
		MoveCursorDown();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		if (++this->repeat[eREPEAT_DOWN].count > this->repeat[eREPEAT_DOWN].delay) {
			MoveCursorDown();
			this->repeat[eREPEAT_DOWN].count = 0;
			if (--this->repeat[eREPEAT_DOWN].delay < 10) {
				this->repeat[eREPEAT_DOWN].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_DOWN].count = 0;
		this->repeat[eREPEAT_DOWN].delay = 15;
	}
	if (g_activeControllerInput.lStickY >= 0.5f) {
		if (this->repeat[eREPEAT_STICKDOWN].count == -1) {
			this->repeat[eREPEAT_STICKDOWN].count = 0;
			MoveCursorDown();
			return;
		}
		if (++this->repeat[eREPEAT_STICKDOWN].count > this->repeat[eREPEAT_STICKDOWN].delay) {
			MoveCursorDown();
			this->repeat[eREPEAT_STICKDOWN].count = 0;
			if (--this->repeat[eREPEAT_STICKDOWN].delay < 10) {
				this->repeat[eREPEAT_STICKDOWN].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKDOWN].count = -1;
		this->repeat[eREPEAT_STICKDOWN].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
		MoveCursorLeft();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		if (++this->repeat[eREPEAT_LEFT].count > this->repeat[eREPEAT_LEFT].delay) {
			MoveCursorLeft();
			this->repeat[eREPEAT_LEFT].count = 0;
			if (--this->repeat[eREPEAT_LEFT].delay < 10) {
				this->repeat[eREPEAT_LEFT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_LEFT].count = 0;
		this->repeat[eREPEAT_LEFT].delay = 15;
	}
	if (g_activeControllerInput.lStickX <= -0.5f) {
		if (this->repeat[eREPEAT_STICKLEFT].count == -1) {
			this->repeat[eREPEAT_STICKLEFT].count = 0;
			MoveCursorLeft();
			return;
		}
		if (++this->repeat[eREPEAT_STICKLEFT].count > this->repeat[eREPEAT_STICKLEFT].delay) {
			MoveCursorLeft();
			this->repeat[eREPEAT_STICKLEFT].count = 0;
			if (--this->repeat[eREPEAT_STICKLEFT].delay < 10) {
				this->repeat[eREPEAT_STICKLEFT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKLEFT].count = -1;
		this->repeat[eREPEAT_STICKLEFT].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
		MoveCursorRight();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		if (++this->repeat[eREPEAT_RIGHT].count > this->repeat[eREPEAT_RIGHT].delay) {
			MoveCursorRight();
			this->repeat[eREPEAT_RIGHT].count = 0;
			if (--this->repeat[eREPEAT_RIGHT].delay < 10) {
				this->repeat[eREPEAT_RIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_RIGHT].count = 0;
		this->repeat[eREPEAT_RIGHT].delay = 15;
	}
	if (g_activeControllerInput.lStickX >= 0.5f) {
		if (this->repeat[eREPEAT_STICKRIGHT].count == -1) {
			this->repeat[eREPEAT_STICKRIGHT].count = 0;
			MoveCursorRight();
			return;
		}
		if (++this->repeat[eREPEAT_STICKRIGHT].count > this->repeat[eREPEAT_STICKRIGHT].delay) {
			MoveCursorRight();
			this->repeat[eREPEAT_STICKRIGHT].count = 0;
			if (--this->repeat[eREPEAT_STICKRIGHT].delay < 10) {
				this->repeat[eREPEAT_STICKRIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->repeat[eREPEAT_STICKRIGHT].count = -1;
		this->repeat[eREPEAT_STICKRIGHT].delay = 15;
	}
}

// Address: 0x001FB948
SaveMenuItem g_saveMenuItemTemplate[9] = {
	{ 0, 1, 0, 0xffffffff, { 7, 1, 0, 0 } },
	{ 1, 1, 0, 0xffffffff, { 0, 3, 2, 2 } },
	{ 2, 1, 0, 0xffffffff, { 8, 4, 1, 1 } },
	{ 3, 1, 0, 0xffffffff, { 1, 5, 4, 4 } },
	{ 4, 1, 0, 0xffffffff, { 2, 6, 3, 3 } },
	{ 5, 1, 0, 0xffffffff, { 3, 7, 6, 6 } },
	{ 6, 1, 0, 0xffffffff, { 4, 8, 5, 5 } },
	{ 7, 1, 0, 0xffffffff, { 5, 0, 8, 8 } },
	{ 8, 1, 0, 0xffffffff, { 6, 2, 7, 7 } }
};

// Address: 0x001FBA68
int g_saveMenuHeaderIndices[9] = { 8, 0, 1, 2, 3, 4, 5, 6, 7 };

extern char * saveScreenMessagesJa[11];
// Address: 0x001FBA8C
char * saveScreenMessagesJa[11] = {
	"\220V\213K\203Q\201[\203\200\203f\201[\203^",
	"\203Q\201[\203\200\203f\201[\203^\202P",
	"\203Q\201[\203\200\203f\201[\203^\202Q",
	"\203Q\201[\203\200\203f\201[\203^\202R",
	"\203Q\201[\203\200\203f\201[\203^\202\360\221I\221\360\202\265\202\353",
	"\202\261\202\314\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\267\202\351\202\272",
	"\220V\202\265\202\242\203Q\201[\203\200\203f\201[\203^\202\360\215\354\202\351\202\272",
	"\202\261\202\314\203Q\201[\203\200\203f\201[\203^\202\311\217\343\217\221\202\253\202\267\202\351\202\274",
	"\203`\203\203\203v\203^\201[\201F",
	"\203v\203\214\203C\203W\203J\203\223\201F",
	"\213\363\203L\203u\203\215\203b\203N\220\224\201F%d%s"
};

extern char * saveScreenMessagesEn[11];
// Address: 0x001FBAB8
char * saveScreenMessagesEn[11] = {
	"New Game Data",
	"Game Data 1",
	"Game Data 2",
	"Game Data 3",
	"Pick a Game Data,already",
	"You wanna load this one?",
	"Wanna create a new game data? ",
	"You wanna overwrite this game data?",
	"Chapter:",
	"Play Time:",
	"Free Block Num: %d%s"
};

extern char * saveScreenMessagesFr[11];
// Address: 0x001FBAE4
char * saveScreenMessagesFr[11] = {
	"New File(Fr)",
	"File 1(Fr)",
	"File 2(Fr)",
	"File 3(Fr)",
	"Pick a File,already(Fr)",
	"You wanna load this one?(Fr)",
	"Wanna create a new file?(Fr) ",
	"You wanna overwrite this file?(Fr)",
	"Chapter:(Fr)",
	"Play Time:(Fr)",
	"Free Block Num: %d%s"
};

extern char * saveScreenMessagesDe[11];
// Address: 0x001FBB10
char * saveScreenMessagesDe[11] = {
	"New File(Ger)",
	"File 1(Ger)",
	"File 2(Ger)",
	"File 3(Ger)",
	"Pick a File,already(Ger)",
	"You wanna load this one?(Ger)",
	"Wanna create a new file?(Ger) ",
	"You wanna overwrite this file?(Ger)",
	"Chapter:(Ger)",
	"Play Time:(Ger)",
	"Free Block Num: %d%s"
};

extern char * saveScreenMessagesEs[11];
// Address: 0x001FBB3C
char * saveScreenMessagesEs[11] = {
	"New File(Esp)",
	"File 1(Esp)",
	"File 2(Esp)",
	"File 3(Esp)",
	"Pick a File,already(Esp)",
	"You wanna load this one?(Esp)",
	"Wanna create a new file?(Esp) ",
	"You wanna overwrite this file?(Esp)",
	"Chapter:(Esp)",
	"Play Time:(Esp)",
	"Free Block Num: %d%s"
};

extern char ** saveScreenMessages[5];
// Address: 0x001FBB68
char ** saveScreenMessages[5] = {
	saveScreenMessagesJa,
	saveScreenMessagesEn,
	saveScreenMessagesFr,
	saveScreenMessagesDe,
	saveScreenMessagesEs
};

// Address: 0x001FBB7C
char * ioMessagesJa[15] = {
	"\223\307\202\335\202\261\202\335\222\206\201B",
	"JSRF Game Save Data\202\360\223\307\202\335\202\261\202\337\202\334$n\202\271\202\361\201B$n\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"Xbox \203\201\203\202\203\212\203\206\203j\203b\203g <%s> \202\252$n\216g\227p\222\206\202\311\216\346\202\350\212O\202\263\202\352\202\334\202\265\202\275\201B$n\203t\203@\203C\203\213\202\314\223\307\202\335\202\261\202\335\202\305\226\342\221\350\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B$n\202` \202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"\203Q\201[\203\200\202\360\220V\213K\202\311\225\333\221\266\202\267\202\351\202\275\202\337\202\311\225K\227v$n\202\310\213\363\202\253\203u\203\215\203b\203N\202\252\202\240\202\350\202\334\202\271\202\361\201B$n\203Q\201[\203\200\202\360\225\333\221\266\202\267\202\351\202\311\202\315\201A\202\240\202\306%d\203u\203\215$n\203b\203N\202\314\213\363\202\253\227e\227\312\202\252\225K\227v\202\305\202\267\201B$n\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\225\333\221\266\202\271\202\270\202\311\221\261\202\257\202\351$n\202\251\201A\202a\203{\203^\203\223\202\360\211\237\202\265\202\304\213\363\202\253\203u\203\215\203b\203N$n\202\360\212m\225\333\202\265\202\304\202\255\202\276\202\263\202\242\201B",
	"\203\201\203\202\203\212\203\206\203j\203b\203g\201\203%s\201\204\202\311\225\333\221\266\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\201[\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"\225\333\221\266\222\206\201B",
	"Failed saving.",
	"Failed saving.",
	"\203\215\201[\203h\202\252\217I\202\355\202\350\202\334\202\265\202\275\201B",
	"\203Z\201[\203u\202\252\217I\202\355\202\350\202\334\202\265\202\275\201B$n\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g%d\202\311\220\332\221\261\202\265\222\274$n\202\265\202\304\202\255\202\276\202\263\202\242\201B",
	"\203f\203B\203X\203N\202\311\226\342\221\350\202\252\202\240\202\350\202\334\202\267\201B$n\203f\203B\203X\203N\202\252\202\346\202\262\202\352\202\304\202\242\202\351\202\251\201A\217\235\202\302\202\242$n\202\304\202\242\202\351\211\302\224\\\220\253\202\252\202\240\202\350\202\334\202\267\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263$n\202\242\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g%d\202\311\220\332\221\261\202\265\222\274$n\202\265\201A\202r\202s\202`\202q\202s\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257$n\202\304\202\255\202\276\202\263\202\242\201B",
	"\203O\203\211\203t\203B\203e\203B\201E\203f\201[\203^\202\314\210\352\225\224\202\334\202\275\202\315$n\221S\225\224\202\360\223\307\202\335\202\261\202\337\202\334\202\271\202\361\201B$n\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B"
};

// Address: 0x001FBBB8
char * ioMessagesEn[15] = {
	"Now loading.",
	"Unable to load JSRF Game Save $nData.$nPress the A button to continue.",
	"Xbox \203\201\203\202\203\212\203\206\203j\203b\203g <%s> \202\252\216g\227p\222\206\202\311\216\346\202\350\212O\202\263\202\352\202\334\202\265\202\275\201B$n\203t\203@\203C\203\213\202\314\223\307\202\335\202\261\202\335\202\305\226\342\221\350\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B$n\202` \202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"Insufficient memory. To create a $nnew save game, %d more free blocks $nare required.$nPress the A button to continue $nwithout saving, or press the B $nbutton to try to create free $nblocks of memory.",
	"\203\201\203\202\203\212\203\206\203j\203b\203g<%s>\202\311\225\333\221\266\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\201[\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"saving...",
	"Failed saving.",
	"Failed saving.",
	"Done loading.",
	"Done saving.$nPress the A button to continue.",
	"Please reconnect the controller $nto the controller port %d.",
	"There's a problem with the disc $nyou're using. $nIt may be dirty or damaged.",
	"Please reconnect the controller.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"Unable to load Graffiti. $nPress the A button to continue."
};

// Address: 0x001FBBF4
char * ioMessagesFr[15] = {
	"\203Z\201[\203u\203f\201[\203^\202\360\223\307\202\335\215\236\202\335\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Unable to load the saved data.$nPress A to continue.",
	"Xbox \203\201\203\202\203\212\203\206\203j\203b\203g <%s> \202\252\216g\227p\222\206\202\311\216\346\202\350\212O\202\263\202\352\202\334\202\265\202\275\201B$n\203t\203@\203C\203\213\202\314\223\307\202\335\202\261\202\335\202\305\226\342\221\350\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B$n\202` \202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"Insufficient memory. To create a $nnew save game, %d more free blocks $nare required.$nPress the A button to continue $nwithout saving, or press the $nB button to try to create free $nblocks of memory.",
	"\203\201\203\202\203\212\203\206\203j\203b\203g<%s>\202\311\225\333\221\266\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\201[\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Saving game data. $nPlease don't turn off your Xbox $nconsole.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Done loading.",
	"$n$n$n        Done saving.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"There's a problem with the disc $nyou're using. $nIt may be dirty or damaged.",
	"Please reconnect the controller $nand press START to continue.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"Unable to load Graffiti. $nPress the A button to continue."
};

// Address: 0x001FBC30
char * ioMessagesDe[15] = {
	"\203Z\201[\203u\203f\201[\203^\202\360\223\307\202\335\215\236\202\335\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Unable to load the saved data.$nPress A to continue.",
	"Xbox \203\201\203\202\203\212\203\206\203j\203b\203g <%s> \202\252\216g\227p\222\206\202\311\216\346\202\350\212O\202\263\202\352\202\334\202\265\202\275\201B$n\203t\203@\203C\203\213\202\314\223\307\202\335\202\261\202\335\202\305\226\342\221\350\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B$n\202` \202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"Insufficient memory. To create a $nnew save game, %d more free blocks $nare required.$nPress the A button to continue $nwithout saving, or press the $nB button to try to create free $nblocks of memory.",
	"\203\201\203\202\203\212\203\206\203j\203b\203g<%s>\202\311\225\333\221\266\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\201[\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Saving game data. $nPlease don't turn off your Xbox $nconsole.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Done loading.",
	"$n$n$n        Done saving.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"There's a problem with the disc $nyou're using. $nIt may be dirty or damaged.",
	"Please reconnect the controller $nand press START to continue.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"Unable to load Graffiti. $nPress the A button to continue."
};

// Address: 0x001FBC6C
char * ioMessagesEs[15] = {
	"\203Z\201[\203u\203f\201[\203^\202\360\223\307\202\335\215\236\202\335\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Unable to load the saved data.$nPress A to continue.",
	"Xbox \203\201\203\202\203\212\203\206\203j\203b\203g <%s> \202\252\216g\227p\222\206\202\311\216\346\202\350\212O\202\263\202\352\202\334\202\265\202\275\201B$n\203t\203@\203C\203\213\202\314\223\307\202\335\202\261\202\335\202\305\226\342\221\350\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B$n\202` \202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B",
	"Insufficient memory. To create a $nnew save game, %d more free blocks $nare required.$nPress the A button to continue $nwithout saving, or press the $nB button to try to create free $nblocks of memory.",
	"\203\201\203\202\203\212\203\206\203j\203b\203g<%s>\202\311\225\333\221\266\222\206\202\305\202\267\201B$n\203\201\203\202\203\212\203\206\203j\203b\203g\202\342\203R\203\223\203g\203\215\201[\203\211\201[\202\360\216\346\202\350\212O\202\263\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B",
	"Saving game data. $nPlease don't turn off your Xbox $nconsole.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Failed saving.",
	"$n$n$n        Done loading.",
	"$n$n$n        Done saving.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"There's a problem with the disc $nyou're using. $nIt may be dirty or damaged.",
	"Please reconnect the controller $nand press START to continue.",
	"Please reconnect the controller $nto the controller port %d and $npress START to continue.",
	"Unable to load Graffiti. $nPress the A button to continue."
};

extern char * ioMessagesJa[15];
extern char * ioMessagesEn[15];
extern char * ioMessagesFr[15];
extern char * ioMessagesDe[15];
extern char * ioMessagesEs[15];
// Address: 0x001FBCA8
char ** ioMessages[5] = {
	ioMessagesJa,
	ioMessagesEn,
	ioMessagesFr,
	ioMessagesDe,
	ioMessagesEs
};

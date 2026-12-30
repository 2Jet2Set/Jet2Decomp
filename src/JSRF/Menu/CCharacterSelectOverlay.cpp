/* JSRF Decompilation: JSRF/Menu/CCharacterSelectOverlay.cpp
CCharacterSelectOverlay, the choice of a character in a mission.
*/

#include "CCharacterSelectOverlay.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../SharedTables.hpp"


// Address: 0x0011B450
// Status: matching
CCharacterSelectOverlay::CCharacterSelectOverlay(CActBase * lpParent, eACTID ActID, eACTFLAG Flags) :
	CActBase(lpParent, ActID, Flags) {
	this->state = STATE_NEW;
	this->unused_0x48 = 0;
	g_lpActMan->SetGlobal(eGLOBAL_CHARACTERSELECTRESULT, 0);
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->portrait = g_charPortraitIds[g_lpActMan->GetGlobal(eGLOBAL_CHARID_P1)];
	this->InitCells();
	this->cursor = 0;
	for (int i = 0; i < 24; i++) {
		if (this->cells[i].id == this->portrait) {
			if (this->cells[i].unlocked != 0) {
				this->cursor = i;
				goto found;
			}
			break;
		}
	}
	this->cursor = 0;
	while (this->cells[this->cursor].unlocked != 1) {
		this->cursor++;
	}
found:
	g_lpActMan->SetGlobal(eGLOBAL_SELECTEDCHARID, this->cursor);
	for (int i = 0; i < 10; i++) {
		this->repeat[i].count = 0;
		this->repeat[i].delay = 15;
	}
	this->repeat[eREPEAT_STICKUP].count = -1;
	this->repeat[eREPEAT_STICKDOWN].count = -1;
	for (int i = 0; i < 24; i++) {
		this->portraits[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 214 + i);
		if (this->portraits[i] != NULL) {
			SET_MODEL_FLAG(this->portraits[i], eMODELFLAG_LIT, TRUE);
		}
	}
	for (int i = 0; i < 7; i++) {
		this->stats[i] = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 24 + i);
		if (this->stats[i] != NULL) {
			SET_MODEL_FLAG(this->stats[i], eMODELFLAG_LIT, TRUE);
		}
	}
	this->frame = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 23);
	if (this->frame != NULL) {
		SET_MODEL_FLAG(this->frame, eMODELFLAG_LIT, TRUE);
	}
	this->values = (float *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_TABLE, 0);
	SetFadeStartColour(0xFF000000);
	SetFadeEndColour(0, 1.0f / 12.0f);
}

// Address: 0x0011AC40
// Status: matching
// Only the vtable store and the base destructor.
CCharacterSelectOverlay::~CCharacterSelectOverlay() {
}

// Address: 0x0011B660
// Status: matching
// CCharacterSelectOverlay::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0011BA00
// Status: matching
void CCharacterSelectOverlay::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_STARTS;
	case STATE_WAITS_FOR_FADE:
		if (IsFadeOver()) {
			this->state = STATE_STARTS;
		}
		break;
	case STATE_STARTS:
		this->state = STATE_READS_INPUT;
		break;
	case STATE_READS_INPUT:
		if (g_inputs[g_activeController].connected == 0) {
			showReconnectNMessage(g_activeController);
			this->state = STATE_PAD_MISSING;
		} else {
			this->ReadInput();
		}
		break;
	case STATE_PAD_MISSING:
		if (IsMessageBoxAbsent()) {
			this->state = STATE_READS_INPUT;
		}
		break;
	case STATE_CANCEL_FADES:
		if (IsFadeOver()) {
			g_lpActMan->SetGlobal(eGLOBAL_CHARACTERSELECTRESULT, eCHARACTERSELECTRESULT_CANCELLED);
			this->state = STATE_ENDS;
		}
		break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x0011B680
// Status: matching
// A or START takes the character under the cursor, B or BACK fades out if
// eGLOBAL_CHARACTERSELECTCANCEL allows it. The d-pad and the left stick move the cursor and repeat: the first
// step after 15 frames, each next one a frame sooner, down to 10.
void CCharacterSelectOverlay::ReadInput() {
	if (g_activeControllerInput.pressedButtonMask & ePAD_A) {
		this->ConfirmCharacter();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_START) {
		this->ConfirmCharacter();
		return;
	}
	if (g_lpActMan->GetGlobal(eGLOBAL_CHARACTERSELECTCANCEL) == 1) {
		if (g_activeControllerInput.pressedButtonMask & ePAD_B) {
			this->CancelSelect();
			return;
		}
		if (g_activeControllerInput.pressedButtonMask & ePAD_BACK) {
			this->CancelSelect();
			return;
		}
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		this->repeat[eREPEAT_UP].count++;
		if (this->repeat[eREPEAT_UP].count > this->repeat[eREPEAT_UP].delay) {
			int delay = this->repeat[eREPEAT_UP].delay - 1;
			this->repeat[eREPEAT_UP].count = 0;
			this->repeat[eREPEAT_UP].delay = delay;
			if (delay < 10) {
				this->repeat[eREPEAT_UP].delay = 10;
			}
		}
	} else {
		this->repeat[eREPEAT_UP].count = 0;
		this->repeat[eREPEAT_UP].delay = 15;
	}
	if (g_activeControllerInput.lStickY <= -0.5f) {
		if (this->repeat[eREPEAT_STICKUP].count == -1) {
			this->repeat[eREPEAT_STICKUP].count = 0;
		} else {
			this->repeat[eREPEAT_STICKUP].count++;
			if (this->repeat[eREPEAT_STICKUP].count > this->repeat[eREPEAT_STICKUP].delay) {
				int delay = this->repeat[eREPEAT_STICKUP].delay - 1;
				this->repeat[eREPEAT_STICKUP].count = 0;
				this->repeat[eREPEAT_STICKUP].delay = delay;
				if (delay < 10) {
					this->repeat[eREPEAT_STICKUP].delay = 10;
				}
			}
		}
	} else {
		this->repeat[eREPEAT_STICKUP].count = -1;
		this->repeat[eREPEAT_STICKUP].delay = 15;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		this->repeat[eREPEAT_DOWN].count++;
		if (this->repeat[eREPEAT_DOWN].count > this->repeat[eREPEAT_DOWN].delay) {
			int delay = this->repeat[eREPEAT_DOWN].delay - 1;
			this->repeat[eREPEAT_DOWN].count = 0;
			this->repeat[eREPEAT_DOWN].delay = delay;
			if (delay < 10) {
				this->repeat[eREPEAT_DOWN].delay = 10;
			}
		}
	} else {
		this->repeat[eREPEAT_DOWN].count = 0;
		this->repeat[eREPEAT_DOWN].delay = 15;
	}
	if (g_activeControllerInput.lStickY >= 0.5f) {
		if (this->repeat[eREPEAT_STICKDOWN].count == -1) {
			this->repeat[eREPEAT_STICKDOWN].count = 0;
		} else {
			this->repeat[eREPEAT_STICKDOWN].count++;
			if (this->repeat[eREPEAT_STICKDOWN].count > this->repeat[eREPEAT_STICKDOWN].delay) {
				int delay = this->repeat[eREPEAT_STICKDOWN].delay - 1;
				this->repeat[eREPEAT_STICKDOWN].count = 0;
				this->repeat[eREPEAT_STICKDOWN].delay = delay;
				if (delay < 10) {
					this->repeat[eREPEAT_STICKDOWN].delay = 10;
				}
			}
		}
	} else {
		this->repeat[eREPEAT_STICKDOWN].count = -1;
		this->repeat[eREPEAT_STICKDOWN].delay = 15;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
		this->MoveCursorPrev();
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		this->repeat[eREPEAT_LEFT].count++;
		if (this->repeat[eREPEAT_LEFT].count > this->repeat[eREPEAT_LEFT].delay) {
			this->MoveCursorPrev();
			this->repeat[eREPEAT_LEFT].count = 0;
			this->repeat[eREPEAT_LEFT].delay = this->repeat[eREPEAT_LEFT].delay - 1;
			if (this->repeat[eREPEAT_LEFT].delay < 10) {
				this->repeat[eREPEAT_LEFT].delay = 10;
			}
		}
	} else {
		this->repeat[eREPEAT_LEFT].count = 0;
		this->repeat[eREPEAT_LEFT].delay = 15;
	}
	if (g_activeControllerInput.lStickX <= -0.5f) {
		if (this->repeat[eREPEAT_STICKLEFT].count == -1) {
			this->repeat[eREPEAT_STICKLEFT].count = 0;
			this->MoveCursorPrev();
		} else {
			this->repeat[eREPEAT_STICKLEFT].count++;
			if (this->repeat[eREPEAT_STICKLEFT].count > this->repeat[eREPEAT_STICKLEFT].delay) {
				this->MoveCursorPrev();
				this->repeat[eREPEAT_STICKLEFT].count = 0;
				this->repeat[eREPEAT_STICKLEFT].delay = this->repeat[eREPEAT_STICKLEFT].delay - 1;
				if (this->repeat[eREPEAT_STICKLEFT].delay < 10) {
					this->repeat[eREPEAT_STICKLEFT].delay = 10;
				}
			}
		}
	} else {
		this->repeat[eREPEAT_STICKLEFT].count = -1;
		this->repeat[eREPEAT_STICKLEFT].delay = 15;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
		this->MoveCursorNext();
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		this->repeat[eREPEAT_RIGHT].count++;
		if (this->repeat[eREPEAT_RIGHT].count > this->repeat[eREPEAT_RIGHT].delay) {
			this->MoveCursorNext();
			this->repeat[eREPEAT_RIGHT].count = 0;
			this->repeat[eREPEAT_RIGHT].delay = this->repeat[eREPEAT_RIGHT].delay - 1;
			if (this->repeat[eREPEAT_RIGHT].delay < 10) {
				this->repeat[eREPEAT_RIGHT].delay = 10;
			}
		}
	} else {
		this->repeat[eREPEAT_RIGHT].count = 0;
		this->repeat[eREPEAT_RIGHT].delay = 15;
	}
	if (g_activeControllerInput.lStickX >= 0.5f) {
		if (this->repeat[eREPEAT_STICKRIGHT].count == -1) {
			this->repeat[eREPEAT_STICKRIGHT].count = 0;
			this->MoveCursorNext();
		} else {
			this->repeat[eREPEAT_STICKRIGHT].count++;
			if (this->repeat[eREPEAT_STICKRIGHT].count > this->repeat[eREPEAT_STICKRIGHT].delay) {
				this->MoveCursorNext();
				this->repeat[eREPEAT_STICKRIGHT].count = 0;
				this->repeat[eREPEAT_STICKRIGHT].delay = this->repeat[eREPEAT_STICKRIGHT].delay - 1;
				if (this->repeat[eREPEAT_STICKRIGHT].delay < 10) {
					this->repeat[eREPEAT_STICKRIGHT].delay = 10;
				}
			}
		}
	} else {
		this->repeat[eREPEAT_STICKRIGHT].count = -1;
		this->repeat[eREPEAT_STICKRIGHT].delay = 15;
	}
}

// Address: 0x0011AC50
// Status: matching
// Draws the previous, the current and the next unlocked character: a portrait and the name
// each, and for the current one the seven stat bars with their names.
void CCharacterSelectOverlay::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2:
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		return;
	default:
		return;
	}
	switch (this->state) {
	case STATE_READS_INPUT:
	case STATE_PAD_MISSING:
	case STATE_CANCEL_FADES:
		break;
	default:
		return;
	}
	g_pMGameGLInterface->SetDepthBias(-25.0f);
	PushIdentityMatrix();
	TranslateCoord(&this->position);
	PUSH_FRONT_LIGHT(0);
	if (this->frame != NULL) {
		this->frame->Draw(NULL, 0.0f);
	}
	int prev = this->cursor - 1;
	if (prev < 0) {
		prev = 23;
	}
	while (this->cells[prev].unlocked != 1) {
		prev--;
		if (prev < 0) {
			prev = 23;
		}
	}
	CharSelectCell * cell = &this->cells[prev];
	if (this->portraits[cell->id] != NULL) {
		PushMatrix();
		TranslateNegativeCoord(&this->portraits[cell->id]->meshes->placement.position);
		Translate(13.0f, -39.0f, -2.0f);
		TranslateCoord(&this->portraits[cell->id]->meshes->placement.position);
		Scale(0.6f, 0.6f, 1.0f);
		TranslateNegativeCoord(&this->portraits[cell->id]->meshes->placement.position);
		this->portraits[cell->id]->SetPartColour(0xFF323232);
		this->portraits[cell->id]->Draw(NULL, 0.0f);
		this->portraits[cell->id]->SetPartColour(0xFF94FFDB);
		PopMatrix();
	}
	float width = TextStringWidth(0.6f, g_charNames[g_Language.Get()][g_portraitCharIds[cell->id]]) * 0.5f;
	drawText(130.0f - width, 416.0f, 1.1f, 0xFF000064, 0.6f, 0.6f, g_charNames[g_Language.Get()][g_portraitCharIds[cell->id]]);
	if (this->portraits[this->cells[this->cursor].id] != NULL) {
		PushMatrix();
		TranslateNegativeCoord(&this->portraits[this->cells[this->cursor].id]->meshes->placement.position);
		Translate(32.0f, -39.0f, -2.0f);
		this->portraits[this->cells[this->cursor].id]->SetPartColour(0xFF323232);
		this->portraits[this->cells[this->cursor].id]->Draw(NULL, 0.0f);
		this->portraits[this->cells[this->cursor].id]->SetPartColour(0xFF94FFDB);
		PopMatrix();
	}
	for (int i = 0; i < 7; i++) {
		if (this->stats[i] != NULL) {
			PushMatrix();
			TranslateCoord(&this->stats[i]->meshes->placement.position);
			ScaleX(this->values[this->cells[this->cursor].id * 7 + i]);
			TranslateNegativeCoord(&this->stats[i]->meshes->placement.position);
			this->stats[i]->Draw(NULL, 0.0f);
			PopMatrix();
		}
		float offset = (float)i * 16.0f;
		drawText(340.0f, offset + 230.0f, 1.1f, 0xFF000064, 0.53f, 0.53f, g_statNames[g_Language.Get()][i]);
	}
	width = TextStringWidth(0.8f, g_charNames[g_Language.Get()][g_portraitCharIds[this->cells[this->cursor].id]]) * 0.5f;
	drawText(320.0f - width, 416.0f, 1.1f, 0xFF000064, 0.8f, 0.8f, g_charNames[g_Language.Get()][g_portraitCharIds[this->cells[this->cursor].id]]);
	int next = this->cursor + 1;
	if (next >= 24) {
		next = 0;
	}
	while (this->cells[next].unlocked != 1) {
		next++;
		if (next >= 24) {
			next = 0;
		}
	}
	cell = &this->cells[next];
	if (this->portraits[cell->id] != NULL) {
		PushMatrix();
		TranslateNegativeCoord(&this->portraits[cell->id]->meshes->placement.position);
		Translate(51.0f, -39.0f, -2.0f);
		TranslateCoord(&this->portraits[cell->id]->meshes->placement.position);
		Scale(0.6f, 0.6f, 1.0f);
		TranslateNegativeCoord(&this->portraits[cell->id]->meshes->placement.position);
		this->portraits[cell->id]->SetPartColour(0xFF323232);
		this->portraits[cell->id]->Draw(NULL, 0.0f);
		this->portraits[cell->id]->SetPartColour(0xFF94FFDB);
		PopMatrix();
	}
	width = TextStringWidth(0.6f, g_charNames[g_Language.Get()][g_portraitCharIds[cell->id]]) * 0.5f;
	drawText(510.0f - width, 416.0f, 1.1f, 0xFF000064, 0.6f, 0.6f, g_charNames[g_Language.Get()][g_portraitCharIds[cell->id]]);
	g_lightStack.PopPart();
	PopMatrix();
	g_pMGameGLInterface->SetDepthBias(0.0f);
}

// Address: 0x0011B240
// Status: matching
// Copies the cell table and marks the cells of the unlocked characters.
void CCharacterSelectOverlay::InitCells() {
	memcpy(this->cells, g_charSelectCells, sizeof(this->cells));
	for (int i = 0; i < 24; i++) {
		if (g_SaveData.IsCharacterUnlocked(g_portraitCharIds[this->cells[i].id])) {
			this->cells[i].unlocked = 1;
		}
	}
}

// Address: 0x0011B290
// Status: matching
// Confirm: player 1 gets the character under the cursor, and the overlay closes. Nothing happens
// while the character is still loading.
void CCharacterSelectOverlay::ConfirmCharacter() {
	if (g_lpActMan->GetGlobal(eGLOBAL_CHARACTERLOADING) == 0) {
		g_lpActMan->SetGlobal(eGLOBAL_CHARID_P1, g_portraitCharIds[this->cells[this->cursor].id]);
		g_lpActMan->SetGlobal(eGLOBAL_CHARACTERSELECTRESULT, eCHARACTERSELECTRESULT_CONFIRMED);
		this->state = STATE_ENDS;
	}
}

// Address: 0x0011B2F0
// Status: matching
// Cancel: fades out.
void CCharacterSelectOverlay::CancelSelect() {
	if (g_lpActMan->GetGlobal(eGLOBAL_CHARACTERLOADING) == 0) {
		SetFadeEndColour(0xFF000000, (1.0f / 60.0f));
		this->state = STATE_CANCEL_FADES;
	}
}

// Address: 0x0011B330
// Status: matching
// Moves the cursor to the previous unlocked cell.
void CCharacterSelectOverlay::MoveCursorPrev() {
	if (g_lpActMan->GetGlobal(eGLOBAL_CHARACTERLOADING) == 0) {
		this->cursor--;
		if (this->cursor < 0) {
			this->cursor = 23;
		}
		while (this->cells[this->cursor].unlocked != 1) {
			this->cursor--;
			if (this->cursor < 0) {
				this->cursor = 23;
			}
		}
		g_lpActMan->SetGlobal(eGLOBAL_SELECTEDCHARID, this->cursor);
	}
}

// Address: 0x0011B3A0
// Status: matching
// Moves the cursor to the next unlocked cell.
void CCharacterSelectOverlay::MoveCursorNext() {
	if (g_lpActMan->GetGlobal(eGLOBAL_CHARACTERLOADING) == 0) {
		this->cursor++;
		if (this->cursor >= 24) {
			this->cursor = 0;
		}
		while (this->cells[this->cursor].unlocked != 1) {
			this->cursor++;
			if (this->cursor >= 24) {
				this->cursor = 0;
			}
		}
		g_lpActMan->SetGlobal(eGLOBAL_SELECTEDCHARID, this->cursor);
	}
}

// Address: 0x0011B420
// Status: matching
void SetCancelAllowed(int allowed) {
	if (allowed != 0) {
		g_lpActMan->SetGlobal(eGLOBAL_CHARACTERSELECTCANCEL, 1);
		return;
	}
	g_lpActMan->SetGlobal(eGLOBAL_CHARACTERSELECTCANCEL, 0);
}

// Address: 0x00225110
CharSelectCell g_charSelectCells[24] = {
	{ 8, 0, 0, 0, { 3, 1, 20, 4 } },
	{ 1, 0, 0, 0, { 0, 2, 21, 5 } },
	{ 2, 0, 0, 0, { 1, 3, 22, 6 } },
	{ 0, 0, 0, 0, { 2, 0, 19, 7 } },
	{ 3, 0, 0, 0, { 7, 5, 0, 8 } },
	{ 5, 0, 0, 0, { 4, 6, 1, 9 } },
	{ 9, 0, 0, 0, { 5, 7, 2, 10 } },
	{ 4, 0, 0, 0, { 6, 4, 3, 11 } },
	{ 6, 0, 0, 0, { 11, 9, 4, 12 } },
	{ 7, 0, 0, 0, { 8, 10, 5, 13 } },
	{ 10, 0, 0, 0, { 9, 11, 6, 14 } },
	{ 11, 0, 0, 0, { 10, 8, 7, 15 } },
	{ 12, 0, 0, 0, { 15, 13, 8, 16 } },
	{ 13, 0, 0, 0, { 12, 14, 9, 17 } },
	{ 14, 0, 0, 0, { 13, 15, 10, 18 } },
	{ 15, 0, 0, 0, { 14, 12, 11, 19 } },
	{ 16, 0, 0, 0, { 19, 17, 12, 20 } },
	{ 17, 0, 0, 0, { 16, 18, 13, 21 } },
	{ 18, 0, 0, 0, { 17, 19, 14, 22 } },
	{ 20, 0, 0, 0, { 18, 16, 15, 3 } },
	{ 21, 0, 0, 0, { 22, 21, 16, 0 } },
	{ 19, 0, 0, 0, { 20, 22, 17, 1 } },
	{ 22, 0, 0, 0, { 21, 20, 18, 2 } },
	{ 23, 0, 0, 0, { 22, 20, 19, 3 } }
};

// Address: 0x00225410
char * g_statNamesJapanese[7] = {
	"\203X\203^\203~\203i",
	"\202f\203X\203^\203~\203i",
	"\203X\203v\203\214\201[",
	"\203O\203\211\203t\203B\203e\203B",
	"\203J\203\\\203N",
	"\203R\201[\203i\201[",
	"\203O\203\211\203C\203\223\203h"
};

// Address: 0x0022542C
char * g_statNamesEnglish[7] = {
	"STAMINA",
	"G-STAMINA",
	"SPRAY",
	"GRAFFITI",
	"ACCELERATION",
	"CORNERING",
	"GRIND"
};

// Address: 0x00225448
char * g_statNamesGerman[7] = {
	"STAMINA",
	"G-STAMINA",
	"SPRAY",
	"GRAFFITI",
	"ACCELERATION",
	"CORNERING",
	"GRIND"
};

// Address: 0x00225464
char * g_statNamesFrench[7] = {
	"STAMINA",
	"G-STAMINA",
	"SPRAY",
	"GRAFFITI",
	"ACCELERATION",
	"CORNERING",
	"GRIND"
};

// Address: 0x00225480
char * g_statNamesSpanish[7] = {
	"STAMINA",
	"G-STAMINA",
	"SPRAY",
	"GRAFFITI",
	"ACCELERATION",
	"CORNERING",
	"GRIND"
};

// Address: 0x0022549C
char ** g_statNames[5] = {
	g_statNamesJapanese,
	g_statNamesEnglish,
	g_statNamesFrench,
	g_statNamesGerman,
	g_statNamesSpanish
};

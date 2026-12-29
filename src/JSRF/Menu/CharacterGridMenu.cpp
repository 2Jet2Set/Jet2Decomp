/* JSRF Decompilation: JSRF/Menu/CharacterGridMenu.cpp
CCharacterGrid, the character grid of the versus menu, and CGridSprite, its sprites.

The players' cursors move by MoveCursor, which takes the next cell whoever holds it. Of the searches for a
free cell only ClaimStartCell uses one.
*/

#include "CCharacterGridSearch.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00070E30
// Status: matching
CCharacterGrid::CCharacterGrid(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT unused) :
	CDrawBase(lpParent, ActID, ActFlag) {
	LightSettings light;
	memset(&light, 0, sizeof(light));
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	this->state = STATE_START;
	this->m_dwZSort = 0x14;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0;
	g_lightStack.SetBasePart(&light);
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
	for (int i = 0; i < 4; i++) {
		this->ready[i] = 0;
		this->cursorIds[i] = (eACTID)0;
		this->cursorCellId[i] = -1;
		this->cursorCharId[i] = -1;
		this->cursorCell[i] = -1;
	}
	memcpy(this->cells, FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 0), sizeof(this->cells));
	this->positionFiles[0] = FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 1);
	this->positionFiles[1] = FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 2);
	this->positionFiles[2] = FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 3);
	this->UpdateCellUnlocks();
	this->unlockedCount = 0;
	for (int i = 0; i < 24; i++) {
		if (this->cells[i].unlocked != 0) {
			this->unlockedCount++;
		}
	}
	this->quadsCreated = 0;
	this->pulse = 0.0f;
	this->colourA = this->colourR = this->colourG = this->colourB = 100;
	this->pulseSpeed = 1.0f;
}

// Address: 0x00071360
// Status: matching
// CCharacterGrid::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00071040
// Status: matching
CCharacterGrid::~CCharacterGrid() {
	this->ReleaseQuads();
}

// Address: 0x00071CB0
// Status: matching
void CCharacterGrid::Exec0Default() {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	switch (this->state) {
	case STATE_WAIT_MENU:
		if (menu->ShownPage() == eVERSUSPAGE_CHARACTERS) {
			this->state = STATE_INIT;
		}
		break;
	case STATE_START:
		this->state = STATE_WAIT_MENU;
		break;
	case STATE_PICK:
		this->ArePadsConnected();
		if (this->IsEveryPlayerReady()) {
			this->state = STATE_CONFIRM;
			for (int i = 0; i < 4; i++) {
				CGridCursor * cursor = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
				if (cursor != NULL) {
					cursor->SetCellPicked(TRUE);
				}
			}
			this->choice = CHOICE_YES;
		}
		break;
	case STATE_CONFIRM: {
		this->ArePadsConnected();
		this->AdvancePulse();
		BYTE buttons = this->ReadMenuButtons();
		if (buttons & eMENUBUTTON_CONFIRM) {
			switch (this->choice) {
			case CHOICE_YES:
				this->SetCharIdGlobals();
				this->state = STATE_FINISH;
				SetFadeEndColour(0xFF000000, 0.05f);
				this->PlayMenuSound(eSYSSOUND_SET);
				return;
			case CHOICE_NO:
				this->state = STATE_PICK;
				for (int i = 0; i < 4; i++) {
					CGridCursor * cursor = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
					if (cursor != NULL) {
						if (cursor->padLent == 0) {
							cursor->SetCellPicked(FALSE);
						}
						cursor->SetState(CGridCursor::STATE_TAKEN_OVER);
					}
				}
				this->PlayMenuSound(eSYSSOUND_BACK);
				return;
			case CHOICE_GRAFFITI:
				this->state = STATE_WAIT_MENU;
				this->ReleaseQuads();
				menu->RequestPage(eVERSUSPAGE_TAGS);
				this->SetCharIdGlobals();
				for (int i = 0; i < 4; i++) {
					CGridCursor * cursor = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
					this->cursorCell[i] = cursor->GetCell();
					this->cells[this->cursorCell[i]].picked = 0;
					this->ready[i] = 0;
				}
				this->PlayMenuSound(eSYSSOUND_SET);
				return;
			}
		}
		if (buttons & eMENUBUTTON_CANCEL) {
			this->state = STATE_PICK;
			for (int i = 0; i < 4; i++) {
				CGridCursor * cursor = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
				if (cursor != NULL) {
					if (cursor->padLent == 0) {
						cursor->SetCellPicked(FALSE);
					}
					cursor->SetState(CGridCursor::STATE_TAKEN_OVER);
				}
			}
			CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
			if (sound != NULL) {
				sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
			}
		} else if (buttons & eMENUBUTTON_LEFT) {
			if (this->choice > 0) {
				this->choice--;
			} else {
				this->choice = CHOICE_GRAFFITI;
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		} else if (buttons & eMENUBUTTON_RIGHT) {
			if (this->choice < CHOICE_GRAFFITI) {
				this->choice++;
			} else {
				this->choice = CHOICE_YES;
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
		break;
	}
	case STATE_BACK:
		this->state = STATE_WAIT_MENU;
		this->ReleaseQuads();
		menu->RequestPage(eVERSUSPAGE_GAME);
		this->PlayMenuSound(eSYSSOUND_BACK);
		break;
	case STATE_FINISH:
		if (IsFadeOver()) {
			menu->RequestPage(eVERSUSPAGE_MISSION);
		}
		break;
	case STATE_PAD_WAIT: {
		DWORD devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
		UINT pads[4];
		pads[0] = devices & XDEVICE_PORT0_MASK;
		pads[1] = devices & XDEVICE_PORT1_MASK;
		pads[2] = devices & XDEVICE_PORT2_MASK;
		pads[3] = devices & XDEVICE_PORT3_MASK;
		if (pads[this->padWaitPlayer] != 0) {
			this->state = this->stateBeforePadWait;
			for (int i = 0; i < 4; i++) {
				CGridCursor * child = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
				child->SetState(CGridCursor::STATE_TAKEN_OVER);
			}
		}
		break;
	}
	case STATE_INIT:
		this->InitMenu();
		this->state = STATE_PICK;
		break;
	}
}

// Address: 0x00071850
// Status: matching
// Gives each player who has a pad a start cell, then makes the pictures of the unlocked characters, the
// cursors, the labels and the quads.
void CCharacterGrid::InitMenu() {
	this->versusPlayerCount = g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	for (int i = 0; i < 4; i++) {
		this->cursorCell[i] = -1;
		this->ready[i] = 0;
		this->cursorCellId[i] = -1;
		this->cursorCharId[i] = -1;
	}
	for (int i = 0; i < 24; i++) {
		this->cells[i].selectedBy = -1;
		this->cells[i].picked = 0;
	}
	for (UINT i = 0; i < 4; i++) {
		DWORD pad = g_lpActMan->GetGlobal((eGLOBAL)g_playerPadGlobalIds[i]);
		this->hasPad[i] = (pad > 0 && pad < 5) ? 1 : 0;
		this->sharesPad[i] = 0;
	}
	if (this->sharesPad[0] == 0 && this->sharesPad[1] == 0 && this->sharesPad[2] == 0 && this->sharesPad[3] == 0) {
		this->sharedPadOwner = -1;
	} else {
		this->sharedPadOwner = 0;
		while (this->hasPad[this->sharedPadOwner] == 0) {
			this->sharedPadOwner++;
		}
	}
	int rank = 0;
	for (UINT i = 0; i < 4; i++) {
		if (this->cursorCell[i] == -1 && this->hasPad[i] != 0) {
			this->cursorCell[i] = this->ClaimStartCell(rank, i);
			rank++;
		}
	}
	D3DVECTOR scale;
	scale.x = 0.4666f;
	scale.y = 0.4666f;
	scale.z = 0.4666f;
	for (UINT i = 0; i < 24; i++) {
		if (this->cells[i].unlocked != 0) {
			UINT id = this->cells[i].id;
			SpriteTexMatrix source;
			source.values[0] = 1.0f;
			source.values[1] = 0.0f;
			source.values[2] = (float)(id % 11) * 0.087890625f;
			source.values[3] = 0.0f;
			source.values[4] = 1.0f;
			source.values[5] = (float)(id / 11) * 0.087890625f;
			new CGridSprite(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, eSPRITEFILE_GARAGE, 1, 2, -1, &((D3DVECTOR *)this->positionFiles[0])[i], NULL, &scale, &source, 0.0f, 0);
		}
	}
	for (UINT i = 0; i < 4; i++) {
		this->cursorIds[i] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
		if (this->hasPad[i] != 0) {
			new CGridCursor(this, this->cursorIds[i], eACTFLAG_SORTED2, i, this->cursorCell[i], TRUE);
		} else {
			new CGridCursor(this, this->cursorIds[i], eACTFLAG_SORTED2, i, this->cursorCell[i], FALSE);
		}
	}
	new CGridSprite(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, eSPRITEFILE_GARAGE, 1, 0, -1, NULL, NULL, NULL, NULL, 0.0f, 0);
	for (UINT i = 0; i < 4; i++) {
		new CGridLabel(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, i, this->cursorIds[i]);
	}
	if (this->quadsCreated == 0) {
		for (int i = 0; i < 5; i++) {
			g_drawFactory->CreateQuadBatch(1, 0, &this->quads[i]);
		}
		this->quadsCreated = 1;
	}
}

// Address: 0x00071090
// Status: matching
BOOL CCharacterGrid::ArePadsConnected() {
	DWORD devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
	UINT pads[4];
	pads[0] = devices & XDEVICE_PORT0_MASK;
	pads[1] = devices & XDEVICE_PORT1_MASK;
	pads[2] = devices & XDEVICE_PORT2_MASK;
	pads[3] = devices & XDEVICE_PORT3_MASK;
	for (UINT i = 0; i < 4; i++) {
		if (this->hasPad[i] != 0 && pads[i] == 0) {
			this->EnterPadWait(i);
			return FALSE;
		}
	}
	return TRUE;
}

// Address: 0x00071100
// Status: matching
void CCharacterGrid::DrawListDefault(unsigned) {
	if (this->quadsCreated != 0) {
		switch (this->state) {
		case STATE_CONFIRM:
			this->DrawChoiceMenu(1.1f);
			break;
		case STATE_PAD_WAIT:
			this->DrawPadPrompt(1.0f);
			break;
		}
	}
}

// Address: 0x00071380
// Status: matching
// Moves the player to the next free cell to the right, or in the next column when the row has none, and
// returns it. Without a free one it returns the cell itself, or -1 when another player holds that. With
// SEARCH_LOOK it moves nothing, with SEARCH_IN_LINE it keeps to the row.
int CCharacterGrid::SearchCellRight(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[0];
	do {
		if (this->cells[to].unlocked != 0 && this->cells[to].selectedBy == -1) {
			if ((flags & SEARCH_LOOK) == 0) {
				this->cells[cell].selectedBy = -1;
				this->cells[to].selectedBy = player;
				this->cursorCellId[player] = this->cells[to].id;
				this->cursorCharId[player] = this->cells[to].charId;
			}
			return to;
		}
		to = this->cells[to].neighbour[0];
	} while (to != cell);
	if ((flags & SEARCH_IN_LINE) == 0) {
		int found = this->SearchNextColumn(player, this->GetCellColumn(cell), TRUE);
		if (found >= 0) {
			this->cells[cell].selectedBy = -1;
			this->cells[found].selectedBy = player;
			this->cursorCellId[player] = this->cells[found].id;
			this->cursorCharId[player] = this->cells[found].charId;
			return found;
		}
	}
	if (this->cells[to].unlocked != 0 && (this->cells[to].selectedBy == -1 || this->cells[to].selectedBy == player)) {
		return to;
	}
	return -1;
}

// Address: 0x00071490
// Status: matching
// To the left; see SearchCellRight.
int CCharacterGrid::SearchCellLeft(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[1];
	do {
		if (this->cells[to].unlocked != 0 && this->cells[to].selectedBy == -1) {
			if ((flags & SEARCH_LOOK) == 0) {
				this->cells[cell].selectedBy = -1;
				this->cells[to].selectedBy = player;
				this->cursorCellId[player] = this->cells[to].id;
				this->cursorCharId[player] = this->cells[to].charId;
			}
			return to;
		}
		to = this->cells[to].neighbour[1];
	} while (to != cell);
	if ((flags & SEARCH_IN_LINE) == 0) {
		int found = this->SearchNextColumn(player, this->GetCellColumn(cell), FALSE);
		if (found >= 0) {
			this->cells[cell].selectedBy = -1;
			this->cells[found].selectedBy = player;
			this->cursorCellId[player] = this->cells[found].id;
			this->cursorCharId[player] = this->cells[found].charId;
			return found;
		}
	}
	if (this->cells[to].unlocked != 0 && (this->cells[to].selectedBy == -1 || this->cells[to].selectedBy == player)) {
		return to;
	}
	return -1;
}

// Address: 0x00071140
// Status: matching
// Down; see SearchCellRight.
int CCharacterGrid::SearchCellDown(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[3];
	do {
		if (this->cells[to].unlocked != 0 && this->cells[to].selectedBy == -1) {
			if ((flags & SEARCH_LOOK) == 0) {
				this->cells[cell].selectedBy = -1;
				this->cells[to].selectedBy = player;
				this->cursorCellId[player] = this->cells[to].id;
				this->cursorCharId[player] = this->cells[to].charId;
			}
			return to;
		}
		to = this->cells[to].neighbour[3];
	} while (to != cell);
	if ((flags & SEARCH_IN_LINE) == 0) {
		int found = this->SearchNextRow(player, GetCellRow(cell), TRUE);
		if (found >= 0) {
			this->cells[cell].selectedBy = -1;
			this->cells[found].selectedBy = player;
			this->cursorCellId[player] = this->cells[found].id;
			this->cursorCharId[player] = this->cells[found].charId;
			return found;
		}
	}
	if (this->cells[to].unlocked != 0 && (this->cells[to].selectedBy == -1 || this->cells[to].selectedBy == player)) {
		return to;
	}
	return -1;
}

// Address: 0x00071250
// Status: matching
// A free cell in the next column (or the one before), -1 when there is none. With as many players as
// characters it is the cell below the first of the column, whoever holds it: both arms are the same.
int CCharacterGrid::SearchNextColumn(int player, int group, BOOL forward) {
	int step = forward ? 1 : -1;
	int g = group + step;
	while (g != group) {
		int cell;
		switch (g) {
		case 0: cell = 9; break;
		case 1: cell = 0xF; break;
		case 2: cell = 0x14; break;
		case 3: cell = 0x17; break;
		case 4: cell = 0x16; break;
		case 5: cell = 0x13; break;
		case 6: cell = 0xE; break;
		default: cell = -1; break;
		}
		int found;
		if (this->versusPlayerCount < this->unlockedCount) {
			found = this->SearchCellDown(player, cell, SEARCH_LOOK | SEARCH_IN_LINE);
		} else {
			int to = this->cells[cell].neighbour[3];
			if (this->cells[to].selectedBy == -1) {
				found = to;
			} else {
				found = to;
			}
		}
		if (found >= 0) {
			return found;
		}
		g += step;
		if (forward) {
			if (g > 6) {
				g = 0;
			}
		} else if (g < 0) {
			g = 6;
		}
	}
	return -1;
}

// Address: 0x000715A0
// Status: matching
// A free cell in the next row (or the one before); see SearchNextColumn.
int CCharacterGrid::SearchNextRow(int player, int group, BOOL forward) {
	int step = forward ? 1 : -1;
	int g = group + step;
	while (g != group) {
		int cell;
		switch (g) {
		case 0: cell = 0; break;
		case 1: cell = 3; break;
		case 2: cell = 8; break;
		case 3: cell = 0xE; break;
		case 4: cell = 0x13; break;
		case 5: cell = 0x16; break;
		case 6: cell = 0x17; break;
		default: cell = -1; break;
		}
		int found;
		if (this->versusPlayerCount < this->unlockedCount) {
			found = this->SearchCellRight(player, cell, SEARCH_LOOK | SEARCH_IN_LINE);
		} else {
			int to = this->cells[cell].neighbour[0];
			if (this->cells[to].selectedBy == -1) {
				found = to;
			} else {
				found = to;
			}
		}
		if (found >= 0) {
			return found;
		}
		g += step;
		if (forward) {
			if (g > 6) {
				g = 0;
			}
		} else if (g < 0) {
			g = 6;
		}
	}
	return -1;
}

// Address: 0x00071680
// Status: matching
int CCharacterGrid::ClaimStartCell(int rank, int slot) {
	for (UINT i = 0; i < 7; i++) {
		int cell;
		switch (i) {
		case 0: cell = 0; break;
		case 1: cell = 3; break;
		case 2: cell = 8; break;
		case 3: cell = 0xE; break;
		case 4: cell = 0x13; break;
		case 5: cell = 0x16; break;
		case 6: cell = 0x17; break;
		default: cell = -1; break;
		}
		int found = this->SearchCellRight(rank, cell, SEARCH_LOOK | SEARCH_IN_LINE);
		if (found >= 0) {
			this->cells[found].selectedBy = slot;
			this->cursorCellId[slot] = this->cells[found].id;
			this->cursorCharId[slot] = this->cells[found].charId;
			return found;
		}
	}
	return -1;
}

// Address: 0x00071740
// Status: matching
// Up; see SearchCellRight.
int CCharacterGrid::SearchCellUp(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[2];
	do {
		if (this->cells[to].unlocked != 0 && this->cells[to].selectedBy == -1) {
			if ((flags & SEARCH_LOOK) == 0) {
				this->cells[cell].selectedBy = -1;
				this->cells[to].selectedBy = player;
				this->cursorCellId[player] = this->cells[to].id;
				this->cursorCharId[player] = this->cells[to].charId;
			}
			return to;
		}
		to = this->cells[to].neighbour[2];
	} while (to != cell);
	if ((flags & SEARCH_IN_LINE) == 0) {
		int found = this->SearchNextRow(player, this->GetCellRow(cell), FALSE);
		if (found >= 0) {
			this->cells[cell].selectedBy = -1;
			this->cells[found].selectedBy = player;
			this->cursorCellId[player] = this->cells[found].id;
			this->cursorCharId[player] = this->cells[found].charId;
			return found;
		}
	}
	if (this->cells[to].unlocked != 0 && (this->cells[to].selectedBy == -1 || this->cells[to].selectedBy == player)) {
		return to;
	}
	return -1;
}

// Address: 0x0006FA70
// Status: matching
void CCharacterGrid::ReleaseQuads() {
	if (this->quadsCreated != 0) {
		for (int i = 0; i < 5; i++) {
			if (this->quads[i] != NULL) {
				this->quads[i]->Release();
				this->quads[i] = NULL;
			}
		}
		this->quadsCreated = 0;
	}
}

// Address: 0x0006FAC0
// Status: matching
// Merges the four pads into one mask of eMENUBUTTON. A held direction repeats after 15 frames, then every 10.
// With one test for START and A together the loop is laid out differently.
UINT CCharacterGrid::ReadMenuButtons() {
	UINT buttons = 0;
	UINT repeat = g_menuRepeatFrames;
	for (UINT i = 0; i < 4; i++) {
		UINT pressed = g_inputs[i].pressedButtonMask;
		if ((pressed & ePAD_START) || (pressed & ePAD_A)) {
			buttons |= eMENUBUTTON_CONFIRM;
		}
		if ((pressed & ePAD_BACK) || (pressed & ePAD_B)) {
			buttons |= eMENUBUTTON_CANCEL;
		}
		if (pressed & ePAD_UP) {
			buttons |= eMENUBUTTON_UP;
			repeat = 15;
		}
		if (pressed & ePAD_DOWN) {
			buttons |= eMENUBUTTON_DOWN;
			repeat = 15;
		}
		if (pressed & ePAD_LEFT) {
			buttons |= eMENUBUTTON_LEFT;
			repeat = 15;
		}
		if (pressed & ePAD_RIGHT) {
			buttons |= eMENUBUTTON_RIGHT;
			repeat = 15;
		}
		UINT held = g_inputs[i].heldButtonMask;
		if ((held & ePAD_UP) && repeat == 0) {
			buttons |= eMENUBUTTON_UP;
			repeat = 10;
		}
		if ((held & ePAD_DOWN) && repeat == 0) {
			buttons |= eMENUBUTTON_DOWN;
			repeat = 10;
		}
		if ((held & ePAD_LEFT) && repeat == 0) {
			buttons |= eMENUBUTTON_LEFT;
			repeat = 10;
		}
		if ((held & ePAD_RIGHT) && repeat == 0) {
			buttons |= eMENUBUTTON_RIGHT;
			repeat = 10;
		}
	}
	g_menuRepeatFrames = repeat;
	if (g_menuRepeatFrames > 0) {
		g_menuRepeatFrames--;
	}
	return buttons;
}

// Address: 0x0006FD50
// Status: matching
void CCharacterGrid::EnterPadWait(int player) {
	this->padWaitPlayer = player;
	this->stateBeforePadWait = this->state;
	this->state = STATE_PAD_WAIT;
	for (int i = 0; i < 4; i++) {
		CGridCursor * child = (CGridCursor *)g_lpActMan->GetAction(this->cursorIds[i]);
		child->SetState(CGridCursor::STATE_PICKED);
	}
}

// Address: 0x0006FDB0
// Status: matching
void CCharacterGrid::SetCharIdGlobals() {
	for (int i = 0; i < 4; i++) {
		if (this->hasPad[i] == 0 && this->sharesPad[i] == 0) {
			g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i), -1);
		} else {
			g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i), this->cursorCharId[i]);
		}
	}
}

// Address: 0x0006FE00
// Status: matching
BOOL CCharacterGrid::FindUnreadyPlayer(UINT * out) {
	BOOL found = FALSE;
	for (UINT i = 0; i < 4; i++) {
		if (this->sharesPad[i] != 0 && this->ready[i] == 0) {
			*out = i;
			found = TRUE;
			break;
		}
	}
	return found;
}

// Address: 0x0006FE40
// Status: matching
// Draws the frame and, in the current language, the request to connect the pad of padWaitPlayer.
void CCharacterGrid::DrawPadPrompt(float depth) {
	// Address: 0x0020CC90
	// Symbol: ?g_padPromptLabels@?1??DrawPadPrompt@CCharacterGrid@@QAEXM@Z@4PAUMenuLabel@@A
	static MenuLabel g_padPromptLabels[23] = {
		{ 0, 0, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202P\202\311\220\332\221\261\202\265\222\274\202\265\202\304" },
		{ 0, 1, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202Q\202\311\220\332\221\261\202\265\222\274\202\265\202\304" },
		{ 0, 2, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202R\202\311\220\332\221\261\202\265\222\274\202\265\202\304" },
		{ 0, 3, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202S\202\311\220\332\221\261\202\265\222\274\202\265\202\304" },
		{ 0, -1, "\202\255\202\276\202\263\202\242\201B" },
		{ 1, -1, "Please reconnect the controller" },
		{ 1, 0, "to the controller port 1." },
		{ 1, 1, "to the controller port 2." },
		{ 1, 2, "to the controller port 3." },
		{ 1, 3, "to the controller port 4." },
		{ 2, 0, "Connect Pad Port 1(Fr)" },
		{ 2, 1, "Connect Pad Port 2(Fr)" },
		{ 2, 2, "Connect Pad Port 3(Fr)" },
		{ 2, 3, "Connect Pad Port 4(Fr)" },
		{ 3, 0, "Connect Pad Port 1(Gr)" },
		{ 3, 1, "Connect Pad Port 2(Gr)" },
		{ 3, 2, "Connect Pad Port 3(Gr)" },
		{ 3, 3, "Connect Pad Port 4(Gr)" },
		{ 4, 0, "Connect Pad Port 1(Esp)" },
		{ 4, 1, "Connect Pad Port 2(Esp)" },
		{ 4, 2, "Connect Pad Port 3(Esp)" },
		{ 4, 3, "Connect Pad Port 4(Esp)" },
		{ -1, -1, NULL }
	};
	if (this->quads[0]->BeginBatch() >= 0) {
		int texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 3));
		if (g_texIndexPerStage[0] != texIndex) {
			g_texIndexPerStage[0] = texIndex;
			g_pMGameGLInterface->setTextureByIndex(0, texIndex);
		}
		MenuVertex v[4];
		v[0].x = v[2].x = 145.0f;
		v[0].y = v[1].y = 140.0f;
		v[1].x = v[3].x = 495.0f;
		v[2].y = v[3].y = 340.0f;
		v[0].u = v[2].u = 0.642578125f;
		v[0].v = v[1].v = 0.015625f;
		v[1].u = v[3].u = 0.9853515625f;
		v[2].v = v[3].v = 0.2119140625f;
		v[0].colour = v[1].colour = v[2].colour = v[3].colour = 0xFFFFFFFF;
		v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
		this->quads[0]->SetDepth(depth, -0.1f);
		this->quads[0]->WriteQuad(v, FALSE);
		this->quads[0]->EndBatch();
	}
	this->quads[0]->DrawQuads(1);
	UINT row = 0;
	for (int i = 0; g_padPromptLabels[i].language != -1; i++) {
		if (g_padPromptLabels[i].language == g_Language.Get() && (g_padPromptLabels[i].owner == this->padWaitPlayer || g_padPromptLabels[i].owner == -1)) {
			switch ((UINT)g_Language.Get()) {
			case eLANGUAGE_EN: case eLANGUAGE_FR: case eLANGUAGE_DE: case eLANGUAGE_ES:
				drawTextNow(170.0f, (float)row + 170.0f, depth, 0xFF000000, 0.8f, 0.8f, g_padPromptLabels[i].text);
				break;
			case eLANGUAGE_JA:
				drawTextNow(170.0f, (float)row + 170.0f, depth, 0xFF000000, 0.7f, 0.8f, g_padPromptLabels[i].text);
				break;
			}
			row += 0x18;
		}
	}
}

// Address: 0x00070060
// Status: matching
// Draws the three boxes of the choice menu (the selected one in the pulse
// colour, the others black), the frame quad of the selection and its label.
// depth is the depth, the quads are drawn at depth + 0.1 and + 0.05.
void CCharacterGrid::DrawChoiceMenu(float depth) {
	// Address: 0x0020CDA4
	// Symbol: ?g_choiceMenuTexts@?1??DrawChoiceMenu@CCharacterGrid@@QAEXM@Z@4PAPADA
	static char * g_choiceMenuTexts[15] = {
		"\202\261\202\352\202\305\202\242\202\242\201H",
		"\202\261\202\352\202\305\202\242\202\242\201H",
		"\203O\203\211\203t\203B\203e\203B\202\360\225\317\202\246\202\351",
		"Is this what ya want?",
		"Is this what ya want?",
		"Change graffiti to use",
		"Is this what ya want?(Fr)",
		"Is this what ya want?(Fr)",
		"Change graffiti to use(Fr)",
		"Is this what ya want?(Ger)",
		"Is this what ya want?(Gr)",
		"Change graffiti to use(Gr)",
		"Is this what ya want?(Esp)",
		"Is this what ya want?(Esp)",
		"Change graffiti to use(Esp)"
	};
	// Address: 0x0020CDE0
	// Symbol: ?g_choiceMenuBoxes@?1??DrawChoiceMenu@CCharacterGrid@@QAEXM@Z@4PAUMenuBox@@A
	static MenuBox g_choiceMenuBoxes[3] = {
		{ 163.0f, 241.0f, 234.0f, 280.0f },
		{ 241.0f, 241.0f, 313.0f, 280.0f },
		{ 348.0f, 241.0f, 474.0f, 280.0f }
	};
	for (UINT i = 0; i < 3; i++) {
		D3DCOLOR colour = 0xFF000000;
		if (i == this->choice) {
			colour = (((0xFFFFFF00 | this->colourR) << 8 | this->colourG) << 8) | this->colourB;
		}
		if (this->quads[2 + i]->BeginBatch() >= 0) {
			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
			MenuVertex v[2];
			v[0].x = g_choiceMenuBoxes[i].x0;
			v[0].y = g_choiceMenuBoxes[i].y0;
			v[1].x = g_choiceMenuBoxes[i].x1;
			v[1].y = g_choiceMenuBoxes[i].y1;
			v[0].u = v[0].v = 0.0f;
			v[1].u = v[1].v = 0.0f;
			v[0].specular = v[1].specular = 0;
			v[0].colour = v[1].colour = colour;
			this->quads[2 + i]->SetDepth(depth + 0.1f, -0.1f);
			this->quads[2 + i]->WriteQuad(v, TRUE);
			this->quads[2 + i]->EndBatch();
		}
		this->quads[2 + i]->DrawQuads(1);
	}
	if (this->quads[1]->BeginBatch() >= 0) {
		int texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 3));
		if (g_texIndexPerStage[0] != texIndex) {
			g_texIndexPerStage[0] = texIndex;
			g_pMGameGLInterface->setTextureByIndex(0, texIndex);
		}
		MenuVertex v[4];
		v[0].x = v[2].x = 144.0f;
		v[0].y = v[1].y = 185.0f;
		v[1].x = v[3].x = 495.0f;
		v[2].y = v[3].y = 294.0f;
		v[0].u = v[2].u = 0.642578125f;
		v[0].v = v[1].v = 0.21875f;
		v[1].u = v[3].u = 0.9853515625f;
		v[2].v = v[3].v = 0.3251953125f;
		v[0].colour = v[1].colour = v[2].colour = v[3].colour = 0xFFFFFFFF;
		v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
		this->quads[1]->SetDepth(depth + 0.05f, -0.1f);
		this->quads[1]->WriteQuad(v, FALSE);
		this->quads[1]->EndBatch();
	}
	this->quads[1]->DrawQuads(1);
	drawTextNow(160.0f, 200.0f, depth, 0xFFFFFFFF, 1.0f, 1.0f, g_choiceMenuTexts[g_Language.Get() * 3 + this->choice]);
}

// Address: 0x00070320
// Status: matching
// Advances the pulse (0..1, bounces at both ends) and derives the highlight
// colour bytes from it.
void CCharacterGrid::AdvancePulse() {
	this->pulse += this->pulseSpeed * (1.0f / 30.0f);
	if (this->pulseSpeed > 0.0f) {
		if (this->pulse >= 1.0f) {
			this->pulse = 1.0f;
			this->pulseSpeed = this->pulseSpeed * -1.0f;
		}
	} else if (this->pulse <= 0.0f) {
		this->pulse = 0.0f;
		this->pulseSpeed = this->pulseSpeed * -1.0f;
	}
	this->colourR = (BYTE)(rint(this->pulse * 110.0f) + 50.0f);
	this->colourG = (BYTE)(rint(this->pulse * -50.0f) + 50.0f);
	this->colourB = (BYTE)(rint(this->pulse * -50.0f) + 50.0f);
}

// Address: 0x00070420
// Status: matching
// The characters 0, 1, 2 and 8 are always available, the others once they are unlocked.
void CCharacterGrid::UpdateCellUnlocks() {
	for (int i = 0; i < 24; i++) {
		MenuCell * cell = &this->cells[i];
		switch (cell->id) {
		case 0: case 1: case 2: case 8:
			cell->unlocked = TRUE;
			break;
		default:
			cell->unlocked = g_SaveData.IsCharacterUnlocked((ePLAYERCHARID)cell->charId);
			break;
		}
	}
}

// Address: 0x00070460
// Status: matching
void CCharacterGrid::GetCellTexMatrix(int cell, float * out) {
	out[0] = 1.0f;
	out[1] = 0.0f;
	out[2] = (float)(this->cells[cell].id % 11) * 0.087890625f;
	out[3] = 0.0f;
	out[4] = 1.0f;
	out[5] = (float)(this->cells[cell].id / 11) * 0.087890625f;
}

// Address: 0x000704E0
// Status: matching
void CCharacterGrid::GetCellVTexMatrix(int cell, float * out) {
	out[1] = 0.0f;
	out[2] = 0.0f;
	out[3] = 0.0f;
	out[0] = 1.0f;
	out[4] = 1.0f;
	out[5] = (float)this->cells[cell].id * 0.0234375f;
}

// Address: 0x00070530
// Status: matching
void CCharacterGrid::SetPlayerPick(int player, int cell, DWORD picked) {
	this->cells[cell].picked = picked;
	this->ready[player] = picked;
}

// Address: 0x00070550
// Status: matching
// Dispatches to the cursor move function of a direction; the callers keep the
// returned cell.
int CCharacterGrid::MoveCursor(int player, int cell, int direction) {
	return (this->*g_gridMoveFuncs[direction])(player, cell, 0);
}

// Address: 0x00070570
// Status: matching
// Moves the player from a cell to its neighbour on the right, also when another player holds that (with
// SEARCH_LOOK it only looks), and returns the neighbour. The other three differ in the direction; MoveCursor
// calls them through a table.
int CCharacterGrid::MoveCursorRight(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[0];
	if (this->cells[to].selectedBy != player && (flags & SEARCH_LOOK) == 0) {
		this->cells[cell].selectedBy = -1;
		this->cells[to].selectedBy = player;
		this->cursorCellId[player] = this->cells[to].id;
		this->cursorCharId[player] = this->cells[to].charId;
	}
	return to;
}

// Address: 0x000705E0
// Status: matching
// To the left; see MoveCursorRight.
int CCharacterGrid::MoveCursorLeft(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[1];
	if (this->cells[to].selectedBy != player && (flags & SEARCH_LOOK) == 0) {
		this->cells[cell].selectedBy = -1;
		this->cells[to].selectedBy = player;
		this->cursorCellId[player] = this->cells[to].id;
		this->cursorCharId[player] = this->cells[to].charId;
	}
	return to;
}

// Address: 0x00070650
// Status: matching
// Up; see MoveCursorRight.
int CCharacterGrid::MoveCursorUp(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[2];
	if (this->cells[to].selectedBy != player && (flags & SEARCH_LOOK) == 0) {
		this->cells[cell].selectedBy = -1;
		this->cells[to].selectedBy = player;
		this->cursorCellId[player] = this->cells[to].id;
		this->cursorCharId[player] = this->cells[to].charId;
	}
	return to;
}

// Address: 0x000706C0
// Status: matching
// Down; see MoveCursorRight.
int CCharacterGrid::MoveCursorDown(int player, int cell, UINT flags) {
	int to = this->cells[cell].neighbour[3];
	if (this->cells[to].selectedBy != player && (flags & SEARCH_LOOK) == 0) {
		this->cells[cell].selectedBy = -1;
		this->cells[to].selectedBy = player;
		this->cursorCellId[player] = this->cells[to].id;
		this->cursorCharId[player] = this->cells[to].charId;
	}
	return to;
}

// Address: 0x00070730
// Status: matching
int CCharacterGrid::GetCellRow(UINT cell) {
	switch (cell) {
	case 0:
		return 0;
	case 1: case 2: case 3:
		return 1;
	case 4: case 5: case 6: case 7: case 8:
		return 2;
	case 9: case 10: case 11: case 12: case 13: case 14:
		return 3;
	case 15: case 16: case 17: case 18: case 19:
		return 4;
	case 20: case 21: case 22:
		return 5;
	case 23:
		return 6;
	default:
		return -1;
	}
}

// Address: 0x000707C0
// Status: matching
int CCharacterGrid::GetCellColumn(UINT cell) {
	switch (cell) {
	case 9:
		return 0;
	case 4: case 10: case 15:
		return 1;
	case 1: case 5: case 11: case 16: case 20:
		return 2;
	case 0: case 2: case 6: case 17: case 21: case 23:
		return 3;
	case 3: case 7: case 12: case 18: case 22:
		return 4;
	case 8: case 13: case 19:
		return 5;
	case 14:
		return 6;
	default:
		return -1;
	}
}

// Address: 0x00070850
// Status: matching
DWORD CCharacterGrid::GetCellId(int cell) {
	return this->cells[cell].id;
}

// Address: 0x00070870
// Status: matching
DWORD CCharacterGrid::GetCellSound(int cell) {
	return this->cells[cell].sound;
}

// Address: 0x00070890
// Status: matching
BOOL CCharacterGrid::IsCellUnavailable(int cell) {
	if (this->cells[cell].unlocked != 0 && this->cells[cell].picked == 0) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x000708C0
// Status: matching
// Whether as many players have made their choice as take part.
BOOL CCharacterGrid::IsEveryPlayerReady() {
	BOOL result = FALSE;
	int active = 0;
	if (this->hasPad[0] != 0 || this->sharesPad[0] != 0) {
		active = 1;
	}
	if (this->hasPad[1] != 0 || this->sharesPad[1] != 0) {
		active++;
	}
	if (this->hasPad[2] != 0 || this->sharesPad[2] != 0) {
		active++;
	}
	if (this->hasPad[3] != 0 || this->sharesPad[3] != 0) {
		active++;
	}
	int ready = 0;
	if (this->ready[0] == 1) {
		ready = 1;
	}
	if (this->ready[1] == 1) {
		ready++;
	}
	if (this->ready[2] == 1) {
		ready++;
	}
	if (this->ready[3] == 1) {
		ready++;
	}
	if (ready == active) {
		result = TRUE;
	}
	return result;
}

// Address: 0x00070960
// Status: matching
void CCharacterGrid::PlayMenuSound(UINT soundId) {
	CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
	if (sound != NULL) {
		sound->PlaySound(eSFXFILE_SYS, soundId, NULL);
	}
}

// Address: 0x00070990
// Status: matching
DWORD CCharacterGrid::IsSharingPad(int index) {
	return this->sharesPad[index];
}

// Address: 0x000709A0
// Status: matching
inline CGridSprite::CGridSprite(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, UINT fileGroup, UINT spriteFile,
	int animFile, D3DVECTOR * translation, D3DVECTOR * rotationIn, D3DVECTOR * scaleIn, SpriteTexMatrix * source,
	float depthBias, int flagBits) :
	CActBase(lpParent, ActID, ActFlag) {
	this->flags = flagBits;
	this->kind = kind;
	this->group = fileGroup;
	this->spriteId = spriteFile;
	this->animId = animFile;
	if (translation != NULL) {
		this->offset.x = translation->x;
		this->offset.y = translation->y;
		this->offset.z = translation->z;
	} else {
		this->offset.x = 0.0f;
		this->offset.y = 0.0f;
		this->offset.z = 0.0f;
	}
	if (rotationIn != NULL) {
		this->rotation.x = rotationIn->x;
		this->rotation.y = rotationIn->y;
		this->rotation.z = rotationIn->z;
	} else {
		this->rotation.x = 0.0f;
		this->rotation.y = 0.0f;
		this->rotation.z = 0.0f;
	}
	if (scaleIn != NULL) {
		this->scale.x = scaleIn->x;
		this->scale.y = scaleIn->y;
		this->scale.z = scaleIn->z;
	} else {
		this->scale.x = 1.0f;
		this->scale.y = 1.0f;
		this->scale.z = 1.0f;
	}
	if (source != NULL) {
		this->hasTexMatrix = TRUE;
		this->texMatrix = *source;
	} else {
		this->hasTexMatrix = FALSE;
	}
	this->depth = depthBias;
	this->image = NULL;
	this->anim = NULL;
	this->unused_0xA4 = 0;
	this->animFrame = 0;
	this->unused_0x48 = 0;
	this->basePosition.x = g_spriteOrigins[1][0].x;
	this->basePosition.y = g_spriteOrigins[1][0].y;
	this->basePosition.z = g_spriteOrigins[1][0].z;
	this->animState = ANIM_NEW;
	this->unused_0xAC = 0;
	switch (kind) {
	case eSPRITEFILE_CHARICON:
		this->image = (CModel *)FileGet(eFILETYPE_CHARICON, fileGroup, 0, spriteFile);
		if (animFile != -1) {
			this->anim = (Motion *)FileGet(eFILETYPE_CHARICON, this->group, 0, animFile);
		}
		break;
	case eSPRITEFILE_MAP:
		this->image = (CModel *)FileGet(eFILETYPE_MAP, fileGroup, eMAPDATA_TEXTURE, spriteFile);
		if (animFile != -1) {
			this->anim = (Motion *)FileGet(eFILETYPE_MAP, this->group, eMAPDATA_TEXTURE, animFile);
		}
		break;
	case eSPRITEFILE_GARAGE:
		this->image = (CModel *)FileGet(eFILETYPE_GARAGE, fileGroup, eGARAGEDATA_MODEL, spriteFile);
		break;
	default:
		this->image = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, spriteFile);
		if (animFile != -1) {
			this->anim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, animFile);
		}
		break;
	}
	if (this->flags & FLAG_LIT) {
		SET_MODEL_FLAG(this->image, eMODELFLAG_LIT, TRUE);
	}
}

// Address: 0x00071340
// Status: matching
// CGridSprite::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00070BD0
// Status: matching
CGridSprite::~CGridSprite() {
}

// Address: 0x00070BE0
// Status: matching
// Goes with its children as soon as the versus menu shows another page, and moves the animation on
void CGridSprite::Exec0Default() {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (menu->ShownPage() != eVERSUSPAGE_CHARACTERS && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	switch (this->animState) {
	case ANIM_NEW:
		this->animFrame = 0.0f;
		this->animState = ANIM_PLAYS;
	case ANIM_PLAYS:
		if (this->anim != NULL) {
			this->animFrame += 1.0f;
			if (this->animFrame > (float)this->anim->frames - 1.0f) {
				this->animFrame = 0.0f;
			}
		}
		break;
	}
}

// Address: 0x00070C90
// Status: matching
void CGridSprite::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: case eDRAWPHASE_SORTED1: case eDRAWPHASE_OPAQUE2: case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(this->depth - 25.0f);
		PushIdentityMatrix();
		if (this->flags & FLAG_LIT) {
			LightSettings light = *g_lightStack.currentPart;
			light.lightDirection1.x = 0.0f;
			light.lightDirection1.y = 0.0f;
			light.lightDirection1.z = 1.0f;
			light.fogEnable = FALSE;
			light.lightColour = 0xFFFFFF;
			light.ambient = 0;
			g_lightStack.PushPart();
			g_lightStack.SetPart(&light);
			g_lightStack.ApplyPartLights(FALSE);
		}
		TranslateCoord(&this->basePosition.x);
		TranslateCoord(&this->offset.x);
		RotateCoord((int *)&this->rotation, 0);
		ScaleCoord(&this->scale.x);
		if (this->image != NULL) {
			if (this->hasTexMatrix != 0) {
				this->image->entryList->SetTextureTransformKind(0, 7);
				this->image->entryList->SetTextureTransform(0, this->texMatrix.values);
			}
			this->image->Draw(this->anim, this->animFrame);
			if (this->hasTexMatrix != 0) {
				this->image->entryList->ResetTextureTransform(0);
			}
		}
		if (this->flags & FLAG_LIT) {
			g_lightStack.PopPart();
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}


// Address: 0x002577D0
UINT g_menuRepeatFrames = 0;

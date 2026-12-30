/* JSRF Decompilation: JSRF/Menu/GridCursor.cpp
CGridCursor, the cursor of one player in the character grid.
*/

#include "GridCursor.hpp"
#include "../Files/Files.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x001196A0
// Status: matching
CGridCursor::CGridCursor(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int playerIndex, UINT cellIndex, BOOL active) :
	CActBase(lpParent, ActID, ActFlag) {
	this->player = playerIndex;
	this->cell = cellIndex;
	this->active = active;
	this->slot = playerIndex;
	this->padLent = 0;
	this->lender = -1;
	this->picked = 0;
	this->state = STATE_NEW;
	if (((CCharacterGrid *)lpParent)->IsSharingPad(playerIndex) != 0) {
		this->marker = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, this->player + 14);
	} else {
		this->marker = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, this->player + 3);
	}
	this->characterPicture = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 2);
	this->pickedFrame = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 11);
	this->statBar = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 1);
	this->cellPositions = (D3DVECTOR *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 1);
	this->playerPositions = (D3DVECTOR *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 2);
	this->statPositions = (D3DVECTOR *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 3);
	this->statValues = (float *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TABLE, 4);
	this->repeat = 0;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
}

// Address: 0x00119EA0
// Status: matching
// CGridCursor::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00119EC0
// Status: matching
// Leaves when the versus menu shows another page, and while the player has a pad runs the button
// handlers.
void CGridCursor::Exec0Default() {
	CVersusMenu * versus = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (versus->ShownPage() != eVERSUSPAGE_CHARACTERS && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	if (this->active != 0) {
		switch (this->state) {
		case STATE_NEW:
		case STATE_TAKEN_OVER:
			this->state = STATE_CHOOSES;
			break;
		case STATE_CHOOSES:
			this->ReadPad();
			if (this->buttons & eMENUBUTTON_CONFIRM) {
				this->ConfirmCell();
			} else if (this->buttons & eMENUBUTTON_CANCEL) {
				this->CancelSelection();
			} else if (this->buttons & eMENUBUTTON_UP) {
				this->MoveCursorUp();
			} else if (this->buttons & eMENUBUTTON_DOWN) {
				this->MoveCursorDown();
			} else if (this->buttons & eMENUBUTTON_LEFT) {
				this->MoveCursorLeft();
			} else if (this->buttons & eMENUBUTTON_RIGHT) {
				this->MoveCursorRight();
			}
			break;
		}
	}
}

// Address: 0x001197F0
// Status: matching
// Not declared in the original: the implicit destructor.
CGridCursor::~CGridCursor() {
}

// Address: 0x00119800
// Status: matching
// Reads the pad of the player into buttons: the confirm buttons (1 and 4), the back buttons (2 and
// 8) and the four directions (0x10 up to 0x80), which repeat while held (repeat counts down from
// 15, then from 10). Returns 0 when the pad of the player is not plugged in.
BOOL CGridCursor::ReadPad() {
	UINT devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
	UINT present[4];
	present[0] = devices & XDEVICE_PORT0_MASK;
	present[1] = devices & XDEVICE_PORT1_MASK;
	present[2] = devices & XDEVICE_PORT2_MASK;
	present[3] = devices & XDEVICE_PORT3_MASK;
	if (present[this->slot] == 0) {
		return FALSE;
	}
	this->buttons = 0;
	if (this->padLent == 0) {
		if ((g_inputs[this->slot].pressedButtonMask & ePAD_START) || (g_inputs[this->slot].pressedButtonMask & ePAD_A)) {
			this->buttons = eMENUBUTTON_CONFIRM;
		}
		if ((g_inputs[this->slot].pressedButtonMask & ePAD_BACK) || (g_inputs[this->slot].pressedButtonMask & ePAD_B)) {
			this->buttons |= eMENUBUTTON_CANCEL;
		}
		if (g_inputs[this->slot].pressedButtonMask & ePAD_UP) {
			this->buttons |= eMENUBUTTON_UP;
			this->repeat = 15;
		}
		if (g_inputs[this->slot].pressedButtonMask & ePAD_DOWN) {
			this->buttons |= eMENUBUTTON_DOWN;
			this->repeat = 15;
		}
		if (g_inputs[this->slot].pressedButtonMask & ePAD_LEFT) {
			this->buttons |= eMENUBUTTON_LEFT;
			this->repeat = 15;
		}
		if (g_inputs[this->slot].pressedButtonMask & ePAD_RIGHT) {
			this->buttons |= eMENUBUTTON_RIGHT;
			this->repeat = 15;
		}
		if ((g_inputs[this->slot].heldButtonMask & ePAD_UP) && this->repeat == 0) {
			this->buttons |= eMENUBUTTON_UP;
			this->repeat = 10;
		}
		if ((g_inputs[this->slot].heldButtonMask & ePAD_DOWN) && this->repeat == 0) {
			this->buttons |= eMENUBUTTON_DOWN;
			this->repeat = 10;
		}
		if ((g_inputs[this->slot].heldButtonMask & ePAD_LEFT) && this->repeat == 0) {
			this->buttons |= eMENUBUTTON_LEFT;
			this->repeat = 10;
		}
		if ((g_inputs[this->slot].heldButtonMask & ePAD_RIGHT) && this->repeat == 0) {
			this->buttons |= eMENUBUTTON_RIGHT;
			this->repeat = 10;
		}
		if (this->repeat > 0) {
			this->repeat--;
		}
	}
	return TRUE;
}

// Address: 0x00119950
// Status: matching
// Hands the pad of slot padSlot to this cursor, lent by the cursor of the player lender
// (-1: the pad comes back to its own cursor, whose pick is cleared).
void CGridCursor::TakeOverPad(int padSlot, int lender) {
	this->slot = padSlot;
	this->active = TRUE;
	CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
	if (lender == -1) {
		this->padLent = FALSE;
		this->picked = FALSE;
		menu->SetPlayerPick(this->player, this->cell, 0);
		this->state = STATE_TAKEN_OVER;
		return;
	}
	if (this->cell == -1) {
		this->cell = menu->ClaimStartCell(this->player, this->player);
	}
	this->lender = lender;
	this->state = STATE_TAKEN_OVER;
}

// Address: 0x001199C0
// Status: matching
// Draws, for the states of the menu draw list, the marker over the cell of the player, the
// player's own marker with its colour and the seven bars of the group of the cell.
void CGridCursor::DrawListDefault(unsigned phase) {
	CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-26.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position);
		if (this->active != 0 && menu->cells[this->cell].unlocked != 0) {
			SpriteTexMatrix source;
			PushMatrix();
			TranslateCoord(&this->playerPositions[this->player]);
			menu->GetCellTexMatrix(this->cell, source.values);
			if (this->characterPicture != NULL) {
				this->characterPicture->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_TEXCOORDS);
				this->characterPicture->entryList->SetTextureTransform(0, source.values);
				this->characterPicture->Draw(NULL, 0.0f);
				this->characterPicture->entryList->ResetTextureTransform(0);
			}
			if (this->pickedFrame != NULL && this->picked != 0) {
				this->pickedFrame->Draw(NULL, 0.0f);
			}
			PopMatrix();
		}
		if (this->active != 0) {
			PushMatrix();
			TranslateCoord(&this->cellPositions[this->cell]);
			if (this->marker != NULL) {
				if (this->picked != 0) {
					this->marker->SetPartColour(0xFFA0A0A0);
				}
				this->marker->Draw(NULL, 0.0f);
				if (this->picked != 0) {
					this->marker->SetPartColour(0xFFFFFFFF);
				}
			}
			PopMatrix();
		}
		if (this->statBar != NULL) {
			for (UINT i = 0; i < 7; i++) {
				PushMatrix();
				TranslateCoord(&this->statPositions[this->player * 7 + i]);
				if (this->active != 0 && menu->cells[this->cell].unlocked != 0) {
					ScaleX(1.0f - this->statValues[menu->GetCellId(this->cell) * 7 + i]);
				}
				this->statBar->Draw(NULL, 0.0f);
				PopMatrix();
			}
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x00119BD0
// Status: matching
// Picks the cell of the player, or drops it when picked is FALSE.
void CGridCursor::SetCellPicked(BOOL picked) {
	CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
	this->picked = picked;
	menu->SetPlayerPick(this->player, this->cell, picked);
	this->state = picked ? STATE_PICKED : STATE_CHOOSES;
}

// Address: 0x00119C00
// Status: matching
int CGridCursor::GetCell() {
	return this->cell;
}

// Address: 0x00119C10
// Status: matching
BOOL CGridCursor::IsActive() {
	return this->active;
}

// Address: 0x00119C20
// Status: matching
// Confirm: picks the cell if no other player holds it (the menu then gives the pad of the first
// player to the cursor that waits for it), otherwise plays the refusal sound.
void CGridCursor::ConfirmCell() {
	if (this->picked == 0) {
		CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
		if (menu->IsCellUnavailable(this->cell) == 0) {
			this->picked = TRUE;
			menu->SetPlayerPick(this->player, this->cell, TRUE);
			if (this->slot == menu->sharedPadOwner) {
				UINT index;
				if (menu->FindUnreadyPlayer(&index)) {
					CGridCursor * other = (CGridCursor *)g_lpActMan->GetAction(menu->cursorIds[index]);
					other->TakeOverPad(this->slot, this->player);
					this->padLent = TRUE;
				}
			}
			playSound(eSFXFILE_SE_GRG, menu->GetCellSound(this->cell), NULL);
		} else {
			playSound(eSFXFILE_SYS, eSYSSOUND_FAIL, NULL);
		}
	}
}

// Address: 0x00119CE0
// Status: matching
// Cancel: drops the cell, or else hands the pad back to the cursor it came from (the code of
// TakeOverPad with -1 is inline here), or else leaves the menu.
void CGridCursor::CancelSelection() {
	CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
	if (this->picked != 0) {
		this->picked = FALSE;
		menu->SetPlayerPick(this->player, this->cell, 0);
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		return;
	}
	if (this->lender == -1) {
		menu->SetState(CCharacterGrid::STATE_BACK);
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		return;
	}
	CGridCursor * other = (CGridCursor *)g_lpActMan->GetAction(menu->cursorIds[this->lender]);
	other->slot = this->slot;
	other->active = TRUE;
	CCharacterGrid * otherMenu = (CCharacterGrid *)other->getParentAction();
	other->padLent = FALSE;
	other->picked = FALSE;
	otherMenu->SetPlayerPick(other->player, other->cell, 0);
	other->state = STATE_TAKEN_OVER;
	this->lender = -1;
	this->active = FALSE;
	playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
}

// Address: 0x00119DA0
// Status: matching
// Moves the cursor (0 right, 1 left, 2 up, 3 down) until the player has picked.
void CGridCursor::MoveCursorRight() {
	if (this->picked == 0) {
		CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
		this->cell = menu->MoveCursor(this->player, this->cell, 0);
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
	}
}

// Address: 0x00119DE0
// Status: matching
void CGridCursor::MoveCursorLeft() {
	if (this->picked == 0) {
		CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
		this->cell = menu->MoveCursor(this->player, this->cell, 1);
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
	}
}

// Address: 0x00119E20
// Status: matching
void CGridCursor::MoveCursorUp() {
	if (this->picked == 0) {
		CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
		this->cell = menu->MoveCursor(this->player, this->cell, 2);
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
	}
}

// Address: 0x00119E60
// Status: matching
void CGridCursor::MoveCursorDown() {
	if (this->picked == 0) {
		CCharacterGrid * menu = (CCharacterGrid *)this->getParentAction();
		this->cell = menu->MoveCursor(this->player, this->cell, 3);
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
	}
}

/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenuPages.cpp
CGraffitiMenu's input of the tag sizes and the board, its boxes with yes and no, its numbers and the messages
of the save and load pages in six languages. The texts are Windows-1252 and Shift-JIS, written with octal
escapes.
*/

#include "GraffitiMenuTypes.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00132D60
// Status: matching
// Picks the tag size, or the player's own tags (5), with left and right. Returns 1 for A or START, -1 for B
// or BACK and 0 while nothing is chosen.
int CGraffitiMenu::InputTagSizePage() {
	if (this->padState == 0) {
		if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
			this->holdUp++;
		} else {
			this->holdUp = 0;
		}
		if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
			this->holdDown++;
		} else {
			this->holdDown = 0;
		}
		if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
			this->holdLeft++;
		} else {
			this->holdLeft = 0;
		}
		if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
			this->holdRight++;
		} else {
			this->holdRight = 0;
		}
		if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || this->holdLeft > 25) {
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			if (this->holdLeft > 25) {
				this->holdLeft = 20;
			}
			this->tagType--;
		}
		if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || this->holdRight > 25) {
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			if (this->holdRight > 25) {
				this->holdRight = 20;
			}
			this->tagType++;
		}
		if (this->tagType > eGRAFFITITAGTYPE_CUSTOM) {
			this->tagType = eTAGTYPE_SS;
		}
		if (this->tagType < eTAGTYPE_SS) {
			this->tagType = eGRAFFITITAGTYPE_CUSTOM;
		}
	}
	this->listShown[0x14] = 1;
	this->listShown[0x13] = 1;
	this->listShown[0x11] = 1;
	this->listShown[0x0F] = 1;
	this->listShown[0x17] = 1;
	this->listShown[0x0B] = 1;
	if (this->padState == 0 && (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
		this->PlayMenuSound(eSYSSOUND_BACK);
		return -1;
	}
	switch (this->tagType) {
	case eTAGTYPE_SS:
		this->listShown[0x15] = 1;
		this->listShown[0x14] = 0;
		break;
	case eTAGTYPE_S:
		this->listShown[0x16] = 1;
		this->listShown[0x13] = 0;
		break;
	case eTAGTYPE_M:
		this->listShown[0x12] = 1;
		this->listShown[0x11] = 0;
		break;
	case eTAGTYPE_L:
		this->listShown[0x10] = 1;
		this->listShown[0x0F] = 0;
		break;
	case eTAGTYPE_XL:
		this->listShown[0x18] = 1;
		this->listShown[0x17] = 0;
		break;
	case eGRAFFITITAGTYPE_CUSTOM:
		this->listShown[0x0C] = 1;
		this->listShown[0x0B] = 0;
		break;
	}
	if (this->padState == 0 && (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
		this->PlayMenuSound(eSYSSOUND_OK);
		return 1;
	}
	return 0;
}

// Address: 0x00132F60
// Status: matching
// Puts the cursor on the first cell of the board, or in front of it for tags on a
// memory unit (driveSlot below 8).
void CGraffitiMenu::ResetBoardCursor() {
	if (this->tagType == eGRAFFITITAGTYPE_CUSTOM) {
		this->column = this->driveSlot == eGRAFFITIDRIVE_HARDDISK ? 0 : -1;
		this->row = 0;
		this->page = 0;
		return;
	}
	this->column = 0;
	this->row = 0;
	this->page = 0;
}

// Address: 0x00132FB0
// Status: matching
// Moves the cursor over the 7 by 4 cells of the board, and for the player's own tags to the arrows beside
// them that turn the page (columns -1 and 7). Returns as InputTagSizePage. The cursor is reset by hand: with
// ResetBoardCursor the function compiles differently.
int CGraffitiMenu::InputBoardCell() {
	int minColumn;
	int maxColumn;
	int skipColumn;
	int skipFlag;
	minColumn = 0;
	this->slotScanned[this->driveSlot] = 1;
	maxColumn = 6;
	skipColumn = 100;
	skipFlag = 0;
	if (this->tagType == eGRAFFITITAGTYPE_CUSTOM) {
		if (this->driveSlot == eGRAFFITIDRIVE_HARDDISK) {
			minColumn = -1;
			maxColumn = 7;
			skipColumn = -2;
			skipFlag = -1;
		} else {
			minColumn = -1;
			maxColumn = 6;
			skipColumn = -1;
		}
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		this->holdUp++;
	} else {
		this->holdUp = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		this->holdDown++;
	} else {
		this->holdDown = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		this->holdLeft++;
	} else {
		this->holdLeft = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		this->holdRight++;
	} else {
		this->holdRight = 0;
	}
	if (this->slotScanned[this->driveSlot] != 1) {
		if (this->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			this->column = this->driveSlot == eGRAFFITIDRIVE_HARDDISK ? 0 : -1;
		} else {
			this->column = 0;
		}
		this->row = 0;
		this->page = 0;
	} else {
		if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || this->holdLeft > 25) {
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			if (this->holdLeft > 25) {
				this->holdLeft = 20;
			}
			this->column--;
			if (this->column < minColumn) {
				this->column = minColumn;
			}
		}
		if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || this->holdRight > 25) {
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			if (this->holdRight > 25) {
				this->holdRight = 20;
			}
			this->column++;
			if (this->column > maxColumn) {
				this->column = maxColumn;
			}
		}
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_UP) || this->holdUp > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		if (this->holdUp > 25) {
			this->holdUp = 20;
		}
		if (this->column >= 0 && this->column <= 7) {
			this->row--;
			if (this->row < 0) {
				this->row = 0;
			}
		}
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_DOWN) || this->holdDown > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		if (this->holdDown > 25) {
			this->holdDown = 20;
		}
		if (this->column >= 0) {
			this->row++;
			if (this->row > 3) {
				this->row = 3;
			}
		}
	}
	if (this->column != skipColumn && this->column < 0) {
		this->listShown[0x74] = 1;
	}
	if (this->column == 7) {
		this->listShown[0x74] = 1;
	}
	if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
		if (this->column >= 0 || (this->column == -1 && skipFlag == -1)) {
			this->PlayMenuSound(eSYSSOUND_OK);
			return 1;
		}
	}
	if (!(g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
		return 0;
	}
	this->PlayMenuSound(eSYSSOUND_BACK);
	return -1;
}

// Address: 0x00133280
// Status: matching
// The box that asks whether to erase all: 1 for yes, -1 for no or B, 0 while nothing is chosen.
int CGraffitiMenu::InputEraseAllBox() {
	int result = 0;
	if (this->padState == 0) {
		if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
			this->eraseAllBoxEntry = ANSWER_YES;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
		if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
			this->eraseAllBoxEntry = ANSWER_NO;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
		if (this->eraseAllBoxEntry < 0 || this->eraseAllBoxEntry > 1) {
			this->eraseAllBoxEntry = ANSWER_NO;
		}
		if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
			if (this->eraseAllBoxEntry == ANSWER_YES) {
				result = 1;
				this->PlayMenuSound(eSYSSOUND_OK);
			} else {
				result = -1;
				this->PlayMenuSound(eSYSSOUND_BACK);
			}
		}
		if (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK)) {
			result = -1;
			this->PlayMenuSound(eSYSSOUND_BACK);
		}
	}
	this->modelShown[0x19] = 1;
	this->modelShown[0x1D] = 1;
	if (this->eraseAllBoxEntry == ANSWER_YES) {
		this->modelShown[0x1C] = 1;
		this->modelShown[0x17] = 1;
	} else {
		this->modelShown[0x1B] = 1;
		this->modelShown[0x18] = 1;
	}
	return result;
}

// Address: 0x00133350
// Status: matching
// Hides the box with yes and no. A loop: with memset it compiles differently.
void CGraffitiMenu::HideYesNoModels() {
	for (int i = 0x1E; i <= 0x24; i++) {
		this->modelShown[i] = 0;
	}
}

// Address: 0x00133370
// Status: matching
// Draws the box with yes and no; the lit ones, 0x1F and 0x23, are blended.
void CGraffitiMenu::DrawYesNoModels() {
	for (int i = 0x1E; i <= 0x24; i++) {
		if (this->modelShown[i]) {
			PushMatrix();
			Translate(2.0f, 3.0f, 102.0f);
			g_pMGameGLInterface->SetDepthBias(-10.0f);
			if (i == 0x1F || i == 0x23) {
				this->models[i]->drawMode = eMODELDRAW_BYMATERIAL;
				SET_MODEL_FLAG(this->models[i], eMODELFLAG_LIT, TRUE);
				this->models[i]->Draw(0, 0);
			} else {
				this->models[i]->drawMode = eMODELDRAW_PLAIN;
				this->models[i]->SetPartColour(0xFFFFFFFF);
				SET_MODEL_FLAG(this->models[i], eMODELFLAG_LIT, FALSE);
				this->models[i]->Draw(0, 0);
			}
			g_pMGameGLInterface->SetDepthBias(0.0f);
			PopMatrix();
		}
	}
}

// Address: 0x00133450
// Status: matching
// Draws "NO.", the number of the cell under the cursor and, when it holds a good save, the size of its tag.
void CGraffitiMenu::DrawCellNumber() {
	D3DCOLOR white;
	D3DCOLOR green;
	if (this->alpha >= 1.0f) {
		white = 0xFFFFFFFF;
		green = 0xFF00FF00;
	} else {
		int a = (int)(this->alpha * 255.0f);
		white = (a << 24) | 0xFFFFFF;
		green = (a << 24) | 0xFF00;
	}
	if (this->column >= 0 && this->column <= 6) {
		int number = (this->row + this->page * 4) * 7 + 1 + this->column;
		int hundreds;
		int tens;
		int ones;
		if (number >= 100) {
			hundreds = number / 100;
			tens = (number - hundreds * 100) / 10;
			ones = number - (hundreds * 10 + tens) * 10;
		} else if (number >= 10) {
			hundreds = 0;
			tens = number / 10;
			ones = number - tens * 10;
		} else {
			hundreds = 0;
			tens = 0;
			ones = number & 0xF;
		}
		drawTextNow(304.0f, 412.0f, 1.0f, white, 0.8f, 0.6f, "NO.");
		drawTextNow(336.0f, 412.0f, 1.0f, white, 0.8f, 0.6f, g_digitStrings[hundreds]);
		drawTextNow(348.0f, 412.0f, 1.0f, white, 0.8f, 0.6f, g_digitStrings[tens]);
		drawTextNow(360.0f, 412.0f, 1.0f, white, 0.8f, 0.6f, g_digitStrings[ones]);
		if (this->slotGood[number - 1]) {
			drawTextNow(392.0f, 412.0f, 1.0f, green, 1.0f, 0.6f, g_tagSizeNames[this->slotTagSize[number - 1]]);
		}
	}
}

// Address: 0x00133640
// Status: matching
// Draws the number of the collected tag under the cursor. The digits are split in three arms: with one if
// inside the other it compiles differently.
void CGraffitiMenu::DrawCellDigits() {
	int number = (this->row + this->tagType * 4) * 7 + 1 + this->column;
	int ones;
	int hundreds;
	int tens;
	if (number >= 100) {
		hundreds = number / 100;
		tens = (number - hundreds * 100) / 10;
		ones = number - (hundreds * 10 + tens) * 10;
	} else if (number >= 10) {
		hundreds = 0;
		tens = number / 10;
		ones = number - tens * 10;
	} else {
		hundreds = 0;
		tens = 0;
		ones = number & 0xF;
	}
	drawTextNow(344.0f, 409.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.5f, g_digitStrings[hundreds]);
	drawTextNow(356.0f, 409.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.5f, g_digitStrings[tens]);
	drawTextNow(368.0f, 409.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.5f, g_digitStrings[ones]);
}

// Address: 0x00133750
// Status: matching
// Draws a number up to 999 as three digits.
void CGraffitiMenu::DrawNumber(UINT number, float x, float y) {
	UINT hundreds;
	UINT tens;
	if (number > 999) {
		number = 999;
	}
	if (number >= 100) {
		hundreds = number / 100;
	} else {
		hundreds = 0;
	}
	UINT rest = number - hundreds * 100;
	if (rest >= 10) {
		tens = rest / 10;
	} else {
		tens = 0;
	}
	drawTextNow(x, y, 1.0f, 0xFF000000, 0.6f, 0.8f, g_bigDigitStrings[hundreds]);
	drawTextNow(x + 10.0f, y, 1.0f, 0xFF000000, 0.6f, 0.8f, g_bigDigitStrings[tens]);
	drawTextNow(x + 20.0f, y, 1.0f, 0xFF000000, 0.6f, 0.8f, g_bigDigitStrings[number - (hundreds * 10 + tens) * 10]);
}

// Address: 0x00133850
// Status: matching
// The messages of the save and load pages, in Japanese.
void CGraffitiMenu::MessageJapanese(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\212Y\223\226\202\267\202\351\203T\203C\203Y\202\314\203O\203\211\203t\203B\203e\203B\201E\203f\201[\203^\202\314\225\333\221\266");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\202\311\225K\227v\202\310\213\363\202\253\203u\203\215\203b\203N\202\252\202\240\202\350\202\334\202\271\202\361\201B");
		drawTextNow(65.0f, 206.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B");
		return;
	case eGRAFFITIMESSAGE_SAVES:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\203O\203\211\203t\203B\203e\203B\201E\203f\201[\203^\202\360\225\333\221\266\222\206\202\305\202\267\201B");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Xbox\202\314\223d\214\271\202\360\220\330\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B");
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\203f\201[\203^\202\314\217\221\202\253\202\261\202\335\202\311\216\270\224s\202\265\202\334\202\265\202\275\201B");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B");
		return;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "GRAFFITI     \202\360\223\307\202\335\202\261\202\337\202\334\202\271\202\361\201B");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\221\261\202\257\202\304\202\255\202\276\202\263\202\242\201B");
		this->DrawNumber(this->saveNumber, 139.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "\212G\202\314\203f\201[\203^\202\360\223\307\202\335\202\261\202\335\222\206\202\305\202\267\201B");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Xbox\226{\221\314\202\314\223d\214\271\202\360\220\330\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B");
		return;
	}
}

// Address: 0x00133A50
// Status: matching
// The same in English
void CGraffitiMenu::MessageEnglish(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "You do not have enough free blocks to save");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "that size graffiti,");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Press the A button to continue.");
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Saving graffiti data.");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please don\'t turn off your Xbox console.");
		return;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Unable to load GRAFFITI     .");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Press the A button to continue.");
		this->DrawNumber(this->saveNumber, 275.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_SAVES:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Saving graffiti data.");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please don\'t turn off your Xbox console.");
		return;
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Loading graffiti data.");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please don\'t remove memory units");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "or disconnect any controllers.");
		return;
	}
}

// Address: 0x00133C80
// Status: matching
// The same in French; message 3 has no text
void CGraffitiMenu::MessageFrench(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Tu n\'as pas assez de blocs de m\351moire ");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "libres pour sauvegarder un graffiti ");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "de cette taille. ");
		drawTextNow(65.0f, 206.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Appuie sur le bouton A pour continuer.");
		return;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Chargement de Graffiti\201@\201@ impossible. ");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Appuyer sur A pour continuer.");
		this->DrawNumber(this->saveNumber, 269.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
	case eGRAFFITIMESSAGE_SAVES:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Sauvegarde deun graffiti de cette taille");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "en cours. ");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Ne pas \351teindre la console Xbox.");
		return;
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		return;
	}
}

// Address: 0x00133EA0
// Status: matching
// The same in German; the messages 0, 2 and 3 have no text
void CGraffitiMenu::MessageGerman(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Du hast nicht gen\374gend Bl\366cke frei, ");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "um ein Graffiti dieser Gr\366\337e zu speichern.");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Dr\374cke die A-Taste, um weiterzuspielen.");
		break;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Graffiti\201@\201@\201@kann nicht geladen werden.");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Weiter mit A-Taste.");
		this->DrawNumber(this->saveNumber, 143.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
	case eGRAFFITIMESSAGE_SAVES:
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		break;
	}
}

// Address: 0x00134020
// Status: matching
// The same in Spanish; the messages 0, 2 and 3 have no text
void CGraffitiMenu::MessageSpanish(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "No tienes suficientes bloques de memoria ");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "para guardar un graffiti de ese tama\361o. ");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Presiona el bot\363n A para continuar.");
		break;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Imposible cargar Graffiti    .");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Presione A para continuar.");
		this->DrawNumber(this->saveNumber, 282.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
	case eGRAFFITIMESSAGE_SAVES:
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		break;
	}
}

// Address: 0x001341A0
// Status: matching
// The same in Italian; three of the messages have no text
void CGraffitiMenu::MessageItalian(UINT message) {
	switch (message) {
	case eGRAFFITIMESSAGE_DISKFULL:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Non hai sufficienti blocchi liberi per ");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "salvare un graffito cos\354 grande. ");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Premi il pulsante A per continuare.");
		break;
	case eGRAFFITIMESSAGE_NOTREAD:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Impossibile caricare Graffiti    .");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Premere A per continuare.");
		this->DrawNumber(this->saveNumber, 313.0f, 140.0f);
		return;
	case eGRAFFITIMESSAGE_NOTWRITTEN:
	case eGRAFFITIMESSAGE_SAVES:
	case eGRAFFITIMESSAGE_LOADS:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		drawTextNow(65.0f, 184.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "");
		break;
	}
}

// Address: 0x00134320
// Status: matching
// Draws the message of the save and load pages in the language of the game.
void CGraffitiMenu::ShowSaveMessage(int message) {
	switch (g_Language.Get()) {
	case eLANGUAGE_JA:
		this->MessageJapanese(message);
		return;
	case eLANGUAGE_EN:
		this->MessageEnglish(message);
		return;
	case eLANGUAGE_FR:
		this->MessageFrench(message);
		return;
	case eLANGUAGE_DE:
		this->MessageGerman(message);
		return;
	case eLANGUAGE_ES:
		this->MessageSpanish(message);
		return;
	case 5:
		this->MessageItalian(message);
	}
}

// Address: 0x001343C0
// Status: matching
// The box that asks whether to leave the page: 1 for yes, -1 for no or B, 0 while nothing is chosen.
int CGraffitiMenu::InputLeaveBox(int unused) {
	int result = 0;
	if (this->padState == 0) {
		if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
			this->leaveBoxEntry = ANSWER_YES;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
		if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
			this->leaveBoxEntry = ANSWER_NO;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
		if (this->leaveBoxEntry < 0 || this->leaveBoxEntry > 1) {
			this->leaveBoxEntry = ANSWER_NO;
		}
		if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
			if (this->leaveBoxEntry == ANSWER_YES) {
				result = 1;
				this->PlayMenuSound(eSYSSOUND_OK);
			} else {
				result = -1;
				this->PlayMenuSound(eSYSSOUND_BACK);
			}
		}
		if (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK)) {
			result = -1;
			this->PlayMenuSound(eSYSSOUND_BACK);
		}
	}
	this->modelShown[0x20] = 1;
	this->modelShown[0x24] = 1;
	if (this->leaveBoxEntry == ANSWER_YES) {
		this->modelShown[0x23] = 1;
		this->modelShown[0x1E] = 1;
	} else {
		this->modelShown[0x22] = 1;
		this->modelShown[0x1F] = 1;
	}
	return result;
}

// Address: 0x00134490
// Status: matching
// Draws the box that asks to reconnect the active controller.
void CGraffitiMenu::showReconnectControllerMessage() {
	PushIdentityMatrix();
	g_pMGameGLInterface->SetDepthBias(-10.0f);
	if (this->state == STATE_PICK_PAGE || this->state == STATE_OPEN_PAGE) {
		TranslateZ(949.0f);
	} else {
		TranslateZ(100.0f);
	}
	this->listModels[121]->SetPartColour(-1);
	this->listModels[121]->alphaOverride = 1.0f;
	this->listModels[121]->drawMode = eMODELDRAW_PLAIN;
	SET_MODEL_FLAG(this->listModels[121], eMODELFLAG_LIT, FALSE);
	this->listModels[121]->Draw(0, 0);
	g_pMGameGLInterface->SetDepthBias(0.0f);
	PopMatrix();
	UINT controller = g_activeController;
	switch (g_Language.Get()) {
	case eLANGUAGE_JA:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	case eLANGUAGE_EN:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please reconnect the controller");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	case eLANGUAGE_FR:
		drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	case eLANGUAGE_DE:
		// a defect, also in the two languages below: both lines are drawn at the same height
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please reconnect the controller");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	case eLANGUAGE_ES:
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please reconnect the controller");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	case 5:
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please reconnect the controller");
		drawTextNow(65.0f, 162.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, reconnectController[g_Language.Get()][controller]);
		break;
	}
}

// Address: 0x0022C608
char * g_digitStrings[10] = {
	"0",
	"1",
	"2",
	"3",
	"4",
	"5",
	"6",
	"7",
	"8",
	"9"
};

// Address: 0x0022C630
char * g_tagSizeNames[5] = {
	"SS",
	"\202r",
	"\202l",
	"\202k",
	"XL"
};

// Address: 0x0022C644
char * g_bigDigitStrings[10] = {
	"0",
	"1",
	"2",
	"3",
	"4",
	"5",
	"6",
	"7",
	"8",
	"9"
};

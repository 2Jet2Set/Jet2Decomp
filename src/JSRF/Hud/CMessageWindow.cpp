/* JSRF Decompilation: JSRF/Hud/CMessageWindow.cpp
CMessageWindow, a window with a text, and the base of the transmission windows.
*/

#include "CMessageWindow.hpp"
#include "CSpriteChild.hpp" // CSpriteChild
#include "CScrollingTransmission.hpp"
#include "../Files/Files.hpp"

// Where the message box of each kind is put (a pair of floats per kind)
// Address: 0x0021FEC0
static float g_messageBoxPlaces[6][2] = {
	{ 150.0f, 346.0f }, { 110.0f, 60.0f }, { 190.0f, 170.0f },
	{ 110.0f, 45.0f }, { 110.0f, 386.0f }, { 110.0f, 386.0f },
};

// Address: 0x000FD870
// Status: matching
// Keeps a copy of the text, makes the sprite of the kind, for a balloon with the
// icon of the character, and clears the state.
CMessageWindow::CMessageWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices)
	: CActBase(lpParent, ActID, ActFlag) {
	this->row = kind;
	this->iconCharacter = iconCharacter;
	this->text = NULL;
	UINT length = TextLength(str);
	char * copy = new char[length];
	this->text = copy;
	memcpy(copy, str, length);
	this->canSkip = canSkip;
	this->sprite = NULL;
	this->choices = choices;
	this->flags = 0;
	this->state = STATE_NEW;
	this->counter = 0;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->charDelay = charDelay;
	switch (this->row) {
	case eMESSAGEWINDOW_BALLOON:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0);
		new CCharacterIcon(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, this->iconCharacter);
		break;
	case eMESSAGEWINDOW_BOARD:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 1);
		break;
	}
	this->buttonPrompt = 0;
}

// Address: 0x000FD9B0
// Status: matching
CMessageWindow::~CMessageWindow() {
	if (this->text != NULL) {
		delete[] this->text;
		this->text = NULL;
	}
}

// Address: 0x000FDA20
// Status: matching
// Makes the message box of the kind row (the position and the style differ by kind), lets it write each new
// line, waits for it to end, then tells the creator and deletes the window.
void CMessageWindow::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_NEW;
	case STATE_OPENS:
		this->state = STATE_RUNS;
		this->flags |= FLAG_WRITE;
		this->messageBox = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		switch (this->row) {
		case eMESSAGEWINDOW_BALLOON:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0xFFFFFF, this->text, this->charDelay, this->canSkip, this->choices, 0);
			break;
		case eMESSAGEWINDOW_BOARD:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0, this->text, this->charDelay, this->canSkip, this->choices, 0);
			break;
		case eMESSAGEWINDOW_CENTRE:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0xFFFFFF, this->text, this->charDelay, this->canSkip, this->choices, CTextBox::STYLE_FROM_BOTTOM | CTextBox::STYLE_CENTRED);
			break;
		case eMESSAGEWINDOW_TOP:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0xFFFFFF, this->text, this->charDelay, this->canSkip, this->choices, 0);
			break;
		case eMESSAGEWINDOW_BOTTOM:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0xFFFFFF, this->text, this->charDelay, this->canSkip, this->choices, 0);
			break;
		case eMESSAGEWINDOW_BOTTOMCENTRED:
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_messageBoxPlaces[this->row][0], g_messageBoxPlaces[this->row][1], 0xFFFFFF, this->text, this->charDelay, this->canSkip, this->choices, CTextBox::STYLE_CENTRED);
			break;
		}
		break;
	case STATE_RUNS:
		if (this->flags & FLAG_DONE) {
			this->counter = 0;
			this->state = STATE_CLOSES;
		} else if (this->flags & FLAG_NEW_LINE) {
			this->counter = 0;
			this->state = STATE_NEW_LINE;
		}
		break;
	case STATE_NEW_LINE:
		this->state = STATE_RUNS;
		this->flags |= FLAG_WRITE;
		break;
	case STATE_CLOSES:
		if (!(this->flags & FLAG_ICON)) {
			this->state = STATE_ENDS;
		}
		break;
	case STATE_ENDS:
		CMessageWindowManager * creator = (CMessageWindowManager *)this->getParentAction();
		creator->WindowEnded(this->row);
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000FDCD0
// Status: matching
// Draws the sprite at the position (a balloon a little lower).
void CMessageWindow::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2: {
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		if (this->sprite != NULL) {
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			PushMatrix();
			IdentityMatrix();
			TranslateCoord(&this->position.x);
			if (this->row == eMESSAGEWINDOW_BALLOON) {
				TranslateY(1.0f);
			}
			this->sprite->Draw(NULL, 0.0f);
			PopMatrix();
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
		}
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	}
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.5f;
		break;
	}
}

// Address: 0x000FDDC0
// Status: matching
// Asks the window to end (unless it already does).
void CMessageWindow::RequestEnd() {
	if (this->state != STATE_ENDS) {
		this->flags |= FLAG_END;
		this->counter = 0;
		this->state = STATE_CLOSES;
	}
}

// Address: 0x000FDDE0
// Status: matching
void CMessageWindow::RequestNextLine() {
	this->flags |= FLAG_TURN_PAGE;
}

// Address: 0x000FDDF0
// Status: matching
// Makes (enabled nonzero) or deletes the A button (CSpriteChild) shown while the text waits for a press.
void CMessageWindow::SetButtonPrompt(int enabled) {
	if (enabled != 0) {
		D3DVECTOR place;
		place.x = 53.0f;
		place.y = g_messageBoxPlaces[this->row][1] * -0.1f - 5.0f;
		place.z = 0.0f;
		if (this->buttonPrompt == 0) {
			this->buttonPrompt = g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CSpriteChild(this, (eACTID)this->buttonPrompt, eACTFLAG_SORTED2, eSPRITEFILE_SPRNORM, -1, 0x69, 0x11, &place, NULL, NULL, NULL, 0.0f, 0);
		}
	} else {
		if (this->buttonPrompt != eACTID_ACTSEQUENCE) {
			CActBase * child = g_lpActMan->GetAction((eACTID)this->buttonPrompt);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
		}
		this->buttonPrompt = 0;
	}
}

// Address: 0x000FDF10
// Status: matching
// CMessageWindow::`scalar_deleting_destructor', generated with the vtable.

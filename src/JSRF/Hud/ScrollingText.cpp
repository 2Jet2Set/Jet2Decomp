/* JSRF Decompilation: JSRF/Hud/ScrollingText.cpp
CScrollingText, a line of text that scrolls through the pause screen.
*/

#include "../Menu/CharacterPortraits.hpp"


// Address: 0x00115DD0
// Status: matching
CScrollingText::CScrollingText(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float unusedX, float y, float speed, char * text)
	: CActBase(lpParent, ActID, ActFlag) {
	this->unusedX = unusedX;
	this->y = y;
	this->unused_0x50 = NULL;
	this->state = STATE_NEW;
	this->speed = speed;
	this->text = text;
	this->unused_0x70 = 0;
}

// Address: 0x00115E20
// Status: matching
CScrollingText::~CScrollingText() {
}

// Address: 0x00115E30
// Status: matching
// Scrolls the line to the left, as CMarquee does, and deletes it when the pause screen closes.
void CScrollingText::Exec0CoveredPause() {
	CPauseScreen * menu = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (menu == NULL) {
		if (this != NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else if (menu->flags & CPauseScreen::FLAG_CLOSES) {
		if (this != NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else {
		switch (this->state) {
		case STATE_NEW:
			this->x = 640.0f;
			this->y2 = this->y;
			this->width = TextStringWidth(1.0f, this->text);
			this->state = STATE_SCROLLS;
		case STATE_SCROLLS:
			this->x = this->x - this->speed;
			if (this->x < -this->width) {
				this->x = 640.0f;
			}
			break;
		}
	}
}

// Address: 0x00115EE0
// Status: matching
void CScrollingText::Exec0Default() {
	CPauseScreen * menu = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (menu == NULL) {
		if (this != NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else if (menu->flags & CPauseScreen::FLAG_CLOSES) {
		if (this != NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	}
}

// Address: 0x00115F40
// Status: matching
void CScrollingText::DrawListCoveredPause(unsigned pass) {
	switch (pass) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		drawText(this->x, this->y2, 1.1f, 0xFFFFFFFF, 1.0f, 1.0f, this->text);
	}
}

// Address: 0x00115FA0
// Status: matching
// CScrollingText::`scalar_deleting_destructor', generated with the vtable.

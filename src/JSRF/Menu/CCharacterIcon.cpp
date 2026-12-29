/* JSRF Decompilation: JSRF/Menu/CCharacterIcon.cpp
CCharacterIcon, the character icon of a message window.
*/

#include "CCharacterIcon.hpp"
#include "../Files/Files.hpp"
#include "../Hud/CMessageWindow.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Address: 0x000FF8E0
// Status: matching
CCharacterIcon::CCharacterIcon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int character) :
	CActBase(lpParent, ActID, ActFlag) {
	this->character = character;
	this->sprite = NULL;
	this->icon = NULL;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_NEW;
	this->unused_0x6C = 0;
	this->frame = 0.0f;
	this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 2);
	this->icon = (CModel *)FileGet(eFILETYPE_CHARICON, this->character, 0, 0);
	this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x14);
	((CMessageWindow *)this->m_lpParent)->flags |= CMessageWindow::FLAG_ICON;
}

// Address: 0x000FF9B0
// Status: matching
CCharacterIcon::~CCharacterIcon() {
}

// Address: 0x000FF9C0
// Status: matching
// Runs the sprite's animation in a loop until the text box is gone; then the window is told that the icon goes
// too.
void CCharacterIcon::Exec0Default() {
	CMessageWindow * owner = (CMessageWindow *)this->m_lpParent;
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_NEW;
	case STATE_START:
		this->state = STATE_SHOWN;
		break;
	case STATE_SHOWN:
		if (owner->flags & CMessageWindow::FLAG_DONE) {
			this->unused_0x6C = 0;
			this->state = STATE_LEAVES;
		}
		break;
	case STATE_LEAVES:
		owner->flags &= ~CMessageWindow::FLAG_ICON;
		this->state = STATE_ENDS;
		break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
	this->frame += 1.0f;
	if (this->frame >= (float)this->animation->frames - 1.0f) {
		this->frame = 0.0f;
	}
}

// Address: 0x000FFA80
// Status: matching
// Passes 0, 3, 5 and 8 draw the icon and the sprite; passes 7 sorts it in front.
void CCharacterIcon::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2: {
		BOOL blend = g_alphaBlendEnabled;
		if (g_alphaBlendEnabled != TRUE) {
			g_alphaBlendEnabled = TRUE;
			g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
		}
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushMatrix();
		IdentityMatrix();
		TranslateCoord(&this->position.x);
		if (this->icon != NULL) {
			this->icon->Draw(NULL, 0.0f);
		}
		if (this->sprite != NULL) {
			this->sprite->Draw(this->animation, this->frame);
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (g_alphaBlendEnabled != blend) {
			g_alphaBlendEnabled = blend;
			g_pMGameGLInterface->setAlphaBlendEnabled(blend);
		}
		break;
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x000FFB70
// Status: matching
// CCharacterIcon::`scalar_deleting_destructor', generated with the vtable.

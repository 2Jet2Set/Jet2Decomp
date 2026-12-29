/* JSRF Decompilation: JSRF/Hud/TrickName.cpp
CTrickName, the name of a trick in a player's window.
*/

#include "TrickName.hpp"
#include "../Files/Language.hpp"
#include "../Mission/CMissionWindow.hpp"

// Address: 0x00104490
// Status: matching
// Takes the trick that the parent window has scored.
CTrickName::CTrickName(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row) :
	CActBase(lpParent, ActID, ActFlag) {
	this->row = row;
	this->trick = 0;
	this->state = 0;
	this->counter = 0;
	this->slide = 0.0f;
	this->unused_0x48 = 0;
	this->alpha = 1.0f;
	this->trick = ((CMissionWindow *)this->m_lpParent)->trick;
	this->kind = ((CMissionWindow *)this->m_lpParent)->trickKind;
}

// Address: 0x001044F0
// Status: matching
// Not declared in the original: the implicit destructor.
CTrickName::~CTrickName() {
}

// Address: 0x00104500
// Status: matching
// States: 0 starts (falls into 2), 2 slides in, 3 waits 120 frames, 5 fades out (1/30 a frame), 6 deletes.
void CTrickName::Exec0Default() {
	if (this->m_lpParent != NULL) {
		switch (this->state) {
		case 0:
			this->counter = 0;
			this->alpha = 1.0f;
			this->slide = 0.0f;
			this->state = 2;
		case 2:
			this->slide += 0.1f;
			if (this->slide >= 1.0f) {
				this->slide = 1.0f;
				this->state = 3;
				return;
			}
			break;
		case 3:
			this->counter++;
			if (this->counter > 0x78) {
				this->state = 5;
				return;
			}
			break;
		case 5:
			this->alpha -= (1.0f / 30.0f);
			if (this->alpha < 0.0f) {
				this->alpha = 0.0f;
				this->state = 6;
				return;
			}
			break;
		case 6:
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			break;
		}
	}
}

// Address: 0x001045D0
// Status: matching
// Draws the name of the trick, slid in by its width; the Japanese font is smaller.
void CTrickName::DrawListDefault(unsigned phase) {
	if (this->m_lpParent != NULL && (((CMissionWindow *)this->m_lpParent)->partFlags & eWINDOWPART_TRICKNAME) && this->alpha != 0.0f) {
		float scale = 1.0f;
		if (g_Language.Get() == eLANGUAGE_JA) {
			scale = 0.8f;
		}
		if (this->kind == 3) {
			float width = TextStringWidth(scale, invertTrickNames[g_Language.Get()][this->trick]);
			drawText(g_textRowPositions[this->row][0] - (1.0f - this->slide) * width, g_textRowPositions[this->row][1], 1.1f,
			         rint(this->alpha * 255.0f) << 24 | 0xFFFFFF, scale, scale, invertTrickNames[g_Language.Get()][this->trick]);
		} else if (this->kind < 0) {
			float width = TextStringWidth(scale, airTrickNames[g_Language.Get()][this->trick]);
			drawText(g_textRowPositions[this->row][0] - (1.0f - this->slide) * width, g_textRowPositions[this->row][1], 1.1f,
			         rint(this->alpha * 255.0f) << 24 | 0xFFFFFF, scale, scale, airTrickNames[g_Language.Get()][this->trick]);
		} else {
			float width = TextStringWidth(scale, grindTrickNames[g_Language.Get()][this->kind * 23 + this->trick]);
			drawText(g_textRowPositions[this->row][0] - (1.0f - this->slide) * width, g_textRowPositions[this->row][1], 1.1f,
			         rint(this->alpha * 255.0f) << 24 | 0xFFFFFF, scale, scale, grindTrickNames[g_Language.Get()][this->kind * 23 + this->trick]);
		}
	}
}

// Address: 0x00104790
// Status: matching
// CTrickName::`scalar_deleting_destructor', generated with the vtable.

extern char * g_airTrickNamesJapanese[76];

extern char * g_airTrickNamesEnglish[76];

extern char * g_airTrickNamesFrench[76];

extern char * g_airTrickNamesGerman[76];

extern char * g_airTrickNamesSpanish[75];

extern char * g_grindTrickNamesJapanese[70];

extern char * g_grindTrickNamesEnglish[70];

extern char * g_grindTrickNamesFrench[70];

extern char * g_grindTrickNamesGerman[70];

extern char * g_grindTrickNamesSpanish[69];

extern char ** grindTrickNames[5];

extern char * g_invertTrickNamesJapanese[3];

extern char * g_invertTrickNamesEnglish[3];

extern char * g_invertTrickNamesFrench[3];

extern char * g_invertTrickNamesGerman[3];

extern char * g_invertTrickNamesSpanish[3];

extern char ** invertTrickNames[5];

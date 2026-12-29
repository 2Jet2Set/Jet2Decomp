/* JSRF Decompilation: JSRF/Menu/CMissionEndLabel.cpp
Object 0x0010F500-0x0010F86D: the action CMissionEndLabel (vtable 0x001D24F0, 16 slots; the
exception handler 0x00189CCB serves its constructor).

*/

#include "CMissionEndLabel.hpp"
#include "CMissionEndMenu.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"

// Address: 0x0010F500
// Status: matching
// Reads the cursor of its parent, and from the mission (id 9) the kind of mission that the block of
// FillPauseSummary points at. The block is not made without a mission and then not read.
CMissionEndLabel::CMissionEndLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	CMissionEndMenu * owner = (CMissionEndMenu *)this->getParentAction();
	this->missionKind = 0;
	if (g_lpActMan->GetAction(eACTID_MISSION) != NULL) {
		MissionStats out;
		FillPauseSummary(&out);
		if (out.pauseOptions != NULL) {
			this->missionKind = out.pauseOptions->missionKind;
		}
	}
	this->noiseBottom = NULL;
	this->restartIcon = NULL;
	this->returnIcon = NULL;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->unused_0x60 = 0;
	this->unused_0x64 = 0;
	this->shownCursor = owner->cursor;
	this->timer = 0.0f;
	this->noiseBottom = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 4);
	this->restartIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 7);
	this->returnIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 5);
}

// Address: 0x0010F610
// Status: matching
CMissionEndLabel::~CMissionEndLabel() {
}

// Address: 0x0010F620
// Status: matching
// Counts the timer up and wraps it at half a second; a move of the cursor of the parent starts
// it again.
void CMissionEndLabel::Exec0Default() {
	this->timer = this->timer + (1.0f / 60.0f);
	if (this->timer >= 0.5f) {
		this->timer = 0.0f;
	}
	CMissionEndMenu * owner = (CMissionEndMenu *)this->getParentAction();
	if (owner != NULL && this->shownCursor != owner->cursor) {
		this->shownCursor = owner->cursor;
		this->timer = 0.0f;
	}
}

inline void CMissionEndLabel::Exec0Event() {
	Exec0Default();
}

// Address: 0x0010F670
// Status: matching
// Passes 0 and 8 draw the first sprite, the return and the restart icon, the one under the cursor of
// the parent (0 return, 1 restart) tinted with the alpha that the timer gives, and the text of
// that entry below them; pass 7 sorts the action in front. In the mission kinds 9 to 12 the
// entry 0 has the third text.
void CMissionEndLabel::DrawListDefault(unsigned phase) {
	CMissionEndMenu * owner = (CMissionEndMenu *)this->getParentAction();
	switch (phase) {
	case 0:
	case 8: {
		int alpha = rint(this->timer * 255.0f);
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		if (this->noiseBottom != NULL) {
			this->noiseBottom->Draw(NULL, 0.0f);
		}
		if (this->returnIcon != NULL) {
			if (owner->cursor == 0) {
				this->returnIcon->SetPartColour(alpha | 0xFFFFFF00);
			}
			this->returnIcon->Draw(NULL, 0.0f);
			if (owner->cursor == 0) {
				this->returnIcon->SetPartColour(0xFFFFFFFF);
			}
		}
		if (this->restartIcon != NULL) {
			if (owner->cursor == 1) {
				this->restartIcon->SetPartColour(alpha | 0xFFFFFF00);
			}
			this->restartIcon->Draw(NULL, 0.0f);
			if (owner->cursor == 1) {
				this->restartIcon->SetPartColour(0xFFFFFFFF);
			}
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (this->missionKind >= 9 && this->missionKind <= 12) {
			if (owner->cursor == 0) {
				float width = TextStringWidth(0.8f, g_missionEndTexts[g_Language.Get()][2]);
				drawText(580.0f - width, 410.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_missionEndTexts[g_Language.Get()][2]);
			} else {
				float width = TextStringWidth(0.8f, g_missionEndTexts[g_Language.Get()][owner->cursor]);
				drawText(580.0f - width, 410.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_missionEndTexts[g_Language.Get()][owner->cursor]);
			}
		} else {
			float width = TextStringWidth(0.8f, g_missionEndTexts[g_Language.Get()][owner->cursor]);
			drawText(580.0f - width, 410.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_missionEndTexts[g_Language.Get()][owner->cursor]);
		}
		break;
	}
	case 7:
		this->m_fZ = 1.1f;
		break;
	}
}

// 0x0010F850 is the scalar deleting destructor (slot 0), generated with the destructor.

// Address: 0x0010F850
// Status: matching
// CMissionEndLabel::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x002216FC
char * g_missionEndTextsJapanese[3] = {
	"\203^\203C\203g\203\213\202\311\202\340\202\307\202\351\201H",
	"\203\212\203g\203\211\203C",
	"\203K\203\214\201[\203W\202\311\202\340\202\307\202\351"
};

// Address: 0x00221708
char * g_missionEndTextsEnglish[3] = {
	"RETURN TO TITLE?",
	"Retry",
	"RETURN TO GARAGE?"
};

// Address: 0x00221714
char * g_missionEndTextsFrench[3] = {
	"RETURN TO TITLE?(Fr)",
	"Retry(Fr)",
	"RETURN TO GARAGE?"
};

// Address: 0x00221720
char * g_missionEndTextsGerman[3] = {
	"RETURN TO TITLE?(Ger)",
	"Retry(Gr)",
	"RETURN TO GARAGE?"
};

// Address: 0x0022172C
char * g_missionEndTextsSpanish[3] = {
	"RETURN TO TITLE?(Esp)",
	"Retry(Esp)",
	"RETURN TO GARAGE?"
};

extern char * g_missionEndTextsJapanese[3];
extern char * g_missionEndTextsEnglish[3];
extern char * g_missionEndTextsFrench[3];
extern char * g_missionEndTextsGerman[3];
extern char * g_missionEndTextsSpanish[3];
// Address: 0x00221738
char * * g_missionEndTexts[5] = {
	(char * *)g_missionEndTextsJapanese,
	(char * *)g_missionEndTextsEnglish,
	(char * *)g_missionEndTextsFrench,
	(char * *)g_missionEndTextsGerman,
	(char * *)g_missionEndTextsSpanish
};

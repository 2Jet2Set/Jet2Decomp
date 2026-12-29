/* JSRF Decompilation: JSRF/Hud/CScoreCounter.cpp
CScoreCounter, the score in a player's window.
*/

#include "CScoreCounter.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// Address: 0x0010A390
// Status: matching
// Without a quad batch the action deletes itself.
CScoreCounter::CScoreCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	this->shown = this->value = owner->GetPlayerWord(ePLAYERWORD_SCORE);
	WriteDigits(this->value, 7, this->digits, 0);
	for (int i = 0; i < 7; i++) {
		this->next[i] = -1;
	}
	this->quad = NULL;
	this->state = STATE_NEW;
	if (g_drawFactory->CreateQuadBatch(0xF, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
		for (int i = 0; i < 4; i++) {
			this->label[i].colour = -1;
			this->label[i].specular = 0xFFFFFF;
			this->vertices[i].colour = -1;
			this->vertices[i].specular = 0xFFFFFF;
		}
		this->label[0].x = g_hudGlyphPositions[eHUDGLYPH_SCORE][0];
		this->label[0].y = g_hudGlyphPositions[eHUDGLYPH_SCORE][1];
		this->label[1].x = g_hudGlyphSizes[eHUDGLYPH_SCORE][0] + this->label[0].x;
		this->label[1].y = this->label[0].y;
		this->label[2].x = this->label[0].x;
		this->label[2].y = g_hudGlyphSizes[eHUDGLYPH_SCORE][1] + this->label[0].y;
		this->label[3].x = this->label[1].x;
		this->label[3].y = this->label[2].y;
		this->label[0].u = g_hudGlyphs[eHUDGLYPH_SCORE].u0;
		this->label[0].v = g_hudGlyphs[eHUDGLYPH_SCORE].v0;
		this->label[1].u = g_hudGlyphs[eHUDGLYPH_SCORE].u1;
		this->label[1].v = g_hudGlyphs[eHUDGLYPH_SCORE].v0;
		this->label[2].u = g_hudGlyphs[eHUDGLYPH_SCORE].u0;
		this->label[2].v = g_hudGlyphs[eHUDGLYPH_SCORE].v1;
		this->label[3].u = g_hudGlyphs[eHUDGLYPH_SCORE].u1;
		this->label[3].v = g_hudGlyphs[eHUDGLYPH_SCORE].v1;
	}
}

// Address: 0x0010A580
// Status: matching
CScoreCounter::~CScoreCounter() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x0010A5E0
// Status: matching
// Follows the score of the owner: for a new number next has the digits that differ, -1 for the others, and they
// roll up in 20 steps.
void CScoreCounter::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case STATE_NEW:
		this->shown = this->value = owner->GetPlayerWord(ePLAYERWORD_SCORE);
		WriteDigits(this->value, 7, this->digits, 0);
		for (int i = 0; i < 7; i++) {
			this->next[i] = -1;
		}
		this->state = STATE_WAITS;
	case STATE_WAITS:
		this->value = owner->GetPlayerWord(ePLAYERWORD_SCORE);
		if (this->value != this->shown) {
			WriteDigits(this->shown, 7, this->digits, 0);
			WriteDigits(this->value, 7, this->next, 0);
			for (int i = 0; i < 7; i++) {
				if (this->next[i] == this->digits[i]) {
					this->next[i] = -1;
				}
			}
			this->shown = this->value;
			this->state = STATE_ROLLS;
			this->counter = 0;
			this->slide = 0.0f;
		}
		break;
	case STATE_ROLLS:
		this->counter++;
		float step = (float)this->counter * 0.05f;
		this->slide = step * 19.0f;
		if (this->counter > 0x13) {
			this->state = STATE_WAITS;
			for (int i = 0; i < 7; i++) {
				this->next[i] = -1;
			}
			WriteDigits(this->shown, 7, this->digits, 0);
		}
		break;
	}
}

// Address: 0x0010A750
// Status: matching
// Draws the seven digits and the label. A digit that rolls is drawn twice, the old one leaving at the top and
// the new one coming in from below.
void CScoreCounter::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		owner->SetCameraViewport(&g_playerViewports[owner->GetViewportIndex()]);
		if (owner->partFlags & eWINDOWPART_SCORE) {
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			if (g_texIndexPerStage[0] != this->texIndex) {
				g_texIndexPerStage[0] = this->texIndex;
				g_pMGameGLInterface->setTextureByIndex(0, this->texIndex);
			}
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}
			if (this->quad->BeginBatch() >= 0) {
				for (int i = 0; i < 7; i++) {
					// both arms write their quad whole: with the first x ahead of the
					// test it compiles differently
					if (this->next[i] == -1) {
						this->vertices[0].x = g_digitPositions[i][0];
						this->vertices[0].y = g_digitPositions[i][1];
						this->vertices[1].x = this->vertices[0].x + 16.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 19.0f;
						this->vertices[3].x = this->vertices[0].x + 16.0f;
						this->vertices[3].y = this->vertices[0].y + 19.0f;
						this->vertices[0].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[0].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[1].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[1].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[2].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[2].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->vertices[3].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[3].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
					} else {
						this->vertices[0].x = g_digitPositions[i][0];
						this->vertices[0].y = g_digitPositions[i][1] - this->slide;
						this->vertices[1].x = this->vertices[0].x + 16.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 19.0f;
						this->vertices[3].x = this->vertices[0].x + 16.0f;
						this->vertices[3].y = this->vertices[0].y + 19.0f;
						this->vertices[0].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[0].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[1].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[1].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[2].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[2].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->vertices[3].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[3].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
						this->vertices[0].x = g_digitPositions[i][0];
						this->vertices[0].y = (g_digitPositions[i][1] + 19.0f) - this->slide;
						this->vertices[1].x = this->vertices[0].x + 16.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 19.0f;
						this->vertices[3].x = this->vertices[0].x + 16.0f;
						this->vertices[3].y = this->vertices[0].y + 19.0f;
						this->vertices[0].u = g_hudDigitGlyphs[this->next[i]].u0;
						this->vertices[0].v = g_hudDigitGlyphs[this->next[i]].v0;
						this->vertices[1].u = g_hudDigitGlyphs[this->next[i]].u1;
						this->vertices[1].v = g_hudDigitGlyphs[this->next[i]].v0;
						this->vertices[2].u = g_hudDigitGlyphs[this->next[i]].u0;
						this->vertices[2].v = g_hudDigitGlyphs[this->next[i]].v1;
						this->vertices[3].u = g_hudDigitGlyphs[this->next[i]].u1;
						this->vertices[3].v = g_hudDigitGlyphs[this->next[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
					}
				}
				this->quad->WriteQuad(this->label, FALSE);
				this->saved = this->quad->EndBatch();
				this->quad->SetDepth(1.4f, 0.0f);
				this->quad->DrawQuads(this->saved);
			}
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
		}
		owner->SetCameraScreenViewport();
		return;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x0010ABB0
// Status: matching
// CScoreCounter::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00220C80
float g_digitPositions[7][2] = { { 51.0f, 42.0f }, { 67.0f, 42.0f }, { 83.0f, 42.0f }, { 99.0f, 42.0f }, { 115.0f, 42.0f }, { 131.0f, 42.0f }, { 147.0f, 42.0f } };

// Address: 0x00220CB8
D3DRECT g_playerViewports[11] = {
	{ 0x33, 0x2a, 0xd2, 0x3d },
	{ 0x33, 0x2a, 0xd2, 0x3d },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 },
	{ 0x13, 0x20, 0xb2, 0x33 }
};

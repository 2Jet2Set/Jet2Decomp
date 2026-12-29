/* JSRF Decompilation: JSRF/Hud/ComboScore.cpp
Object 0x000FFB90-0x001005ED: the action CComboScore (vtable 0x001D1CB0, 16
slots; the exception handler 0x00189828 serves its constructor and destructor).

The window is the counter of a mission manager window: the owner (an
CMissionWindow found by id) answers GetPlayerWord(0xD, 0xE, 0xF) with three
numbers that WriteDigits turns into glyph indices (trickDigits and multiplierDigits have
four digits, comboDigits eight). The glyphs are quads of
the texture FileGet(eFILETYPE_SPRNORM, 0, 0, 0), slid in from the left by
`slide` and faded by `alpha` (the first two numbers) and `alpha2` (the third).

Data: 0x0021FEF0-0x0021FF6F (the x of the glyphs: 4 + 4 + 8 positions); the six
floats at 0x0021FF70-0x0021FF87 are not read by this object's code.
*/

#include "ComboScore.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// The x of the glyphs of the first number, of the second, and of the third
// Address: 0x0021FEF0
static GlyphPosition g_firstNumberGlyphs[4] = {
	{ 51.0f, 79.0f }, { 67.0f, 79.0f }, { 83.0f, 79.0f }, { 99.0f, 79.0f },
};
// Address: 0x0021FF10
static GlyphPosition g_secondNumberGlyphs[4] = {
	{ 131.0f, 79.0f }, { 147.0f, 79.0f }, { 163.0f, 79.0f }, { 179.0f, 79.0f },
};
// Address: 0x0021FF30
static GlyphPosition g_thirdNumberGlyphs[8] = {
	{ 91.0f, 79.0f }, { 107.0f, 79.0f }, { 123.0f, 79.0f }, { 139.0f, 79.0f },
	{ 155.0f, 79.0f }, { 171.0f, 79.0f }, { 187.0f, 79.0f }, { 203.0f, 79.0f },
};

// Address: 0x000FFB90
// Status: matching
// Makes the window for ownerId (the object that counts), of the row `row`.
CComboScore::CComboScore(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->kind = row;
	this->quad = NULL;
	this->trickScore = 0;
	this->multiplier = 0;
	this->comboScore = 0;
	this->slide = 0.0f;
	this->alpha2 = 0.0f;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	this->shownTrickScore = this->trickScore = owner->GetPlayerWord(0xD);
	this->shownMultiplier = this->multiplier = owner->GetPlayerWord(0xE);
	this->shownComboScore = this->comboScore = owner->GetPlayerWord(0xF);
	WriteDigits(this->trickScore, 4, this->trickDigits, -1);
	WriteDigits(this->multiplier, 4, this->multiplierDigits, -1);
	WriteDigits(this->comboScore, 8, this->comboDigits, -1);
	this->state = 0;
	this->counter = 0;
	this->alpha = 1.0f;
	if (g_drawFactory->CreateQuadBatch(0x10, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, 0, 0));
	}
}

// Address: 0x000FFD10
// Status: matching
CComboScore::~CComboScore() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x000FFD70
// Status: matching
// Follows the numbers of the owner: new digits slide the window in again. The
// states: 0 starts (falls into 2), 2 slides in (0.1 per frame), 1 fades in the
// third number, 3 waits 0x78 frames, 4 slides in again, 5 fades out, 6 deletes.
void CComboScore::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner != NULL) {
		this->trickScore = owner->GetPlayerWord(0xD);
		this->multiplier = owner->GetPlayerWord(0xE);
		this->comboScore = owner->GetPlayerWord(0xF);
		if (this->trickScore != this->shownTrickScore || this->multiplier != this->shownMultiplier || this->comboScore != this->shownComboScore) {
			this->shownTrickScore = this->trickScore;
			this->shownMultiplier = this->multiplier;
			this->shownComboScore = this->comboScore;
			WriteDigits(this->trickScore, 4, this->trickDigits, -1);
			WriteDigits(this->multiplier, 4, this->multiplierDigits, -1);
			WriteDigits(this->comboScore, 8, this->comboDigits, -1);
			this->counter = 0;
			this->alpha = 1.0f;
			this->slide = 0.0f;
			if (this->state >= 3) {
				this->state = 4;
			}
		}
		switch (this->state) {
		case 0:
			this->counter = 0;
			this->alpha = 1.0f;
			this->slide = 0.0f;
			this->alpha2 = 0.0f;
			this->state = 2;
		case 2:
			this->slide += 0.1f;
			if (this->slide >= 1.0f) {
				this->slide = 1.0f;
				this->state = 1;
			}
			break;
		case 1:
			this->alpha2 += 0.1f;
			if (this->alpha2 >= 1.0f) {
				this->alpha2 = 1.0f;
				this->state = 3;
			}
			break;
		case 3:
			this->counter++;
			if (this->counter > 0x78) {
				this->state = 5;
			}
			break;
		case 4:
			this->slide += 0.1f;
			if (this->slide >= 1.0f) {
				this->slide = 1.0f;
				this->state = 3;
			}
			break;
		case 5:
			this->alpha -= (1.0f / 30.0f);
			if (this->alpha < 0.0f) {
				this->alpha = 0.0f;
				this->state = 6;
			}
			break;
		case 6:
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			break;
		}
	}
}

// Address: 0x000FFFD0
// Status: matching
// Passes 0, 3, 5 and 8 draw the numbers as glyph quads (the owner must show the
// window: bit 0x100 of its word at 0x16AC) and the label; passes 2 and 7 sort
// the action in front.
void CComboScore::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner != NULL) {
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if (this->alpha > 0.0f) {
				DWORD colour = rint(this->alpha * 255.0f) << 24 | 0xE6C800;
				DWORD colour2;
				if (this->alpha2 < 1.0f) {
					colour2 = rint(this->alpha2 * 255.0f) << 24 | 0xE6C800;
				} else {
					colour2 = colour;
				}
				if (owner->partFlags & 0x100) {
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
						for (int i = 0; i < 4; i++) {
							if (this->trickDigits[i] != -1) {
								this->vertices[0].colour = colour;
								this->vertices[1].colour = colour;
								this->vertices[2].colour = colour;
								this->vertices[3].colour = colour;
								this->vertices[0].x = g_firstNumberGlyphs[i].x - (g_firstNumberGlyphs[0].x + g_thirdNumberGlyphs[5].x + 16.0f) * (1.0f - this->slide);
								this->vertices[0].y = g_textRowPositions[this->kind][1];
								this->vertices[1].x = this->vertices[0].x + 16.0f;
								this->vertices[1].y = this->vertices[0].y;
								this->vertices[2].x = this->vertices[0].x;
								this->vertices[2].y = this->vertices[0].y + 19.0f;
								this->vertices[3].x = this->vertices[0].x + 16.0f;
								this->vertices[3].y = this->vertices[0].y + 19.0f;
								this->vertices[0].u = g_hudDigitGlyphs[this->trickDigits[i]].u0;
								this->vertices[0].v = g_hudDigitGlyphs[this->trickDigits[i]].v0;
								this->vertices[1].u = g_hudDigitGlyphs[this->trickDigits[i]].u1;
								this->vertices[1].v = g_hudDigitGlyphs[this->trickDigits[i]].v0;
								this->vertices[2].u = g_hudDigitGlyphs[this->trickDigits[i]].u0;
								this->vertices[2].v = g_hudDigitGlyphs[this->trickDigits[i]].v1;
								this->vertices[3].u = g_hudDigitGlyphs[this->trickDigits[i]].u1;
								this->vertices[3].v = g_hudDigitGlyphs[this->trickDigits[i]].v1;
								this->quad->WriteQuad(this->vertices, FALSE);
							}
							if (this->multiplierDigits[i] != -1) {
								this->vertices[0].colour = colour;
								this->vertices[1].colour = colour;
								this->vertices[2].colour = colour;
								this->vertices[3].colour = colour;
								this->vertices[0].x = g_secondNumberGlyphs[i].x - (g_firstNumberGlyphs[0].x + g_thirdNumberGlyphs[5].x + 16.0f) * (1.0f - this->slide);
								this->vertices[0].y = g_textRowPositions[this->kind][1];
								this->vertices[1].x = this->vertices[0].x + 16.0f;
								this->vertices[1].y = this->vertices[0].y;
								this->vertices[2].x = this->vertices[0].x;
								this->vertices[2].y = this->vertices[0].y + 19.0f;
								this->vertices[3].x = this->vertices[0].x + 16.0f;
								this->vertices[3].y = this->vertices[0].y + 19.0f;
								this->vertices[0].u = g_hudDigitGlyphs[this->multiplierDigits[i]].u0;
								this->vertices[0].v = g_hudDigitGlyphs[this->multiplierDigits[i]].v0;
								this->vertices[1].u = g_hudDigitGlyphs[this->multiplierDigits[i]].u1;
								this->vertices[1].v = g_hudDigitGlyphs[this->multiplierDigits[i]].v0;
								this->vertices[2].u = g_hudDigitGlyphs[this->multiplierDigits[i]].u0;
								this->vertices[2].v = g_hudDigitGlyphs[this->multiplierDigits[i]].v1;
								this->vertices[3].u = g_hudDigitGlyphs[this->multiplierDigits[i]].u1;
								this->vertices[3].v = g_hudDigitGlyphs[this->multiplierDigits[i]].v1;
								this->quad->WriteQuad(this->vertices, FALSE);
							}
						}
						if (this->alpha2 > 0.0f) {
							for (int i = 0; i < 8; i++) {
								if (this->comboDigits[i] != -1) {
									this->vertices[0].colour = colour2;
									this->vertices[1].colour = colour2;
									this->vertices[2].colour = colour2;
									this->vertices[3].colour = colour2;
									this->vertices[0].x = g_thirdNumberGlyphs[i].x;
									this->vertices[0].y = g_textRowPositions[this->kind][1] + 28.0f;
									this->vertices[1].x = this->vertices[0].x + 16.0f;
									this->vertices[1].y = this->vertices[0].y;
									this->vertices[2].x = this->vertices[0].x;
									this->vertices[2].y = this->vertices[0].y + 19.0f;
									this->vertices[3].x = this->vertices[0].x + 16.0f;
									this->vertices[3].y = this->vertices[0].y + 19.0f;
									this->vertices[0].u = g_hudDigitGlyphs[this->comboDigits[i]].u0;
									this->vertices[0].v = g_hudDigitGlyphs[this->comboDigits[i]].v0;
									this->vertices[1].u = g_hudDigitGlyphs[this->comboDigits[i]].u1;
									this->vertices[1].v = g_hudDigitGlyphs[this->comboDigits[i]].v0;
									this->vertices[2].u = g_hudDigitGlyphs[this->comboDigits[i]].u0;
									this->vertices[2].v = g_hudDigitGlyphs[this->comboDigits[i]].v1;
									this->vertices[3].u = g_hudDigitGlyphs[this->comboDigits[i]].u1;
									this->vertices[3].v = g_hudDigitGlyphs[this->comboDigits[i]].v1;
									this->quad->WriteQuad(this->vertices, FALSE);
								}
							}
						}
						this->saved = this->quad->EndBatch();
						this->quad->SetDepth(1.4f, 0.0f);
						this->quad->DrawQuads(this->saved);
					}
					drawText(115.0f - (g_firstNumberGlyphs[0].x + g_thirdNumberGlyphs[5].x + 16.0f) * (1.0f - this->slide),
					         g_textRowPositions[this->kind][1], 1.1f, colour, 0.7f, 0.7f, "\x82\x77");
					if (g_alphaBlendEnabled != blend) {
						g_alphaBlendEnabled = blend;
						g_pMGameGLInterface->setAlphaBlendEnabled(blend);
					}
				}
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			this->m_fZ = 0.9f;
			break;
		}
	}
}

// 0x001005D0 is the scalar deleting destructor (slot 0), generated here.

// Address: 0x001005D0
// Status: matching
// CComboScore::`scalar_deleting_destructor', generated with the vtable.


// Address: 0x0021FF70
float g_unusedCounterPairs[6] = {
	50.0f, 25.0f, 100.0f, 50.0f, 150.0f, 75.0f
};

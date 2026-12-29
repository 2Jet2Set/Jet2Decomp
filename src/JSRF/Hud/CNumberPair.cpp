/* JSRF Decompilation: JSRF/Hud/CNumberPair.cpp
Object 0x00103D60-0x0010448D: the action CNumberPair (vtable 0x001D1E98, 16
slots; the exception handler 0x00189938 serves its constructor and its
destructor).
*/

#include "CNumberPair.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// Address: 0x00103D60
// Status: matching
// Makes the two numbers first and second of the owner ownerId. Without a quad object
// (g_drawFactory refuses) the action deletes itself.
CNumberPair::CNumberPair(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int first, int second) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->count = first;
	this->total = second;
	this->quad = NULL;
	this->state = 0;
	this->counter = 0;
	this->alpha = 1.0f;
	if (g_drawFactory->CreateQuadBatch(5, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		WriteDigits(this->count, 2, this->countDigits, -1);
		WriteDigits(this->total, 2, this->totalDigits, 0);
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, 0, 0));
		for (int i = 0; i < 4; i++) {
			this->vertices[i].colour = -1;
			this->vertices[i].specular = 0xFFFFFF;
			this->slash[i].colour = -1;
			this->slash[i].specular = 0xFFFFFF;
		}
		this->slash[0].x = g_numberPairPlaces[4][0];
		this->slash[0].y = g_numberPairPlaces[4][1];
		this->slash[1].x = g_hudGlyphSizes[eHUDGLYPH_SLASH][0] + this->slash[0].x;
		this->slash[1].y = this->slash[0].y;
		this->slash[2].x = this->slash[0].x;
		this->slash[2].y = g_hudGlyphSizes[eHUDGLYPH_SLASH][1] + this->slash[0].y;
		this->slash[3].x = this->slash[1].x;
		this->slash[3].y = this->slash[2].y;
		this->slash[0].u = g_hudGlyphs[eHUDGLYPH_SLASH].u0;
		this->slash[0].v = g_hudGlyphs[eHUDGLYPH_SLASH].v0;
		this->slash[1].u = g_hudGlyphs[eHUDGLYPH_SLASH].u1;
		this->slash[1].v = g_hudGlyphs[eHUDGLYPH_SLASH].v0;
		this->slash[2].u = g_hudGlyphs[eHUDGLYPH_SLASH].u0;
		this->slash[2].v = g_hudGlyphs[eHUDGLYPH_SLASH].v1;
		this->slash[3].u = g_hudGlyphs[eHUDGLYPH_SLASH].u1;
		this->slash[3].v = g_hudGlyphs[eHUDGLYPH_SLASH].v1;
	}
}

// Address: 0x00103F50
// Status: matching
CNumberPair::~CNumberPair() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x00103FB0
// Status: matching
// The states: 0 starts (the digits again), 2 waits 0x78 frames, 3 fades out (0.05 per frame),
// 4 tells the owner (ForgetPart with 0xC) and deletes.
void CNumberPair::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->counter = 0;
		this->alpha = 1.0f;
		WriteDigits(this->count, 2, this->countDigits, -1);
		WriteDigits(this->total, 2, this->totalDigits, 0);
		this->state = 2;
		break;
	case 2:
		this->counter++;
		if (this->counter >= 0x78) {
			this->state = 3;
			return;
		}
		break;
	case 3:
		this->alpha -= 0.05f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
			this->state = 4;
			return;
		}
		break;
	case 4:
		owner->ForgetPart(0xC);
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x001040B0
// Status: matching
// Passes 0, 3, 5 and 8 draw the digits of the two numbers as glyph quads and the label;
// passes 2 and 7 sort the action in front. The two numbers use two glyph tables
// (g_hudLargeDigitGlyphs, g_hudDigitGlyphs) and two sizes (25x27, 16x19).
void CNumberPair::DrawListDefault(unsigned phase) {
	DWORD colour = rint(this->alpha * 255.0f) << 24 | 0xFFFFFF;
	g_lpActMan->GetAction(this->ownerId);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (this->alpha > 0.0f) {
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
				for (int i = 0; i < 2; i++) {
					if (this->countDigits[i] >= 0) {
						this->vertices[0].colour = colour;
						this->vertices[1].colour = colour;
						this->vertices[2].colour = colour;
						this->vertices[3].colour = colour;
						this->vertices[0].x = g_numberPairPlaces[i][0];
						this->vertices[0].y = g_numberPairPlaces[i][1];
						this->vertices[1].x = this->vertices[0].x + 25.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 27.0f;
						this->vertices[3].x = this->vertices[0].x + 25.0f;
						this->vertices[3].y = this->vertices[0].y + 27.0f;
						this->vertices[0].u = g_hudLargeDigitGlyphs[this->countDigits[i]].u0;
						this->vertices[0].v = g_hudLargeDigitGlyphs[this->countDigits[i]].v0;
						this->vertices[1].u = g_hudLargeDigitGlyphs[this->countDigits[i]].u1;
						this->vertices[1].v = g_hudLargeDigitGlyphs[this->countDigits[i]].v0;
						this->vertices[2].u = g_hudLargeDigitGlyphs[this->countDigits[i]].u0;
						this->vertices[2].v = g_hudLargeDigitGlyphs[this->countDigits[i]].v1;
						this->vertices[3].u = g_hudLargeDigitGlyphs[this->countDigits[i]].u1;
						this->vertices[3].v = g_hudLargeDigitGlyphs[this->countDigits[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
					}
				}
				for (int i = 0; i < 2; i++) {
					if (this->totalDigits[i] >= 0) {
						this->vertices[0].colour = colour;
						this->vertices[1].colour = colour;
						this->vertices[2].colour = colour;
						this->vertices[3].colour = colour;
						this->vertices[0].x = g_numberPairPlaces[2 + i][0];
						this->vertices[0].y = g_numberPairPlaces[2 + i][1];
						this->vertices[1].x = this->vertices[0].x + 16.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 19.0f;
						this->vertices[3].x = this->vertices[0].x + 16.0f;
						this->vertices[3].y = this->vertices[0].y + 19.0f;
						this->vertices[0].u = g_hudDigitGlyphs[this->totalDigits[i]].u0;
						this->vertices[0].v = g_hudDigitGlyphs[this->totalDigits[i]].v0;
						this->vertices[1].u = g_hudDigitGlyphs[this->totalDigits[i]].u1;
						this->vertices[1].v = g_hudDigitGlyphs[this->totalDigits[i]].v0;
						this->vertices[2].u = g_hudDigitGlyphs[this->totalDigits[i]].u0;
						this->vertices[2].v = g_hudDigitGlyphs[this->totalDigits[i]].v1;
						this->vertices[3].u = g_hudDigitGlyphs[this->totalDigits[i]].u1;
						this->vertices[3].v = g_hudDigitGlyphs[this->totalDigits[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
					}
				}
				this->slash[0].colour = colour;
				this->slash[1].colour = colour;
				this->slash[2].colour = colour;
				this->slash[3].colour = colour;
				this->quad->WriteQuad(this->slash, FALSE);
				this->saved = this->quad->EndBatch();
				this->quad->SetDepth(1.3f, 0.0f);
				this->quad->DrawQuads(this->saved);
			}
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
		}
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// 0x00104470 is the scalar deleting destructor (slot 0), generated with the destructor.

// Address: 0x00104470
// Status: matching
// CNumberPair::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00220450
float g_numberPairPlaces[5][2] = { { 500.0f, 114.0f }, { 525.0f, 114.0f }, { 573.0f, 122.0f }, { 588.0f, 122.0f }, { 550.0f, 118.0f } };

// Address: 0x00220478
char * g_fullTalkLabel = "\x83t\x83\x8b\x83g\x81[\x83N";

// Address: 0x0022047C
float g_counterDigitOffsets[3][2] = { { 146.0f, 79.0f }, { 162.0f, 79.0f }, { 178.0f, 79.0f } };

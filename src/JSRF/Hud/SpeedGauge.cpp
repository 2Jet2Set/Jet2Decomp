/* JSRF Decompilation: JSRF/Hud/SpeedGauge.cpp
CSpeedGauge, the speed in a player's window.
*/

#include "SpeedGauge.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// Address: 0x0010CF70
// Status: matching
// Makes the frame, the fill and the cap of the bar and the four corners of the outline. Without a quad batch
// the action deletes itself.
CSpeedGauge::CSpeedGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->quad = NULL;
	this->outline = NULL;
	this->texIndex = -1;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
		// GetPlayerWord returns these two as the bits of a float
	int maximum = owner->GetPlayerWord(ePLAYERWORD_SPEEDMAX);
	this->maximum = *(float *)&maximum;
	int value = owner->GetPlayerWord(ePLAYERWORD_SPEED);
	this->value = *(float *)&value;
	if (g_drawFactory->CreateQuadBatch(10, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else if (g_drawFactory->CreateQuadBatch(1, 0, &this->outline) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->outline = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
		for (int i = 0; i < 4; i++) {
			this->vertices[0][i].colour = -1;
			this->vertices[0][i].specular = 0xFFFFFF;
			this->vertices[1][i].colour = 0xFF0064BE;
			this->vertices[1][i].specular = 0xFFFFFF;
			this->vertices[2][i].colour = -1;
			this->vertices[2][i].specular = 0xFFFFFF;
			this->lines[i].colour = -1;
			this->lines[i].specular = 0xFFFFFF;
		}
		this->vertices[0][0].x = g_hudGlyphPositions[eHUDGLYPH_SPEEDFRAME][0];
		this->vertices[0][0].y = g_hudGlyphPositions[eHUDGLYPH_SPEEDFRAME][1];
		this->vertices[0][1].x = g_hudGlyphSizes[eHUDGLYPH_SPEEDFRAME][0] + this->vertices[0][0].x;
		this->vertices[0][1].y = this->vertices[0][0].y;
		this->vertices[0][2].x = this->vertices[0][0].x;
		this->vertices[0][2].y = g_hudGlyphSizes[eHUDGLYPH_SPEEDFRAME][1] + this->vertices[0][0].y;
		this->vertices[0][3].x = this->vertices[0][1].x;
		this->vertices[0][3].y = this->vertices[0][2].y;
		this->vertices[0][0].u = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].u0;
		this->vertices[0][0].v = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].v0;
		this->vertices[0][1].u = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].u1;
		this->vertices[0][1].v = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].v0;
		this->vertices[0][2].u = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].u0;
		this->vertices[0][2].v = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].v1;
		this->vertices[0][3].u = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].u1;
		this->vertices[0][3].v = g_hudGlyphs[eHUDGLYPH_SPEEDFRAME].v1;
		this->lines[0].x = g_hudGlyphPositions[eHUDGLYPH_SPEEDOUTLINE][0];
		this->lines[0].y = g_hudGlyphPositions[eHUDGLYPH_SPEEDOUTLINE][1];
		this->lines[1].x = g_hudGlyphSizes[eHUDGLYPH_SPEEDOUTLINE][0] + this->lines[0].x;
		this->lines[1].y = this->lines[0].y;
		this->lines[2].x = this->lines[0].x;
		this->lines[2].y = g_hudGlyphSizes[eHUDGLYPH_SPEEDOUTLINE][1] + this->lines[0].y;
		this->lines[3].x = this->lines[1].x;
		this->lines[3].y = this->lines[2].y;
		this->lines[0].u = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].u0;
		this->lines[0].v = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].v0;
		this->lines[1].u = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].u1;
		this->lines[1].v = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].v0;
		this->lines[2].u = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].u0;
		this->lines[2].v = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].v1;
		this->lines[3].u = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].u1;
		this->lines[3].v = g_hudGlyphs[eHUDGLYPH_SPEEDOUTLINE].v1;
		this->vertices[1][0].x = this->vertices[0][0].x;
		this->vertices[1][0].y = this->vertices[0][0].y;
		this->vertices[1][2].x = this->vertices[0][0].x;
		this->vertices[1][2].y = this->vertices[0][2].y;
		this->vertices[1][0].u = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].u0;
		this->vertices[1][0].v = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].v0;
		this->vertices[1][1].u = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].u1;
		this->vertices[1][1].v = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].v0;
		this->vertices[1][2].u = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].u0;
		this->vertices[1][2].v = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].v1;
		this->vertices[1][3].u = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].u1;
		this->vertices[1][3].v = g_hudGlyphs[eHUDGLYPH_SPEEDFILL].v1;
		this->vertices[1][1].x = this->vertices[1][0].x;
		this->vertices[1][1].y = this->vertices[1][0].y;
		this->vertices[1][3].x = this->vertices[1][1].x;
		this->vertices[1][3].y = this->vertices[1][2].y;
		this->vertices[1][1].colour = 0xFF1DD484;
		this->vertices[1][3].colour = 0xFF1DD484;
	}
}

// Address: 0x0010D300
// Status: matching
CSpeedGauge::~CSpeedGauge() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
	if (this->outline != NULL) {
		this->outline->Release();
		this->outline = NULL;
	}
}

// Address: 0x0010D380
// Status: matching
// Follows the speed of the owner: the fill is as long as value / maximum, its right end goes from blue to red.
void CSpeedGauge::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	int raw = owner->GetPlayerWord(ePLAYERWORD_SPEED);
	float current = *(float *)&raw;
	this->value = current;
	if (current > this->maximum) {
		this->value = this->maximum;
	}
	float ratio = this->value / this->maximum;
	float fill = g_hudGlyphSizes[eHUDGLYPH_SPEEDFILL][0] * ratio;
	this->vertices[1][1].x = fill + this->vertices[1][0].x;
	this->vertices[1][1].y = this->vertices[1][0].y;
	this->vertices[1][3].x = this->vertices[1][1].x;
	this->vertices[1][3].y = this->vertices[1][2].y;
	UINT colour = (tint(ratio * -100.0f) + 100) * 0x100 | ((UINT)tint(ratio * 255.0f) | 0xFFFFFF00) << 16 | tint(ratio * -190.0f) + 0xBE;
	this->vertices[1][1].colour = colour;
	this->vertices[1][3].colour = colour;
}

// Address: 0x0010D480
// Status: matching
// Draws the outline, the frame and the fill while the owner shows them. A defect: state is not set when
// the quads cannot be drawn.
void CSpeedGauge::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	UINT state;
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (owner->partFlags & eWINDOWPART_SPEED) {
			g_pMGameGLInterface->SetAlphaTestEnable(FALSE);
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}
			if (g_texIndexPerStage[0] != this->texIndex) {
				g_texIndexPerStage[0] = this->texIndex;
				g_pMGameGLInterface->setTextureByIndex(0, this->texIndex);
			}
			if (this->outline != NULL) {
				if (this->outline->BeginBatch() >= 0) {
					this->outline->WriteQuad(this->lines, 2);
					state = this->outline->EndBatch();
				}
				this->outline->SetDepth(1.4f, 0.0f);
				this->outline->DrawQuads(state);
			}
			if (this->quad != NULL) {
				if (this->quad->BeginBatch() >= 0) {
					this->vertices[2][0].x = g_fillBarCells[0].x;
					this->vertices[2][0].y = g_fillBarCells[0].y;
					this->vertices[2][1].x = g_fillBarCells[0].width + this->vertices[2][0].x;
					this->vertices[2][1].y = this->vertices[2][0].y;
					this->vertices[2][2].x = this->vertices[2][0].x;
					this->vertices[2][2].y = g_fillBarCells[0].height + this->vertices[2][0].y;
					this->vertices[2][3].x = this->vertices[2][1].x;
					this->vertices[2][3].y = this->vertices[2][2].y;
					this->vertices[2][0].u = g_fillBarCells[0].glyph.u0;
					this->vertices[2][0].v = g_fillBarCells[0].glyph.v0;
					this->vertices[2][1].u = g_fillBarCells[0].glyph.u1;
					this->vertices[2][1].v = g_fillBarCells[0].glyph.v0;
					this->vertices[2][2].u = g_fillBarCells[0].glyph.u0;
					this->vertices[2][2].v = g_fillBarCells[0].glyph.v1;
					this->vertices[2][3].u = g_fillBarCells[0].glyph.u1;
					this->vertices[2][3].v = g_fillBarCells[0].glyph.v1;
					this->quad->WriteQuad(this->vertices[2], FALSE);
					this->vertices[2][0].x = g_fillBarCells[6].x;
					this->vertices[2][0].y = g_fillBarCells[6].y;
					this->vertices[2][1].x = g_fillBarCells[6].width + this->vertices[2][0].x;
					this->vertices[2][1].y = this->vertices[2][0].y;
					this->vertices[2][2].x = this->vertices[2][0].x;
					this->vertices[2][2].y = g_fillBarCells[6].height + this->vertices[2][0].y;
					this->vertices[2][3].x = this->vertices[2][1].x;
					this->vertices[2][3].y = this->vertices[2][2].y;
					this->vertices[2][0].u = g_fillBarCells[6].glyph.u0;
					this->vertices[2][0].v = g_fillBarCells[6].glyph.v0;
					this->vertices[2][1].u = g_fillBarCells[6].glyph.u1;
					this->vertices[2][1].v = g_fillBarCells[6].glyph.v0;
					this->vertices[2][2].u = g_fillBarCells[6].glyph.u0;
					this->vertices[2][2].v = g_fillBarCells[6].glyph.v1;
					this->vertices[2][3].u = g_fillBarCells[6].glyph.u1;
					this->vertices[2][3].v = g_fillBarCells[6].glyph.v1;
					this->quad->WriteQuad(this->vertices[2], FALSE);
					this->quad->WriteQuad(this->vertices[0], FALSE);
					this->quad->WriteQuad(this->vertices[1], FALSE);
					state = this->quad->EndBatch();
				}
				this->quad->SetDepth(1.6f, -0.001f);
				this->quad->DrawQuads(state);
			}
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
			g_pMGameGLInterface->SetAlphaTestEnable(TRUE);
		}
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x0010D800
// Status: matching
// CSpeedGauge::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00220D68
HudCell g_fillBarCells[39] = {
	{ 501.0f, 401.0f, { 0.0f, 0.6719f, 0.3438f, 0.7266f }, 86.0f, 14.0f },
	{ 436.0f, 414.0f, { 0.0039f, 0.4609f, 0.1211f, 0.4844f }, 30.0f, 6.0f },
	{ 466.0f, 414.0f, { 0.0039f, 0.4609f, 0.1211f, 0.4844f }, 30.0f, 6.0f },
	{ 496.0f, 414.0f, { 0.0039f, 0.4609f, 0.1211f, 0.4844f }, 30.0f, 6.0f },
	{ 526.0f, 414.0f, { 0.0039f, 0.4609f, 0.1211f, 0.4844f }, 30.0f, 6.0f },
	{ 556.0f, 414.0f, { 0.0039f, 0.4609f, 0.1211f, 0.4844f }, 30.0f, 6.0f },
	{ 580.0f, 413.0f, { 0.3477f, 0.6875f, 0.375f, 0.7148f }, 7.0f, 7.0f },
	{ 436.0f, 422.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 441.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f },
	{ 580.0f, 413.0f, { 0.0078f, 0.75f, 0.0273f, 0.8164f }, 5.0f, 17.0f }
};

/* JSRF Decompilation: JSRF/Hud/CStaminaGauge.cpp
CStaminaGauge, the stamina in a player's window.
*/

#include "CStaminaGauge.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// Address: 0x001052D0
// Status: matching
// Without a quad batch the action deletes itself.
CStaminaGauge::CStaminaGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->quad = NULL;
	this->texIndex = -1;
	this->phase = 0;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	this->maximum = (float)(UINT)owner->GetPlayerWord(ePLAYERWORD_STAMINAMAX);
	this->value = this->valueAtStart = (float)(UINT)owner->GetPlayerWord(ePLAYERWORD_STAMINA);
	this->player = owner->GetViewportIndex();
	this->character = owner->GetPlayerWord(ePLAYERWORD_PORTRAIT);
	this->slot = 0;
	this->cell = 0;
	this->ticks = 46;
	if (g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) > 1) {
		this->slot = 12;
		this->cell = 3;
		this->ticks = 30;
	}
	if (g_drawFactory->CreateQuadBatch(0x33, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
		for (int i = 0; i < 4; i++) {
			this->vertices[0][i].colour = -1;
			this->vertices[0][i].specular = 0xFFFFFF;
			this->vertices[1][i].colour = 0xFF000000;
			this->vertices[1][i].specular = 0;
			this->vertices[2][i].colour = 0xFFFFC800;
			this->vertices[2][i].specular = 0xFFFFC800;
			this->vertices[3][i].colour = -1;
			this->vertices[3][i].specular = 0xFFFFFF;
			this->vertices[4][i].colour = -1;
			this->vertices[4][i].specular = 0xFFFFFF;
			this->vertices[5][i].colour = -1;
			this->vertices[5][i].specular = 0xFFFFFF;
		}
		this->vertices[0][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[0][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][1];
		this->vertices[0][1].x = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][0] + this->vertices[0][0].x;
		this->vertices[0][1].y = this->vertices[0][0].y;
		this->vertices[0][2].x = this->vertices[0][0].x;
		this->vertices[0][2].y = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][1] + this->vertices[0][0].y;
		this->vertices[0][3].x = this->vertices[0][1].x;
		this->vertices[0][3].y = this->vertices[0][2].y;
		this->vertices[0][0].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[0][0].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[0][1].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[0][1].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[0][2].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[0][2].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[0][3].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[0][3].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[1][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[1][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][1];
		float width = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[1][1].x = width * g_gaugeWidthScales[this->character] + this->vertices[1][0].x;
		this->vertices[1][1].y = this->vertices[1][0].y;
		this->vertices[1][2].x = this->vertices[1][0].x;
		this->vertices[1][2].y = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][1] + this->vertices[1][0].y;
		this->vertices[1][3].x = this->vertices[1][1].x;
		this->vertices[1][3].y = this->vertices[1][2].y;
		this->vertices[1][0].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[1][0].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[1][1].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[1][1].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[1][2].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[1][2].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[1][3].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[1][3].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[2][0].x = this->vertices[0][0].x;
		this->vertices[2][0].y = this->vertices[0][0].y;
		this->vertices[2][2].x = this->vertices[0][2].x;
		this->vertices[2][2].y = this->vertices[0][2].y;
		this->vertices[2][0].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u0;
		this->vertices[2][0].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v0;
		this->vertices[2][1].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u1;
		this->vertices[2][1].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v0;
		this->vertices[2][2].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u0;
		this->vertices[2][2].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v1;
		this->vertices[2][3].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u1;
		this->vertices[2][3].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v1;
		this->vertices[3][0].u = g_hudCells[this->cell + 1].glyph.u0;
		this->vertices[3][0].v = g_hudCells[this->cell + 1].glyph.v0;
		this->vertices[3][1].u = g_hudCells[this->cell + 1].glyph.u1;
		this->vertices[3][1].v = g_hudCells[this->cell + 1].glyph.v0;
		this->vertices[3][2].u = g_hudCells[this->cell + 1].glyph.u0;
		this->vertices[3][2].v = g_hudCells[this->cell + 1].glyph.v1;
		this->vertices[3][3].u = g_hudCells[this->cell + 1].glyph.u1;
		this->vertices[3][3].v = g_hudCells[this->cell + 1].glyph.v1;
		this->vertices[4][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudCells[this->cell].x;
		this->vertices[4][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell].y;
		this->vertices[4][1].x = g_hudCells[this->cell].width + this->vertices[4][0].x;
		this->vertices[4][1].y = this->vertices[4][0].y;
		this->vertices[4][2].x = this->vertices[4][0].x;
		this->vertices[4][2].y = g_hudCells[this->cell].height + this->vertices[4][0].y;
		this->vertices[4][3].x = this->vertices[4][1].x;
		this->vertices[4][3].y = this->vertices[4][2].y;
		this->vertices[4][0].u = g_hudCells[this->cell].glyph.u0;
		this->vertices[4][0].v = g_hudCells[this->cell].glyph.v0;
		this->vertices[4][1].u = g_hudCells[this->cell].glyph.u1;
		this->vertices[4][1].v = g_hudCells[this->cell].glyph.v0;
		this->vertices[4][2].u = g_hudCells[this->cell].glyph.u0;
		this->vertices[4][2].v = g_hudCells[this->cell].glyph.v1;
		this->vertices[4][3].u = g_hudCells[this->cell].glyph.u1;
		this->vertices[4][3].v = g_hudCells[this->cell].glyph.v1;
		this->vertices[5][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudCells[this->cell + 2].x;
		this->vertices[5][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell + 2].y;
		this->vertices[5][1].x = g_hudCells[this->cell + 2].width + this->vertices[5][0].x;
		this->vertices[5][1].y = this->vertices[5][0].y;
		this->vertices[5][2].x = this->vertices[5][0].x;
		this->vertices[5][2].y = g_hudCells[this->cell + 2].height + this->vertices[5][0].y;
		this->vertices[5][3].x = this->vertices[5][1].x;
		this->vertices[5][3].y = this->vertices[5][2].y;
		this->vertices[5][0].u = g_hudCells[this->cell + 2].glyph.u0;
		this->vertices[5][0].v = g_hudCells[this->cell + 2].glyph.v0;
		this->vertices[5][1].u = g_hudCells[this->cell + 2].glyph.u1;
		this->vertices[5][1].v = g_hudCells[this->cell + 2].glyph.v0;
		this->vertices[5][2].u = g_hudCells[this->cell + 2].glyph.u0;
		this->vertices[5][2].v = g_hudCells[this->cell + 2].glyph.v1;
		this->vertices[5][3].u = g_hudCells[this->cell + 2].glyph.u1;
		this->vertices[5][3].v = g_hudCells[this->cell + 2].glyph.v1;
	}
}

// Address: 0x00105A00
// Status: matching
CStaminaGauge::~CStaminaGauge() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x00105A60
// Status: matching
// Quality: stand-in (one corner stored through a float reference to hold the store back)
// Phase 1 puts the quads at their place, as the constructor does; 2 follows the stamina of the owner.
void CStaminaGauge::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->phase) {
	case 2: {
		this->value = (float)(UINT)owner->GetPlayerWord(ePLAYERWORD_STAMINA);
		if (this->value > this->maximum) {
			this->value = this->maximum;
		}
		float ratio = this->value / this->maximum;
		float fill = ratio * g_gaugeWidthScales[this->character];
		this->vertices[2][1].x = fill * g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][0] + this->vertices[2][0].x;
		this->vertices[2][1].y = this->vertices[2][0].y;
		this->vertices[2][3].x = this->vertices[2][1].x;
		// through a reference: the original stores it behind the x, and written directly it goes ahead
		float & bottom = this->vertices[2][3].y;
		bottom = this->vertices[2][2].y;
		break;
	}
	case 0:
		this->phase = 1;
	case 1:
		if (g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) > 1) {
			this->slot = 12;
			this->cell = 3;
			this->ticks = 30;
		}
		this->vertices[0][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[0][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][1];
		this->vertices[0][1].x = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][0] + this->vertices[0][0].x;
		this->vertices[0][1].y = this->vertices[0][0].y;
		this->vertices[0][2].x = this->vertices[0][0].x;
		this->vertices[0][2].y = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][1] + this->vertices[0][0].y;
		this->vertices[0][3].x = this->vertices[0][1].x;
		this->vertices[0][3].y = this->vertices[0][2].y;
		this->vertices[0][0].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[0][0].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[0][1].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[0][1].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[0][2].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[0][2].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[0][3].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[0][3].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[1][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[1][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudGlyphPositions[eHUDGLYPH_GAUGE + this->slot][1];
		float width = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][0];
		this->vertices[1][1].x = width * g_gaugeWidthScales[this->character] + this->vertices[1][0].x;
		this->vertices[1][1].y = this->vertices[1][0].y;
		this->vertices[1][2].x = this->vertices[1][0].x;
		this->vertices[1][2].y = g_hudGlyphSizes[eHUDGLYPH_GAUGE + this->slot][1] + this->vertices[1][0].y;
		this->vertices[1][3].x = this->vertices[1][1].x;
		this->vertices[1][3].y = this->vertices[1][2].y;
		this->vertices[1][0].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[1][0].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[1][1].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[1][1].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v0;
		this->vertices[1][2].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u0;
		this->vertices[1][2].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[1][3].u = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].u1;
		this->vertices[1][3].v = g_hudGlyphs[eHUDGLYPH_GAUGE + this->slot].v1;
		this->vertices[2][0].x = this->vertices[0][0].x;
		this->vertices[2][0].y = this->vertices[0][0].y;
		this->vertices[2][2].x = this->vertices[0][0].x;
		this->vertices[2][2].y = this->vertices[0][2].y;
		this->vertices[2][0].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u0;
		this->vertices[2][0].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v0;
		this->vertices[2][1].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u1;
		this->vertices[2][1].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v0;
		this->vertices[2][2].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u0;
		this->vertices[2][2].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v1;
		this->vertices[2][3].u = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].u1;
		this->vertices[2][3].v = g_hudGlyphs[eHUDGLYPH_GAUGEEND + this->slot].v1;
		this->vertices[3][0].u = g_hudCells[this->cell + 1].glyph.u0;
		this->vertices[3][0].v = g_hudCells[this->cell + 1].glyph.v0;
		this->vertices[3][1].u = g_hudCells[this->cell + 1].glyph.u1;
		this->vertices[3][1].v = g_hudCells[this->cell + 1].glyph.v0;
		this->vertices[3][2].u = g_hudCells[this->cell + 1].glyph.u0;
		this->vertices[3][2].v = g_hudCells[this->cell + 1].glyph.v1;
		this->vertices[3][3].u = g_hudCells[this->cell + 1].glyph.u1;
		this->vertices[3][3].v = g_hudCells[this->cell + 1].glyph.v1;
		this->vertices[4][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudCells[this->cell].x;
		this->vertices[4][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell].y;
		this->vertices[4][1].x = g_hudCells[this->cell].width + this->vertices[4][0].x;
		this->vertices[4][1].y = this->vertices[4][0].y;
		this->vertices[4][2].x = this->vertices[4][0].x;
		this->vertices[4][2].y = g_hudCells[this->cell].height + this->vertices[4][0].y;
		this->vertices[4][3].x = this->vertices[4][1].x;
		this->vertices[4][3].y = this->vertices[4][2].y;
		this->vertices[4][0].u = g_hudCells[this->cell].glyph.u0;
		this->vertices[4][0].v = g_hudCells[this->cell].glyph.v0;
		this->vertices[4][1].u = g_hudCells[this->cell].glyph.u1;
		this->vertices[4][1].v = g_hudCells[this->cell].glyph.v0;
		this->vertices[4][2].u = g_hudCells[this->cell].glyph.u0;
		this->vertices[4][2].v = g_hudCells[this->cell].glyph.v1;
		this->vertices[4][3].u = g_hudCells[this->cell].glyph.u1;
		this->vertices[4][3].v = g_hudCells[this->cell].glyph.v1;
		this->vertices[5][0].x = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudCells[this->cell + 2].x;
		this->vertices[5][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell + 2].y;
		this->vertices[5][1].x = g_hudCells[this->cell + 2].width + this->vertices[5][0].x;
		this->vertices[5][1].y = this->vertices[5][0].y;
		this->vertices[5][2].x = this->vertices[5][0].x;
		this->vertices[5][2].y = g_hudCells[this->cell + 2].height + this->vertices[5][0].y;
		this->vertices[5][3].x = this->vertices[5][1].x;
		this->vertices[5][3].y = this->vertices[5][2].y;
		this->vertices[5][0].u = g_hudCells[this->cell + 2].glyph.u0;
		this->vertices[5][0].v = g_hudCells[this->cell + 2].glyph.v0;
		this->vertices[5][1].u = g_hudCells[this->cell + 2].glyph.u1;
		this->vertices[5][1].v = g_hudCells[this->cell + 2].glyph.v0;
		this->vertices[5][2].u = g_hudCells[this->cell + 2].glyph.u0;
		this->vertices[5][2].v = g_hudCells[this->cell + 2].glyph.v1;
		this->vertices[5][3].u = g_hudCells[this->cell + 2].glyph.u1;
		this->vertices[5][3].v = g_hudCells[this->cell + 2].glyph.v1;
		this->phase = 2;
		break;
	}
}

// Address: 0x001060B0
// Status: matching
// Draws the frame, the fill, its end, the caps and the ticks, four units apart.
void CStaminaGauge::DrawListDefault(unsigned phase) {
	UINT saved;
	CActBase * owner = g_lpActMan->GetAction(this->ownerId);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (((CMissionWindow *)owner)->partFlags & eWINDOWPART_STAMINA) {
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			if (this->quad != NULL) {
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (g_texIndexPerStage[0] != this->texIndex) {
					g_texIndexPerStage[0] = this->texIndex;
					g_pMGameGLInterface->setTextureByIndex(0, this->texIndex);
				}
				if (this->quad->BeginBatch() >= 0) {
					this->quad->WriteQuad(this->vertices[0], FALSE);
					this->quad->WriteQuad(this->vertices[1], FALSE);
					this->quad->WriteQuad(this->vertices[2], FALSE);
					this->quad->WriteQuad(this->vertices[4], FALSE);
					this->quad->WriteQuad(this->vertices[5], FALSE);
					this->vertices[3][1].y = this->vertices[3][0].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell + 1].y;
					this->vertices[3][3].y = this->vertices[3][2].y = g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y + g_hudCells[this->cell + 1].height + g_hudCells[this->cell + 1].y;
					for (UINT i = 0; i < this->ticks; i++) {
						float step = (float)i * 4.0f;
						this->vertices[3][0].x = step + g_gaugeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_hudCells[this->cell + 1].x;
						this->vertices[3][1].x = this->vertices[3][0].x + 4.0f;
						this->vertices[3][2].x = this->vertices[3][0].x;
						this->vertices[3][3].x = this->vertices[3][1].x;
						this->quad->WriteQuad(this->vertices[3], FALSE);
					}
					saved = this->quad->EndBatch();
				}
				this->quad->SetDepth(1.4f, -0.001f);
				this->quad->DrawQuads(saved);   // a defect: saved is not set when BeginBatch refuses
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

// Address: 0x00106370
// Status: matching
// CStaminaGauge::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00220498
HudCell g_hudCells[6] = {
	{ 393.0f, 40.0f, { 0.0039f, 0.5898f, 0.0273f, 0.668f }, 6.0f, 20.0f },
	{ 399.0f, 40.0f, { 0.0273f, 0.5898f, 0.043f, 0.668f }, 4.0f, 20.0f },
	{ 583.0f, 40.0f, { 0.043f, 0.5898f, 0.0625f, 0.668f }, 5.0f, 20.0f },
	{ 321.0f, 36.0f, { 0.0039f, 0.5898f, 0.0273f, 0.668f }, 6.0f, 12.0f },
	{ 327.0f, 36.0f, { 0.0273f, 0.5898f, 0.043f, 0.668f }, 4.0f, 12.0f },
	{ 447.0f, 36.0f, { 0.043f, 0.5898f, 0.0625f, 0.668f }, 5.0f, 12.0f }
};

// Address: 0x00220558
D3DVECTOR g_gaugeLayoutOffsets[20] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ -271.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ -271.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -160.0f, 228.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ -271.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -271.0f, 238.0f, 0.0f }, { 0.0f, 238.0f, 0.0f }
};

// Address: 0x00220648
float g_gaugeWidthScales[24] = {
	0.64f, 0.46f, 0.64f, 0.82f, 0.82f, 0.82f, 0.64f, 0.82f,
	0.64f, 0.82f, 0.46f, 0.46f, 0.82f, 0.46f, 0.28f, 1.0f,
	0.82f, 0.28f, 0.46f, 0.64f, 1.0f, 0.64f, 1.0f, 1.0f
};

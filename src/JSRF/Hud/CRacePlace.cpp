/* JSRF Decompilation: JSRF/Hud/CRacePlace.cpp
CRacePlace, the place in the race in a player's window.
*/

#include "CRacePlace.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"

// Address: 0x00102920
// Status: matching
// Without a quad batch the action deletes itself.
CRacePlace::CRacePlace(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->quad = NULL;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	this->placeMade = this->place = owner->GetPlayerWord(ePLAYERWORD_RANK);
	this->player = owner->GetViewportIndex();
	this->phase = PHASE_NEW;
	this->unused_0x124 = 0;
	this->alpha = 0xFF;
	if (g_drawFactory->CreateQuadBatch(3, 0, &this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
		for (int i = 0; i < 4; i++) {
			this->vertices[0][i].colour = -1;
			this->vertices[0][i].specular = 0xFFFFFF;
			this->vertices[1][i].colour = -1;
			this->vertices[1][i].specular = 0xFFFFFF;
		}
		this->vertices[0][0].x = g_placeDigitX + g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][0];
		this->vertices[0][0].y = g_placeDigitY + g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][1];
		this->vertices[0][1].x = this->vertices[0][0].x + 25.0f;
		this->vertices[0][1].y = this->vertices[0][0].y;
		this->vertices[0][2].x = this->vertices[0][0].x;
		this->vertices[0][2].y = this->vertices[0][0].y + 27.0f;
		this->vertices[0][3].x = this->vertices[0][1].x;
		this->vertices[0][3].y = this->vertices[0][2].y;
		this->vertices[1][0].x = g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][0] + g_hudGlyphPositions[eHUDGLYPH_LAP + this->place][0];
		this->vertices[1][0].y = g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][1] + g_hudGlyphPositions[eHUDGLYPH_LAP + this->place][1];
		this->vertices[1][1].x = g_hudGlyphSizes[eHUDGLYPH_LAP + this->place][0] + this->vertices[1][0].x;
		this->vertices[1][1].y = this->vertices[1][0].y;
		this->vertices[1][2].x = this->vertices[1][0].x;
		this->vertices[1][2].y = g_hudGlyphSizes[eHUDGLYPH_LAP + this->place][1] + this->vertices[1][0].y;
		this->vertices[1][3].x = this->vertices[1][1].x;
		this->vertices[1][3].y = this->vertices[1][2].y;
	}
}

// Address: 0x00102B90
// Status: matching
CRacePlace::~CRacePlace() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x00102BF0
// Status: matching
// Follows the place of the owner. The first time it puts the strips at their place in the window, as the
// constructor does.
void CRacePlace::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	this->place = owner->GetPlayerWord(ePLAYERWORD_RANK);
	switch (this->phase) {
	case PHASE_NEW:
		this->unused_0x124 = 0;
		this->alpha = 0xFF;
		this->placeMade = this->place;
		this->phase = PHASE_PLACES;
	case PHASE_PLACES:
		this->vertices[0][0].x = g_placeDigitX + g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][0];
		this->vertices[0][0].y = g_placeDigitY + g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][1];
		this->vertices[0][1].x = this->vertices[0][0].x + 25.0f;
		this->vertices[0][1].y = this->vertices[0][0].y;
		this->vertices[0][2].x = this->vertices[0][0].x;
		this->vertices[0][2].y = this->vertices[0][0].y + 27.0f;
		this->vertices[0][3].x = this->vertices[0][1].x;
		this->vertices[0][3].y = this->vertices[0][2].y;
		this->vertices[1][0].x = g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][0] + g_hudGlyphPositions[eHUDGLYPH_LAP + this->place][0];
		this->vertices[1][0].y = g_placeLayoutOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4][1] + g_hudGlyphPositions[eHUDGLYPH_LAP + this->place][1];
		this->vertices[1][1].x = g_hudGlyphSizes[eHUDGLYPH_LAP + this->place][0] + this->vertices[1][0].x;
		this->vertices[1][1].y = this->vertices[1][0].y;
		this->vertices[1][2].x = this->vertices[1][0].x;
		this->vertices[1][2].y = g_hudGlyphSizes[eHUDGLYPH_LAP + this->place][1] + this->vertices[1][0].y;
		this->vertices[1][3].x = this->vertices[1][1].x;
		this->phase = PHASE_SHOWS;
		this->vertices[1][3].y = this->vertices[1][2].y;
		break;
	case PHASE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x00102DB0
// Status: matching
// Draws the two strips while the owner shows them; the second takes its glyph from the place.
void CRacePlace::DrawListDefault(unsigned phase) {
	if (this->phase == PHASE_SHOWS) {
		DWORD colour = this->alpha << 24 | 0xFFFFFF;
		CActBase * owner = g_lpActMan->GetAction(this->ownerId);
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if (((CMissionWindow *)owner)->partFlags & eWINDOWPART_RACEPLACE) {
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
					this->vertices[0][0].colour = colour;
					this->vertices[0][1].colour = colour;
					this->vertices[0][2].colour = colour;
					this->vertices[0][3].colour = colour;
					this->vertices[0][0].u = g_hudLargeDigitGlyphs[this->place].u0;
					this->vertices[0][0].v = g_hudLargeDigitGlyphs[this->place].v0;
					this->vertices[0][1].u = g_hudLargeDigitGlyphs[this->place].u1;
					this->vertices[0][1].v = g_hudLargeDigitGlyphs[this->place].v0;
					this->vertices[0][2].u = g_hudLargeDigitGlyphs[this->place].u0;
					this->vertices[0][2].v = g_hudLargeDigitGlyphs[this->place].v1;
					this->vertices[0][3].u = g_hudLargeDigitGlyphs[this->place].u1;
					this->vertices[0][3].v = g_hudLargeDigitGlyphs[this->place].v1;
					this->quad->WriteQuad(this->vertices[0], FALSE);
					this->vertices[1][0].colour = colour;
					this->vertices[1][1].colour = colour;
					this->vertices[1][2].colour = colour;
					this->vertices[1][3].colour = colour;
					this->vertices[1][0].u = g_hudGlyphs[eHUDGLYPH_LAP + this->place].u0;
					this->vertices[1][0].v = g_hudGlyphs[eHUDGLYPH_LAP + this->place].v0;
					this->vertices[1][1].u = g_hudGlyphs[eHUDGLYPH_LAP + this->place].u1;
					this->vertices[1][1].v = g_hudGlyphs[eHUDGLYPH_LAP + this->place].v0;
					this->vertices[1][2].u = g_hudGlyphs[eHUDGLYPH_LAP + this->place].u0;
					this->vertices[1][2].v = g_hudGlyphs[eHUDGLYPH_LAP + this->place].v1;
					this->vertices[1][3].u = g_hudGlyphs[eHUDGLYPH_LAP + this->place].u1;
					this->vertices[1][3].v = g_hudGlyphs[eHUDGLYPH_LAP + this->place].v1;
					this->quad->WriteQuad(this->vertices[1], FALSE);
					this->saved = this->quad->EndBatch();
					this->quad->SetDepth(1.4f, 0.0f);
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
}

// Address: 0x00103020
// Status: matching
// CRacePlace::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00220258
float g_placeDigitX = 530.0f;

// Address: 0x0022025C
float g_placeDigitY = 152.0f;

// Address: 0x00220260
float g_placeLayoutOffsets[20][3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, 221.0f, 0.0f }, { 0.0f, 221.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, 46.0f, 0.0f }, { 0.0f, 46.0f, 0.0f }, { -120.0f, 254.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, 46.0f, 0.0f }, { 0.0f, 46.0f, 0.0f }, { -280.0f, 254.0f, 0.0f }, { 0.0f, 254.0f, 0.0f } };

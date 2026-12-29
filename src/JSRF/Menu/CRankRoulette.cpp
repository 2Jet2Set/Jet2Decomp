/* JSRF Decompilation: JSRF/Menu/CRankRoulette.cpp
CRankRoulette, the roulette of the ranks on the clear screen.
*/

#include "CRankRoulette.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"

// Address: 0x0010F870
// Status: matching
// Makes the six sprites and sets their flag 1. spin == 0 shows the picture of the rank at once
// (state 3), otherwise the pictures step through first.
CRankRoulette::CRankRoulette(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT rank, UINT spin) :
	CActBase(lpParent, ActID, ActFlag) {
	this->rank = rank;
	this->spin = spin;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = 0;
	this->index = 0;
	this->fade = 0.0f;
	this->counter = 0;
	if (spin == 0) {
		this->index = rank;
		this->state = 3;
	}
	for (int i = 0; i < 6; i++) {
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, i + 0xF4);
		if (this->sprites[i] != NULL) {
			this->sprites[i]->flags &= ~eMODELFLAG_LIT;
			this->sprites[i]->flags |= eMODELFLAG_LIT;
		}
	}
}

// Address: 0x0010F950
// Status: matching
CRankRoulette::~CRankRoulette() {
}

// Address: 0x0010F960
// Status: matching
// Steps the shown sprite every ten frames (1: through the six sprites four times; 2: up to the
// one of the rank), 3 fades it in at 1/30 per frame, 4 holds it, 5 deletes the action.
void CRankRoulette::Exec0Default() {
	switch (this->state) {
	case 0:
		this->loops = 0;
		this->counter = 0;
		this->state = 1;
	case 1:
		this->counter++;
		if (this->counter >= 10) {
			this->counter = 0;
			this->index++;
			if (this->index >= 6) {
				this->index = 0;
				this->loops++;
				if (this->loops >= 4) {
					this->state = this->rank != 0 ? 2 : 3;
					return;
				}
			}
		}
		break;
	case 2:
		this->counter++;
		if (this->counter >= 10) {
			this->counter = 0;
			this->index++;
			if (this->index == this->rank) {
				this->state = 3;
				return;
			}
		}
		break;
	case 3:
		this->fade = this->fade + (1.0f / 30.0f);
		if (this->fade >= 1.0f) {
			this->fade = 1.0f;
			this->state = 4;
			return;
		}
		break;
	case 5:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x0010FA60
// Status: matching
// Draws the pictures of the ranks, the one shown last. While that fades in (state 3) a copy shrinks onto it
// from three times its size.
void CRankRoulette::DrawListDefault(unsigned phase) {
	LightSettings light;
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		TranslateY(-3.0f);
		light = *g_lightStack.currentPart;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		for (int i = 0; i < 6; i++) {
			if (i != this->index && this->sprites[i] != NULL) {
				this->sprites[i]->Draw(NULL, 0.0f);
			}
		}
		if (this->sprites[this->index] != NULL) {
			PushMatrix();
			if (0.0f < this->fade && this->fade < 1.0f) {
				float scale = 3.0f - (this->fade + this->fade);
				PushMatrix();
				TranslateZ(-0.5f);
				if (this->fade < 1.0f) {
					this->sprites[this->index]->SetPartColour(rint(this->fade * 127.5f) << 24 | 0xDCDC);
				}
				if (scale > 1.0f) {
					TranslateCoord(this->sprites[this->index]->meshes->nodeMatrix.m);
					TranslateCoord(&this->sprites[this->index]->meshes->sphere.x);
					Scale(scale, scale, 1.0f);
					TranslateNegativeCoord(&this->sprites[this->index]->meshes->sphere.x);
					TranslateNegativeCoord(this->sprites[this->index]->meshes->nodeMatrix.m);
				}
				this->sprites[this->index]->Draw(NULL, 0.0f);
				PopMatrix();
			}
			TranslateZ(-1.0f);
			this->sprites[this->index]->SetPartColour(0xFF00DCDC);
			this->sprites[this->index]->Draw(NULL, 0.0f);
			this->sprites[this->index]->SetPartColour(0xFF007F66);
			PopMatrix();
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.1f;
		break;
	}
}

// Address: 0x0010FCE0
// Status: matching
// Ends the steps and fades in the picture of the rank.
void CRankRoulette::StopAtRank() {
	if (this->state < 3) {
		this->counter = 0;
		this->index = this->rank;
		this->state = 3;
	}
}

// Address: 0x0010FD00
// Status: matching
// 1 once the picture of the rank is held.
int CRankRoulette::IsRankShown() {
	return this->state == 4;
}

// Address: 0x0010FD10
// Status: matching
// CRankRoulette::`scalar_deleting_destructor', generated with the vtable.

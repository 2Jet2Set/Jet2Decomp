/* JSRF Decompilation: JSRF/Menu/CRankRoulette.cpp
CRankRoulette, the roulette of the ranks on the clear screen.
*/

#include "CRankRoulette.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"

// Address: 0x0010F870
// Status: matching
// Makes the six sprites and sets their flag 1. spin == 0 shows the picture of the rank at once,
// otherwise the pictures step through first.
CRankRoulette::CRankRoulette(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT rank, UINT spin) :
	CActBase(lpParent, ActID, ActFlag) {
	this->rank = rank;
	this->spin = spin;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_NEW;
	this->index = 0;
	this->fade = 0.0f;
	this->counter = 0;
	if (spin == 0) {
		this->index = rank;
		this->state = STATE_FADES_IN;
	}
	for (int i = 0; i < 6; i++) {
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, i + 0xF4);
		if (this->sprites[i] != NULL) {
			SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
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
	case STATE_NEW:
		this->loops = 0;
		this->counter = 0;
		this->state = STATE_TURNS;
	case STATE_TURNS:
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
	case STATE_TURNS_TO_RANK:
		this->counter++;
		if (this->counter >= 10) {
			this->counter = 0;
			this->index++;
			if (this->index == this->rank) {
				this->state = STATE_FADES_IN;
				return;
			}
		}
		break;
	case STATE_FADES_IN:
		this->fade = this->fade + (1.0f / 30.0f);
		if (this->fade >= 1.0f) {
			this->fade = 1.0f;
			this->state = STATE_SHOWN;
			return;
		}
		break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x0010FA60
// Status: matching
// Draws the pictures of the ranks, the one shown last. While that fades in a copy shrinks onto it
// from three times its size.
void CRankRoulette::DrawListDefault(unsigned phase) {
	LightSettings light;
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position);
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
					TranslateCoord(&this->sprites[this->index]->meshes->placement.position);
					TranslateCoord(&this->sprites[this->index]->meshes->sphere.centre);
					Scale(scale, scale, 1.0f);
					TranslateNegativeCoord(&this->sprites[this->index]->meshes->sphere.centre);
					TranslateNegativeCoord(&this->sprites[this->index]->meshes->placement.position);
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
	if (this->state < STATE_FADES_IN) {
		this->counter = 0;
		this->index = this->rank;
		this->state = STATE_FADES_IN;
	}
}

// Address: 0x0010FD00
// Status: matching
// 1 once the picture of the rank is held.
int CRankRoulette::IsRankShown() {
	return this->state == STATE_SHOWN;
}

// Address: 0x0010FD10
// Status: matching
// CRankRoulette::`scalar_deleting_destructor', generated with the vtable.

/* JSRF Decompilation: JSRF/Menu/CharacterPortraits.cpp
CCharacterPortraits, the page of the pause screen with the portraits of the characters.
*/

#include "CharacterPortraits.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../SharedTables.hpp"
#include "PauseScreenTables.hpp"


extern D3DVECTOR g_portraitPositions[24];

inline void CCharacterPortraits::Exec0Default() {
	CPauseScreen * menu = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (menu == NULL && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x00115770
// Status: matching
// Looks up the pause screen (the page deletes itself without it), loads the sprites of the page and
// one for every character item that is enabled or set (the id of the item picks the file).
CCharacterPortraits::CCharacterPortraits(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_NEW;
	this->unused_0xCC = 0;
	this->frames[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 4);
	this->frames[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xD5);
	for (int i = 0; i < 24; i++) {
		if (!owner->IsItemEnabled(ePAUSEPAGE_CHARACTERS, i) && !owner->GetItemValue(ePAUSEPAGE_CHARACTERS, i)) {
			this->portraits[i] = NULL;
		} else {
			this->portraits[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, owner->GetItemId(ePAUSEPAGE_CHARACTERS, i) + 0xD6);
			if (this->portraits[i] != NULL) {
				SET_MODEL_FLAG(this->portraits[i], eMODELFLAG_LIT, TRUE);
			}
		}
	}
	this->corners = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x6B);
	this->cornersAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x12);
	this->cornersFrame = 0.0f;
	this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x80);
	this->blend = 0.0f;
	this->blendStep = 1.0f;
}

// Address: 0x00115900
// Status: matching
CCharacterPortraits::~CCharacterPortraits() {
}

// Address: 0x00115910
// Status: matching
// Removes the overlay with its menu; steps the animation of the corners around the portrait and the
// blend of the highlighted portrait, which reverses at both ends.
void CCharacterPortraits::Exec0CoveredPause() {
	CPauseScreen * menu = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (menu == NULL && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	switch (this->state) {
	case STATE_START:
		this->state = STATE_RUNS;
		this->prev = this->cur = menu->GetPageSelection(ePAUSEPAGE_CHARACTERS);
		this->blend = 0.0f;
	case STATE_RUNS:
		this->cur = menu->GetPageSelection(ePAUSEPAGE_CHARACTERS);
		if (this->cur != this->prev) {
			this->prev = this->cur;
			this->blend = 0.0f;
			this->blendStep = 1.0f;
		}
		if (this->cornersAnim != NULL) {
			this->cornersFrame += 1.0f;
			if (this->cornersFrame >= (float)this->cornersAnim->frames) {
				this->cornersFrame = 0.0f;
			}
		}
		this->blend += this->blendStep * (1.0f / 30.0f);
		if (this->blendStep > 0.0f) {
			if (this->blend >= 1.0f) {
				this->blend = 1.0f;
				this->blendStep = this->blendStep * -1.0f;
			}
		} else if (this->blend <= 0.0f) {
			this->blend = 0.0f;
			this->blendStep = this->blendStep * -1.0f;
		}
		break;
	}
}

// A colour channel faded from one value to another as t goes from 0 to 1. The cast stays on the product:
// around the whole sum it gives other code.
#define fadeChannel(t, from, to) rint((float)((t) * ((to) - (from))) + (from))

// Address: 0x00115A40
// Status: matching
// Draws the portraits and the names below them.
void CCharacterPortraits::DrawListCoveredPause(unsigned pass) {
	CPauseScreen * menu = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	switch (pass) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		LightSettings light = *g_lightStack.currentPart;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		if (this->background != NULL) {
			this->background->Draw(NULL, 0.0f);
		}
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		if (this->corners != NULL) {
			this->corners->Draw(this->cornersAnim, this->cornersFrame);
		}
		if (this->frames[0] != NULL) {
			this->frames[0]->Draw(NULL, 0.0f);
		}
		if (this->frames[1] != NULL) {
			this->frames[1]->Draw(NULL, 0.0f);
		}
		for (int i = 0; i < 24; i++) {
			CModel ** portrait = &this->portraits[i];
			D3DVECTOR * place = &g_portraitPositions[i];
			if (*portrait == NULL) {
				continue;
			}
			PushMatrix();
			TranslateNegativeCoord(&(*portrait)->meshes->placement.position.x);
			TranslateCoord(&place->x);
			if (menu->GetPageSelection(ePAUSEPAGE_CHARACTERS) != i) {
				if (menu->GetItemValue(ePAUSEPAGE_CHARACTERS, i) == 0) {
					(*portrait)->Draw(NULL, 0.0f);
				} else {
					(*portrait)->SetPartColour(0xFF404040);
					(*portrait)->Draw(NULL, 0.0f);
					(*portrait)->SetPartColour(0xFF94FFDB);
				}
			} else {
				UINT c = (((fadeChannel(this->blend, 255, 130) | 0xFFFFFF00) << 8) | fadeChannel(this->blend, 140, 70)) << 8;
				c |= fadeChannel(this->blend, 0, 0);
				(*portrait)->SetPartColour(c);
				(*portrait)->Draw(NULL, 0.0f);
				(*portrait)->SetPartColour(0xFF94FFDB);
			}
			PopMatrix();
			float width = TextStringWidth(0.6f, charNames[g_Language.Get()][g_portraitCharIds[menu->GetItemId(ePAUSEPAGE_CHARACTERS, i)]]);
			float half = width * 0.5f;
			drawText(place->x * 10.0f - half, (float)(place->y * -10.0f) + 18.0f, 1.1f, 0xFFFFFFFF, 0.6f, 0.6f, charNames[g_Language.Get()][g_portraitCharIds[menu->GetItemId(ePAUSEPAGE_CHARACTERS, i)]]);
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		float width = TextStringWidth(0.7f, g_backLineTexts[g_Language.Get()]);
		drawText(576.0f - width, 410.0f, 1.1f, 0xFFFFFFFF, 0.7f, 0.7f, g_backLineTexts[g_Language.Get()]);
		break;
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}
// Address: 0x00115DB0
// Status: matching
// CCharacterPortraits::`scalar_deleting_destructor', generated with the vtable.


// Address: 0x00221A48
D3DVECTOR g_portraitPositions[24] = {
	{13.0f, -11.0f, -2.634386f}, {24.0f, -11.0f, -2.634386f}, {35.0f, -11.0f, -2.634386f}, {46.0f, -11.0f, -2.634386f},
	{13.0f, -16.0f, -2.634386f}, {24.0f, -16.0f, -2.634386f}, {35.0f, -16.0f, -2.634386f}, {46.0f, -16.0f, -2.634386f},
	{13.0f, -21.0f, -2.634386f}, {24.0f, -21.0f, -2.634386f}, {35.0f, -21.0f, -2.634386f}, {46.0f, -21.0f, -2.634386f},
	{13.0f, -26.0f, -2.634386f}, {24.0f, -26.0f, -2.634386f}, {35.0f, -26.0f, -2.634386f}, {46.0f, -26.0f, -2.634386f},
	{13.0f, -31.0f, -2.634386f}, {24.0f, -31.0f, -2.634386f}, {35.0f, -31.0f, -2.634386f}, {46.0f, -31.0f, -2.634386f},
	{13.0f, -36.0f, -2.634386f}, {24.0f, -36.0f, -2.634386f}, {35.0f, -36.0f, -2.634386f}, {46.0f, -36.0f, -2.634386f},
};

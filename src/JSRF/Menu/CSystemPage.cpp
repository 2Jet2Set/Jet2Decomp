/* JSRF Decompilation: JSRF/Menu/CSystemPage.cpp
CSystemPage, the page of the full garage menu for saving the game and changing the settings.
*/

#include "CSystemPage.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern char ** g_saveSettingsNames[5];

// Address: 0x0011FA50
// Status: matching
CSystemPage::CSystemPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	memset(this->sprites, 0, sizeof(this->sprites));
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = STATE_NEW;
	this->unused_0x8C = 0;
	this->selected = menu->PageSelection(eROBOYPAGE_SYSTEM);
	this->previous = this->selected;
	if (g_lpActMan->GetGlobal(eGLOBAL_ROBOYINGARAGE) == 0) {
		this->sprites[0] = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 0x11);
		this->sprites[1] = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 0x10);
		this->pageTitle = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 0xF);
		this->background = (CModel *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MODEL, 0xE);
		this->anim = (Motion *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_MOTION, 0);
	} else {
		this->sprites[0] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x4D);
		this->sprites[1] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x4C);
		this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x4B);
		this->background = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x4A);
		this->anim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 4);
	}
	if (this->sprites[0] != NULL) {
		SET_MODEL_FLAG(this->sprites[0], eMODELFLAG_LIT, FALSE);
	}
	if (this->sprites[1] != NULL) {
		SET_MODEL_FLAG(this->sprites[1], eMODELFLAG_LIT, FALSE);
	}
	if (this->pageTitle != NULL) {
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_CULLED, FALSE);
	}
	if (this->background != NULL) {
		SET_MODEL_FLAG(this->background, eMODELFLAG_LIT, TRUE);
	}
	this->animFrame = 0.0f;
	this->amount = 0;
	this->step = 1.0f;
	this->flash = 0.5f;
}

// Address: 0x0011FE90
// Status: matching
// CSystemPage::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0011FEB0
// Status: matching
// Draws the title of the page, the background and the two sprites, the selected one pulsing and lit, with the lighting
// of the menu on, and the hint text of the selected page; pass 7 only resets the depth offset.
void CSystemPage::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		BOOL lighting = g_lighting;
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(1);
		}
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		LightSettings light = *g_lightStack.currentPart;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0x644600;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		if (this->background != NULL) {
			this->background->Draw(this->anim, this->animFrame);
		}
		if (this->pageTitle != NULL) {
			PushMatrix();
			TranslateZ(-1.0f);
			this->pageTitle->Draw(NULL, 0.0f);
			PopMatrix();
		}
		for (int i = 0; i < 2; i++) {
			if (i != this->selected && this->sprites[i] != NULL) {
				this->sprites[i]->Draw(NULL, 0.0f);
			}
		}
		PushMatrix();
		TranslateZ(-1.0f);
		if (this->flash > 0.0f && this->sprites[this->selected] != NULL) {
			float scale = (0.5f - this->flash) + 1.0f;
			PushMatrix();
			TranslateZ(0.5f);
			if (scale > 1.0f) {
				TranslateCoord(&this->sprites[this->selected]->meshes->nodeMatrix.m[0]);
				Scale(scale, scale, 0.0f);
				TranslateNegativeCoord(&this->sprites[this->selected]->meshes->nodeMatrix.m[0]);
			}
			if (this->flash < 1.0f) {
				this->sprites[this->selected]->alphaOverride = this->flash;
			}
			this->sprites[this->selected]->Draw(NULL, 0.0f);
			if (this->flash < 1.0f) {
				this->sprites[this->selected]->alphaOverride = -1.0f;
			}
			PopMatrix();
		}
		this->DrawSpriteLit(this->selected, this->amount);
		PopMatrix();
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (g_lighting != lighting) {
			g_lighting = lighting;
			g_pMGameGLInterface->setLighting(lighting);
		}
		drawText(66.0f, 290.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveSettingsNames[g_Language.Get()][this->selected]);
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011FC00
// Status: matching
// Not declared in the original: the implicit destructor.
CSystemPage::~CSystemPage() {
}

// Address: 0x0011FC10
// Status: matching
// Steps the animation of the background sprite and the pulse of the lit sprite, which reverses at both ends;
// a change of the selected page plays a sound and restarts the pulse.
void CSystemPage::Exec0Default() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (this->state) {
	case STATE_NEW:
	case STATE_START:
		this->state = STATE_RUNS;
		this->previous = this->selected = menu->PageSelection(eROBOYPAGE_SYSTEM);
		this->animFrame = 0.0f;
		this->amount = 0.0f;
		this->flash = 0.5f;
	case STATE_RUNS:
	this->selected = menu->PageSelection(eROBOYPAGE_SYSTEM);
	if (this->selected != this->previous) {
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
		this->previous = this->selected;
		this->amount = 0.0f;
		this->flash = 0.5f;
		this->step = 1.0f;
	}
	if (this->anim != NULL) {
		this->animFrame += 1.0f;
		if (this->animFrame >= (float)this->anim->frames) {
			this->animFrame = 0.0f;
		}
	}
	this->amount += this->step * (1.0f / 30.0f);
	if (this->step > 0.0f) {
		if (this->amount >= 1.0f) {
			this->amount = 1.0f;
			this->step = this->step * -1.0f;
		}
	} else if (this->amount <= 0.0f) {
		this->amount = 0.0f;
		this->step = this->step * -1.0f;
	}
	this->flash -= (1.0f / 60.0f);
	if (this->flash < 0.0f) {
		this->flash = 0.5f;
	}
	}
}

// Address: 0x0011FD60
// Status: matching
// Draws a sprite lit up: red goes to 0, green and blue to 255 by amount; then restores its colour.
void CSystemPage::DrawSpriteLit(int index, float amount) {
	if (this->sprites[index] != NULL) {
		UINT colour;
		g_pMGameGLInterface->GetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, (DWORD *)&colour);
		int argb[4] = {colour >> 24, (colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF};
		UINT tint = ((rint((float)(255 - argb[2]) * amount) + argb[2]) << 8) | ((rint((float)-argb[1] * amount) + argb[1]) << 16) | (rint((float)(255 - argb[3]) * amount) + argb[3]) | (argb[0] << 24);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, tint);
		this->sprites[index]->Draw(NULL, 0.0f);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, colour);
	}
}

// Address: 0x00225ADC
char * g_saveSettingsNamesJapanese[2] = {
	"\203Q\201[\203\200\202\360\225\333\221\266\202\267\202\351",
	"\220\335\222\350\202\360\225\317\215X\202\267\202\351"
};

// Address: 0x00225AE4
char * g_saveSettingsNamesEnglish[2] = {
	"Save game data",
	"Change Settings"
};

// Address: 0x00225AEC
char * g_saveSettingsNamesFrench[2] = {
	"Save game data(Fr)",
	"Change Settings(Fr)"
};

// Address: 0x00225AF4
char * g_saveSettingsNamesGerman[2] = {
	"Save game data(Ger)",
	"Change Settings(Ger)"
};

// Address: 0x00225AFC
char * g_saveSettingsNamesSpanish[2] = {
	"Save game data(Esp)",
	"Change Settings(Esp)"
};

extern char * g_saveSettingsNamesJapanese[2];
extern char * g_saveSettingsNamesEnglish[2];
extern char * g_saveSettingsNamesFrench[2];
extern char * g_saveSettingsNamesGerman[2];
extern char * g_saveSettingsNamesSpanish[2];
// Address: 0x00225B04
char ** g_saveSettingsNames[5] = {
	g_saveSettingsNamesJapanese,
	g_saveSettingsNamesEnglish,
	g_saveSettingsNamesFrench,
	g_saveSettingsNamesGerman,
	g_saveSettingsNamesSpanish
};

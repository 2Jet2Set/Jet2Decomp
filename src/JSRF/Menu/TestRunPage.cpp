/* JSRF Decompilation: JSRF/Menu/TestRunPage.cpp
CTestRunPage, a page of the full garage menu.
*/

#include <string.h>
#include "TestRunPage.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern char ** g_testRunNames[5];

// Address: 0x0011C310
// Status: matching
CTestRunPage::CTestRunPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	memset(this->sprites, 0, sizeof(this->sprites));
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = STATE_NEW;
	this->unused_0x9C = 0;
	int page = menu->PageSelection(eROBOYPAGE_TESTRUNS);
	this->selected = page;
	this->previous = page;
	this->sprites[0] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x15);
	if (this->sprites[0] != NULL) {
		SET_MODEL_FLAG(this->sprites[0], eMODELFLAG_LIT, FALSE);
	}
	this->sprites[1] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x19);
	if (this->sprites[1] != NULL) {
		SET_MODEL_FLAG(this->sprites[1], eMODELFLAG_LIT, FALSE);
	}
	this->sprites[2] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x17);
	if (this->sprites[2] != NULL) {
		SET_MODEL_FLAG(this->sprites[2], eMODELFLAG_LIT, FALSE);
	}
	this->sprites[3] = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x13);
	if (this->sprites[3] != NULL) {
		SET_MODEL_FLAG(this->sprites[3], eMODELFLAG_LIT, FALSE);
	}
	this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x1C);
	if (this->pageTitle != NULL) {
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_CULLED, FALSE);
	}
	this->background = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x1B);
	if (this->background != NULL) {
		SET_MODEL_FLAG(this->background, eMODELFLAG_LIT, TRUE);
	}
	this->anim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 0);
	this->animFrame = 0.0f;
	this->amount = 0.0f;
	this->step = 1.0f;
	this->flash = 0.5f;
}

// Address: 0x0011C730
// Status: matching
// CTestRunPage::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0011C750
// Status: matching
void CTestRunPage::DrawListDefault(unsigned pass) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (pass) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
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
			this->pageTitle->Draw(NULL, 0.0f);
			PopMatrix();
		}
		for (int i = 0; i < 4; i++) {
			if (i != this->selected && this->sprites[i] != NULL) {
				if (menu->IsItemEnabled(eROBOYPAGE_TESTRUNS, i) == 1) {
					this->sprites[i]->Draw(NULL, 0.0f);
				} else {
					this->DrawSpriteDim(i);
				}
			}
		}
		PushMatrix();
		TranslateZ(-1.0f);
		if (this->flash > 0.0f && this->sprites[this->selected] != NULL) {
			float scale = (0.5f - this->flash) + 1.0f;
			PushMatrix();
			TranslateZ(0.5f);
			if (scale > 1.0f) {
				TranslateCoord(&(this->sprites[this->selected])->meshes->nodeMatrix.m[0]);
				Scale(scale, scale, 0.0f);
				TranslateNegativeCoord(&(this->sprites[this->selected])->meshes->nodeMatrix.m[0]);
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
		drawText(90.0f, 290.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_testRunNames[g_Language.Get()][this->selected]);
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011C4B0
// Status: matching
CTestRunPage::~CTestRunPage() {
}

// Address: 0x0011C4C0
// Status: matching
// Steps the animation of the background sprite and the pulse of the lit sprite like CMainPage::Exec0Default.
void CTestRunPage::Exec0Default() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (this->state) {
	case STATE_NEW:
	case STATE_START:
		this->state = STATE_RUNS;
		this->previous = this->selected = menu->PageSelection(eROBOYPAGE_TESTRUNS);
		this->animFrame = 0.0f;
		this->amount = 0.0f;
		this->flash = 0.5f;
	case STATE_RUNS:
	this->selected = menu->PageSelection(eROBOYPAGE_TESTRUNS);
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

// Draws a sprite lit up: red goes to 0, green and blue to 255 by amount; then restores its colour.
void CTestRunPage::DrawSpriteLit(int index, float amount) {
	if (this->sprites[index] != NULL) {
		UINT colour;
		g_pMGameGLInterface->GetMaterialPart(((CModel *)this->sprites[index])->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, (DWORD *)&colour);
		int argb[4] = {colour >> 24, (colour >> 16) & 0xFF, (colour >> 8) & 0xFF, colour & 0xFF};
		UINT tint = ((rint((float)(255 - argb[2]) * amount) + argb[2]) << 8) | ((rint((float)-argb[1] * amount) + argb[1]) << 16) | (rint((float)(255 - argb[3]) * amount) + argb[3]) | (argb[0] << 24);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, tint);
		this->sprites[index]->Draw(NULL, 0.0f);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, colour);
	}
}

// Address: 0x0011C630
// Status: matching
// Draws sprite index at half brightness (like CMainPage::DrawSpriteDim), then restores the tint.
void CTestRunPage::DrawSpriteDim(int index) {
	if (this->sprites[index] != NULL) {
		DWORD material;
		g_pMGameGLInterface->GetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, &material);
		int c[4];
		c[0] = material >> 24;
		c[1] = (material >> 16) & 0xFF;
		c[2] = (material >> 8) & 0xFF;
		c[3] = material & 0xFF;
		UINT tint = (((((c[0] << 8) | rint((float)c[1] * 0.5f)) << 8) | rint((float)c[2] * 0.5f)) << 8) | rint((float)c[3] * 0.5f);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, tint);
		this->sprites[index]->Draw(NULL, 0.0f);
		g_pMGameGLInterface->SetMaterialPart(this->sprites[index]->meshes->parts[1].texture, eMATERIALPART_DIFFUSE, material);
	}
}

// Address: 0x0022562C
char * g_testRunNamesJapanese[4] = {
	"\203W\203F\203b\203g\203O\203\211\203t\203B\203e\203B",
	"\203W\203F\203b\203g\203e\203N",
	"\203W\203F\203b\203g\203_\203b\203V\203\205",
	"\203W\203F\203b\203g\203t\203\211\203b\203O"
};

// Address: 0x0022563C
char * g_testRunNamesEnglish[4] = {
	"Jet Graffiti",
	"Jet Tech",
	"Jet Dash",
	"Jet Flag"
};

// Address: 0x0022564C
char * g_testRunNamesFrench[4] = {
	"Jet Graffiti(Fr)",
	"Jet Tech(Fr)",
	"Jet Dash(Fr)",
	"Jet Flag(Fr)"
};

// Address: 0x0022565C
char * g_testRunNamesGerman[4] = {
	"Jet Graffiti(Ger)",
	"Jet Tech(Ger)",
	"Jet Dash(Ger)",
	"Jet Flag(Ger)"
};

// Address: 0x0022566C
char * g_testRunNamesSpanish[4] = {
	"Jet Graffiti(Esp)",
	"Jet Tech(Esp)",
	"Jet Dash(Esp)",
	"Jet Flag(Esp)"
};

extern char * g_testRunNamesJapanese[4];
extern char * g_testRunNamesEnglish[4];
extern char * g_testRunNamesFrench[4];
extern char * g_testRunNamesGerman[4];
extern char * g_testRunNamesSpanish[4];
// Address: 0x0022567C
char ** g_testRunNames[5] = {
	(char * *)g_testRunNamesJapanese,
	(char * *)g_testRunNamesEnglish,
	(char * *)g_testRunNamesFrench,
	(char * *)g_testRunNamesGerman,
	(char * *)g_testRunNamesSpanish
};

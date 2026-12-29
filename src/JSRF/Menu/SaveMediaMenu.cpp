/* JSRF Decompilation: JSRF/Menu/SaveMediaMenu.cpp
CSaveMediaMenu, the first page of the save menu.
*/

#include "SaveMediaMenu.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x0011E100
// Status: matching
CSaveMediaMenu::CSaveMediaMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode) :
	CActBase(lpParent, ActID, ActFlag) {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	this->mode = mode;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = STATE_NEW;
	this->unused_0xB0 = 0;
	this->selected = menu->GetMenuCursor(eSAVEMENU_MEDIA);
	this->previous = this->selected;
	this->hardDisk = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x94);
	if (this->hardDisk != NULL) {
		SET_MODEL_FLAG(this->hardDisk, eMODELFLAG_LIT, TRUE);
	}
	this->memoryUnit = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x95);
	if (this->memoryUnit != NULL) {
		SET_MODEL_FLAG(this->memoryUnit, eMODELFLAG_LIT, TRUE);
	}
	this->decorations = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x93);
	if (this->decorations != NULL) {
		SET_MODEL_FLAG(this->decorations, eMODELFLAG_LIT, TRUE);
	}
	this->modeTitle = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->mode + 0x91);
	if (this->modeTitle != NULL) {
		SET_MODEL_FLAG(this->modeTitle, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->modeTitle, eMODELFLAG_CULLED, FALSE);
	}
	this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x90);
	if (this->background != NULL) {
		SET_MODEL_FLAG(this->background, eMODELFLAG_LIT, TRUE);
	}
	this->backgroundAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x15);
	this->frame = 0.0f;
	this->blend = 0.0f;
	this->step = 1.0f;
	this->pulse = 0.5f;
}

// Address: 0x0011E2A0
// Status: matching
// Not declared in the original: the implicit destructor.
CSaveMediaMenu::~CSaveMediaMenu() {
}

// Address: 0x0011E2B0
// Status: matching
// Follows the item under the cursor of the save menu: restarts the pulse and plays a sound when it
// changes; steps the animation, the blend (which reverses at both ends) and the pulse (which
// restarts from 0.5 when it runs out).
void CSaveMediaMenu::Exec0Default() {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	if (menu == NULL) {
		return;
	}
	switch (this->state) {
	case STATE_NEW:
	case STATE_START:
		this->state = STATE_RUNS;
		this->selected = menu->GetMenuCursor(eSAVEMENU_MEDIA);
		this->previous = this->selected;
		this->frame = 0.0f;
		this->blend = 0.0f;
		this->pulse = 0.5f;
	case STATE_RUNS:
		this->selected = menu->GetMenuCursor(eSAVEMENU_MEDIA);
		if (this->selected != this->previous) {
			playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
			this->previous = this->selected;
			this->blend = 0.0f;
			this->pulse = 0.5f;
			this->step = 1.0f;
		}
		break;
	default:
		return;
	}
	if (this->backgroundAnim != NULL) {
		this->frame = this->frame + 1.0f;
		if (this->frame >= (float)this->backgroundAnim->frames) {
			this->frame = 0.0f;
		}
	}
	this->blend = this->step * (1.0f / 30.0f) + this->blend;
	if (this->step > 0.0f) {
		if (this->blend >= 1.0f) {
			this->blend = 1.0f;
			this->step = this->step * -1.0f;
		}
	} else if (this->blend <= 0.0f) {
		this->blend = 0.0f;
		this->step = this->step * -1.0f;
	}
	this->pulse = this->pulse - (1.0f / 60.0f);
	if (this->pulse < 0.0f) {
		this->pulse = 0.5f;
	}
}

// Address: 0x0011E420
// Status: matching
// Draws the items (one that cannot be chosen dimmed, the one under the cursor with a copy that grows and
// fades), the decorations, the title of the screen and below it the name of the item or of the save under the
// cursor.
void CSaveMediaMenu::DrawListDefault(unsigned phase) {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	if (menu == NULL) {
		return;
	}
	switch (phase) {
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
		if (this->background) {
			this->background->Draw(this->backgroundAnim, this->frame);
		}
		if (this->modeTitle) {
			PushMatrix();
			TranslateZ(-1.0f);
			this->modeTitle->Draw(0, 0);
			PopMatrix();
		}
		if (this->hardDisk) {
			PushMatrix();
			TranslateCoord(&g_saveMediaMenuPlaces[0].x);
			if (menu->IsItemEnabled(eSAVEMENU_MEDIA, 0)) {
				if (this->selected == 0) {
					float scale = (0.5f - this->pulse) + 1.0f;
					PushMatrix();
					TranslateZ(0.5f);
					if (scale > 1.0f) {
						Scale(scale, scale, 0.0f);
					}
					if (this->pulse < 1.0f) {
						this->hardDisk->alphaOverride = this->pulse;
					}
					this->hardDisk->Draw(0, 0);
					if (this->pulse < 1.0f) {
						this->hardDisk->alphaOverride = -1.0f;
					}
					PopMatrix();
				}
				this->hardDisk->Draw(0, 0);
			} else {
				this->hardDisk->alphaOverride = 0.7f;
				this->hardDisk->Draw(0, 0);
				this->hardDisk->alphaOverride = -1.0f;
			}
			PopMatrix();
		}
		if (this->memoryUnit) {
			int i = 1;
			do {
				PushMatrix();
				TranslateCoord(&g_saveMediaMenuPlaces[i].x);
				if (menu->IsItemEnabled(eSAVEMENU_MEDIA, i)) {
					if (this->selected == i) {
						float scale = (0.5f - this->pulse) + 1.0f;
						PushMatrix();
						TranslateZ(0.5f);
						if (scale > 1.0f) {
							Scale(scale, scale, 0.0f);
						}
						if (this->pulse < 1.0f) {
							this->memoryUnit->alphaOverride = this->pulse;
						}
						this->memoryUnit->Draw(0, 0);
						if (this->pulse < 1.0f) {
							this->memoryUnit->alphaOverride = -1.0f;
						}
						PopMatrix();
					}
					this->memoryUnit->Draw(0, 0);
				} else if (menu->GetHeader(i)->devicePresent != 0) {
					this->memoryUnit->alphaOverride = 0.7f;
					this->memoryUnit->Draw(0, 0);
					this->memoryUnit->alphaOverride = -1.0f;
				}
				PopMatrix();
				i++;
			} while (i < 9);
		}
		if (this->decorations) {
			int i = 9;
			do {
				PushMatrix();
				TranslateCoord(&g_saveMediaMenuPlaces[i].x);
				this->decorations->Draw(0, 0);
				PopMatrix();
				i++;
			} while (i < 13);
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		drawText(86.0f, 90.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveScreenTitles[g_Language.Get()][this->mode]);
		if (this->selected == 0) {
			drawText(240.0f, 374.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveMediaNames[g_Language.Get()][8]);
		} else {
			SXboxSaveInfoHeader * header = menu->GetHeader(this->selected);
			if (header->saveName[0] == 0) {
				drawText(240.0f, 374.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveMediaNames[g_Language.Get()][this->selected - 1]);
			} else {
				// the low byte is stored in both arms: in one place, name would lie elsewhere in the frame
				char name[64];
				UINT n = 0;
				int len = 0;
				while (header->saveName[n] > 0) {
					if (header->saveName[n] > 0xFF) {
						name[len++] = (char)(header->saveName[n] >> 8);
						name[len++] = (char)header->saveName[n];
					} else {
						name[len++] = (char)header->saveName[n];
					}
					if (n >= 31) {
						break;
					}
					n++;
				}
				name[len] = '\0';
				drawText(240.0f, 374.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, name);
			}
		}
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011E8C0
// Status: matching
// CSaveMediaMenu::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x002259B0
char * g_saveScreenTitlesJapanese[2] = {
	"\225\333\221\266\202\267\202\351\217\352\217\212\202\360\221I\221\360\202\265\202\353", "\203f\201[\203^\202\252\223\374\202\301\202\304\202\242\202\351\217\352\217\212\202\360\221I\221\360\202\265\202\353"
};

// Address: 0x002259B8
char * g_saveScreenTitlesEnglish[2] = {
	"Select a Media for Data Saving", "Select a Media for Data Loading"
};

// Address: 0x002259C0
char * g_saveScreenTitlesFrench[2] = {
	"Select a Media for Data Saving(Fr)", "Select a Media for Data Loading(Fr)"
};

// Address: 0x002259C8
char * g_saveScreenTitlesGerman[2] = {
	"Select a Media for Data Saving(Ger)", "Select a Media for Data Loading(Ger)"
};

// Address: 0x002259D0
char * g_saveScreenTitlesSpanish[2] = {
	"Select a Media for Data Saving(Esp)", "Select a Media for Data Loading(Esp)"
};

extern char * g_saveScreenTitlesJapanese[2];
extern char * g_saveScreenTitlesEnglish[2];
extern char * g_saveScreenTitlesFrench[2];
extern char * g_saveScreenTitlesGerman[2];
extern char * g_saveScreenTitlesSpanish[2];
// Address: 0x002259D8
char ** g_saveScreenTitles[5] = {
	g_saveScreenTitlesJapanese, g_saveScreenTitlesEnglish, g_saveScreenTitlesFrench, g_saveScreenTitlesGerman, g_saveScreenTitlesSpanish
};

// Address: 0x002259F0
D3DVECTOR g_saveMediaMenuPlaces[13] = { { 14.412255f, -17.98721f, 0.0f }, { 27.09515f, -14.57385f, 0.0f }, { 27.09515f, -22.32734f, 0.0f }, { 36.09515f, -14.57385f, 0.0f }, { 36.09515f, -22.32734f, 0.0f }, { 45.09515f, -14.57385f, 0.0f }, { 45.09515f, -22.32734f, 0.0f }, { 54.09515f, -14.57385f, 0.0f }, { 54.09515f, -22.32734f, 0.0f }, { 27.09515f, -31.44024f, 0.0f }, { 36.23414f, -31.44024f, 0.0f }, { 45.23414f, -31.44024f, 0.0f }, { 54.23414f, -31.44024f, 0.0f } };

/* JSRF Decompilation: JSRF/Menu/SaveSlots.cpp
CSaveSlots, the page of the save menu with the three slots.
*/

#include "SaveSlots.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x0011DA60
// Status: matching
CSaveSlots::CSaveSlots(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode, int source) :
	CActBase(lpParent, ActID, ActFlag) {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	this->mode = mode;
	this->source = source;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = 0;
	this->unused_0x9C = 0;
	int slot = menu->GetMenuCursor(1);
	this->selected = slot;
	this->previous = slot;
	if (this->source == 0) {
		this->headerSprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x94);
		if (this->headerSprite != NULL) {
			this->headerSprite->flags &= ~eMODELFLAG_LIT;
			this->headerSprite->flags |= eMODELFLAG_LIT;
		}
		this->headerAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x26);
	} else {
		this->headerSprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x95);
		if (this->headerSprite != NULL) {
			this->headerSprite->flags &= ~eMODELFLAG_LIT;
			this->headerSprite->flags |= eMODELFLAG_LIT;
		}
		this->headerAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x27);
	}
	this->headerFrame = 0.0f;
	for (int i = 0; i < 3; i++) {
		this->slots[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x97 + i);
		if (this->slots[i] != NULL) {
			this->slots[i]->flags &= ~eMODELFLAG_LIT;
			this->slots[i]->flags |= eMODELFLAG_LIT;
		}
	}
	this->modeTitle = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, this->mode + 0x91);
	if (this->modeTitle != NULL) {
		this->modeTitle->flags &= ~eMODELFLAG_LIT;
		this->modeTitle->flags |= eMODELFLAG_LIT;
		this->modeTitle->flags &= ~eMODELFLAG_CULLED;
	}
	this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x96);
	if (this->background != NULL) {
		this->background->flags &= ~eMODELFLAG_LIT;
		this->background->flags |= eMODELFLAG_LIT;
	}
	this->backgroundAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x15);
	this->backgroundFrame = 0.0f;
}

// Address: 0x0011DC20
// Status: matching
// Not declared in the original: the implicit destructor.
CSaveSlots::~CSaveSlots() {
}

// Address: 0x0011DC30
// Status: matching
// Follows the slot under the cursor of the save menu, with a sound when it changes, and steps the two
// animations.
void CSaveSlots::Exec0Default() {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	switch (this->state) {
	case 0:
	case 1:
		this->state = 3;
		this->selected = menu->GetMenuCursor(1);
		this->previous = this->selected;
		this->headerFrame = 0.0f;
		this->backgroundFrame = 0.0f;
	case 3:
		this->selected = menu->GetMenuCursor(1);
		if (this->selected != this->previous) {
			playSound(eSFXFILE_SYS, 3, NULL);
			this->previous = this->selected;
		}
		break;
	default:
		return;
	}
	if (this->backgroundAnim) {
		this->backgroundFrame = this->backgroundFrame + 1.0f;
		if (this->backgroundFrame >= (float)this->backgroundAnim->frames) {
			this->backgroundFrame = 0.0f;
		}
	}
	if (this->headerAnim) {
		this->headerFrame = this->headerFrame + 1.0f;
		if (this->headerFrame >= (float)this->headerAnim->frames) {
			this->headerFrame = 0.0f;
		}
	}
}

// Address: 0x0011DD10
// Status: matching
// Draws the pictures of the three slots, the one under the cursor lit, an unused one dimmer than the others,
// and beside each its chapter and play time (at most 99 hours), or that it is empty.
void CSaveSlots::DrawListDefault(unsigned phase) {
	CSaveMenu * menu = (CSaveMenu *)g_lpActMan->GetAction(eACTID_SAVEMENU);
	if (menu == NULL) {
		return;
	}
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		SaveSlot * saved = menu->GetSlots();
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
			this->background->Draw(this->backgroundAnim, this->backgroundFrame);
		}
		if (this->headerSprite) {
			this->headerSprite->Draw(this->headerAnim, this->headerFrame);
		}
		if (this->modeTitle) {
			PushMatrix();
			TranslateZ(-1.0f);
			this->modeTitle->Draw(NULL, 0.0f);
			PopMatrix();
		}
		for (int i = 0; i < 3; i++) {
			// drawn in each arm: in one place ahead of the test it compiles differently
			if (this->slots[i]) {
				if (this->selected == i) {
					this->slots[i]->Draw(0, 0);
				} else {
					if (menu->IsItemEnabled(1, i)) {
						this->slots[i]->SetPartColour(0xFF646464);
						this->slots[i]->Draw(0, 0);
					} else {
						this->slots[i]->SetPartColour(0xFF646464);
						this->slots[i]->alphaOverride = 0.5f;
						this->slots[i]->Draw(0, 0);
						this->slots[i]->alphaOverride = -1.0f;
					}
					this->slots[i]->SetPartColour(0xFFB2B2B2);
				}
			}
			char text[32];
			if (saved && saved[i].used) {
				float top = (float)i * 76.0f;
				drawText(290.0f, top + 132.0f, 1.1f, 0xFF000000, 0.7f, 0.7f, saveScreenMessages[g_Language.Get()][i + 1]);
				wsprintf(text, "%s %d", saveScreenMessages[g_Language.Get()][8], saved[i].chapter);
				drawText(290.0f, top + 150.0f, 1.1f, 0xFF000000, 0.75f, 0.75f, text);
				UINT minutes = saved[i].playtime / 60 % 60;
				UINT hours = saved[i].playtime / 60 / 60;
				if (hours > 99) {
					hours = 99;
				}
				wsprintf(text, "%s %02d:%02d", saveScreenMessages[g_Language.Get()][9], hours, minutes);
				drawText(290.0f, top + 168.0f, 1.1f, 0xFF000000, 0.75f, 0.75f, text);
			} else if (this->mode == 0) {
				drawText(290.0f, (float)i * 76.0f + 132.0f, 1.1f, 0xFF000000, 0.8f, 0.8f, saveScreenMessages[g_Language.Get()][0]);
			} else {
				drawText(290.0f, (float)i * 76.0f + 132.0f, 1.1f, 0xFF000000, 0.8f, 0.8f, saveScreenMessages[g_Language.Get()][0]);
			}
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		drawText(86.0f, 90.0f, 1.1f, 0xFFFFFFFF, 0.8f, 0.8f, saveScreenMessages[g_Language.Get()][4]);
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011E0E0
// Status: matching
// CSaveSlots::`scalar_deleting_destructor', generated with the vtable.

extern char * saveScreenMessagesJa[11];

extern char * saveScreenMessagesEn[11];

extern char * saveScreenMessagesFr[11];

extern char * saveScreenMessagesDe[11];

extern char * saveScreenMessagesEs[11];

extern char ** saveScreenMessages[5];

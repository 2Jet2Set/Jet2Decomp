/* JSRF Decompilation: JSRF/Hud/CCaption.cpp
CCaption, words shown over the screen. The kind picks one of three types, each with its functions for loading,
running and drawing; all three run through the same states: 0 starts, 1 fades in (30 frames), 2 plays the
first animation (45 frames), 3 the second (65 frames), 4 tells the creator, 5 waits, 6 fades out, 7 deletes
the action.
*/

#include "../Menu/CClearScreen.hpp" // CMissionWindow, and CCaption.hpp
#include "../Menu/CMissionEndMenu.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"
#include "../SharedTables.hpp" // eSTAGE

// The state functions of the three types: make the files, run, draw
// Address: 0x0021FDA8
static CaptionState g_captionLoadFunctions[3] = {
	&CCaption::LoadSingleFiles,
	&CCaption::LoadStageNameFiles,
	&CCaption::LoadLayeredFiles,
};
// Address: 0x0021FDB4
static CaptionState g_captionUpdateFunctions[3] = {
	&CCaption::UpdateSingle,
	&CCaption::UpdateStageName,
	&CCaption::UpdateLayered,
};
// Address: 0x0021FDC0
static CaptionState g_captionDrawFunctions[3] = {
	&CCaption::DrawSingle,
	&CCaption::DrawSingle,
	&CCaption::DrawLayered,
};

// Offsets of the draw by player cursor (four per camera mode)
// Address: 0x0021FDD0
static D3DVECTOR g_captionDrawOffsets[20] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { -5.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, -3.0f, 0.0f }, { -5.0f, -3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, -3.0f, 0.0f }, { -5.0f, -3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -5.0f, 0.0f, 0.0f },
};

// Address: 0x000FBFD0
// Status: matching
// Makes the action of the kind `kind`. `done` is an integer of the creator that
// the action sets to 1 when it is done.
CCaption::CCaption(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT kind, void * done, UINT flags, UINT delay) :
	CActBase(lpParent, ActID, ActFlag) {
	this->kind = kind;
	this->flags = flags;
	this->delay = delay;
	this->models[0] = NULL;
	this->models[1] = NULL;
	this->models[2] = NULL;
	this->animation3 = NULL;
	this->backModel = NULL;
	this->animations[0] = NULL;
	this->animations[1] = NULL;
	this->type = TYPE_SINGLE;
	this->drawFlags = 0;
	this->done = (int *)done;
	if (done != NULL) {
		*this->done = 0;
	}
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_SET_UP;
	this->counter = 0;
	this->alpha = 0.0f;
	this->backAlpha = 0.0f;
	this->frame = 0.0f;
	switch (this->kind) {
	case eCAPTION_FINISH: case eCAPTION_GAMEOVER: case eCAPTION_GAMESET: case eCAPTION_YOULOSE:
	case eCAPTION_CLEARED: case eCAPTION_PERFECT: case eCAPTION_TIMEOVER: case eCAPTION_YOUWIN:
	case 10: case eCAPTION_TIMEUP: case eCAPTION_COMPLETE: case eCAPTION_GRAFFITICLEARED:
	case eCAPTION_GRAFFITICOMPLETE: case eCAPTION_FINALLAP:
		this->type = TYPE_LAYERED;
		break;
	case eCAPTION_DISC: case eCAPTION_BAR:
	case eCAPTION_FLAG: case eCAPTION_1ST: case eCAPTION_2ND: case eCAPTION_3RD: case eCAPTION_4TH:
		this->type = TYPE_SINGLE;
		break;
	case eCAPTION_STAGENAME + eSTAGE_SHIBUYATERMINAL: case eCAPTION_STAGENAME + eSTAGE_CHUOSTREET:
	case eCAPTION_STAGENAME + eSTAGE_DOGENZAKAHILL: case eCAPTION_STAGENAME + eSTAGE_HIKAGESTREET:
	case eCAPTION_STAGENAME + eSTAGE_ROKKAKUDAIHEIGHTS: case eCAPTION_STAGENAME + eSTAGE_SEWAGEFACILITY:
	case eCAPTION_STAGENAME + eSTAGE_KIBOGAOKAHILL: case eCAPTION_STAGENAME + eSTAGE_SEWAGEBOTTOM:
	case eCAPTION_STAGENAME + eSTAGE_RESIDENTIALZONE: case eCAPTION_STAGENAME + eSTAGE_99THSTREET:
	case eCAPTION_STAGENAME + eSTAGE_DINOSAURIANSQUARE: case eCAPTION_STAGENAME + eSTAGE_EXPOSTADIUM:
	case eCAPTION_STAGENAME + eSTAGE_HIGHWAYZERO: case eCAPTION_STAGENAME + eSTAGE_PHARAOHPARK:
	case eCAPTION_STAGENAME + eSTAGE_LASTSTAGE: case eCAPTION_STAGENAME + eSTAGE_TOKYOLINE:
	case eCAPTION_STAGENAME + eSTAGE_TOWER: case eCAPTION_STAGENAME + eSTAGE_SHOWAPARK:
	case eCAPTION_STAGENAME + eSTAGE_RADENPARK: case eCAPTION_STAGENAME + eSTAGE_TSUZURAPARK:
	case eCAPTION_STAGENAME + eSTAGE_REGULATORYDISTRICT: case eCAPTION_STAGENAME + eSTAGE_SECONDSTADIUM:
	case eCAPTION_STAGENAME + eSTAGE_GARAGE:
		this->type = TYPE_STAGE_NAME;
		break;
	}
	(this->*g_captionLoadFunctions[this->type])();
	this->animation = this->animations[0];
	this->viewportIndex = 0;
	if (this->flags & eCAPTIONFLAG_INVIEWPORT) {
		CActBase * owner;
		if (this->flags & eCAPTIONFLAG_OFWINDOW) {
			owner = this->getParentAction();
		} else if (this->flags & eCAPTIONFLAG_OFCLEARSCREEN) {
			owner = g_lpActMan->GetAction(((CClearScreen *)this->getParentAction())->ownerId);
		} else if (this->flags & eCAPTIONFLAG_OFENDMENU) {
			owner = g_lpActMan->GetAction(((CMissionEndMenu *)this->getParentAction())->creatorId);
		} else {
			owner = NULL;
		}
		if (owner != NULL) {
			this->viewportIndex = ((CMissionWindow *)owner)->GetViewportIndex();
		}
	}
	this->scale = 1.0f;
}

// Address: 0x000FC1A0
// Status: matching
// Lets go of the owner that the flags name, the one that the constructor asked for the place.
CCaption::~CCaption() {
	if (this->flags & eCAPTIONFLAG_ISWINDOWPART) {
		CMissionWindow * owner;
		if (this->flags & eCAPTIONFLAG_OFWINDOW) {
			// the call stands in each branch: once behind them it compiles differently
			owner = (CMissionWindow *)this->getParentAction();
			if (owner != NULL) {
				owner->ForgetPart(CMissionWindow::PART_FINALLAP);
			}
		} else if (this->flags & eCAPTIONFLAG_OFCLEARSCREEN) {
			owner = (CMissionWindow *)g_lpActMan->GetAction(((CClearScreen *)this->getParentAction())->ownerId);
			if (owner != NULL) {
				owner->ForgetPart(CMissionWindow::PART_FINALLAP);
			}
		} else if (this->flags & eCAPTIONFLAG_OFENDMENU) {
			owner = (CMissionWindow *)g_lpActMan->GetAction(((CMissionEndMenu *)this->getParentAction())->creatorId);
			if (owner != NULL) {
				owner->ForgetPart(CMissionWindow::PART_FINALLAP);
			}
		}
	}
}

// Address: 0x000FC250
// Status: matching
// Starts the fade in when the camera mode allows it, runs the state of the type,
// then fades in or out by 0.05 per frame.
void CCaption::Exec0Default() {
	if (this->state == STATE_SET_UP && (this->flags & eCAPTIONFLAG_INVIEWPORT) && g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) > 1) {
		switch (this->kind) {
		case eCAPTION_FINALLAP:
			this->scale = 1.6f;
			break;
		case eCAPTION_BAR:
			this->scale = 1.4f;
			break;
		}
		this->drawFlags |= DRAW_IN_VIEWPORT;
	}
	(this->*g_captionUpdateFunctions[this->type])();
	if (this->drawFlags & DRAW_FADES_OUT) {
		this->backAlpha -= 0.05f;
		if (this->backAlpha < 0.0f) {
			this->backAlpha = 0.0f;
		}
		this->alpha -= 0.05f;
		if (this->alpha < 0.0f) {
			this->alpha = 0.0f;
		}
	} else if ((this->drawFlags & DRAW_FADES_IN) && this->state != STATE_FADE_OUT) {
		this->backAlpha += 0.05f;
		if (this->backAlpha > 1.0f) {
			this->backAlpha = 1.0f;
		}
		this->alpha += 0.05f;
		if (this->alpha > 1.0f) {
			this->alpha = 1.0f;
			this->drawFlags &= ~DRAW_FADES_IN;
		}
	}
}

// Address: 0x000FC370
// Status: matching
// Draws in the passes 0, 3, 5 and 8 (FINAL LAP lit from the front);
// pass 7 only moves the sort depth.
void CCaption::DrawListDefault(unsigned phase) {
	if (this->flags & eCAPTIONFLAG_HIDDEN) {
		return;
	}
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: case eDRAWPHASE_SORTED1: case eDRAWPHASE_OPAQUE2: case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		if (this->kind == eCAPTION_FINALLAP) {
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
		}
		TranslateCoord(&this->position);
		if (this->flags & eCAPTIONFLAG_HIGHER) {
			TranslateY(8.0f);
		}
		(this->*g_captionDrawFunctions[this->type])();
		if (this->kind == eCAPTION_FINALLAP) {
			g_lightStack.PopPart();
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x000FC4A0
// Status: matching
// Sets the state; STATE_TELL_DONE also puts the alpha at 1 and the second animation in place.
int CCaption::SetState(int state) {
	this->state = state;
	if (state == STATE_TELL_DONE) {
		this->alpha = 1.0f;
		this->frame3 = 255.0f;
		this->animation = this->animations[1];
	}
	return state;
}

// Address: 0x000FC4D0
// Status: matching
// Sets or clears bits of drawFlags.
void CCaption::SetFlagBits(UINT mask, BOOL on) {
	if (on) {
		this->drawFlags |= mask;
	} else {
		this->drawFlags &= ~mask;
	}
}

// Address: 0x000FC500
// Status: matching
// Type 0: the models by kind (8, 9 and 39 have their own, 40-43 and the rest follow the kind)
// and the two animations 7 and 8.
void CCaption::LoadSingleFiles() {
	switch (this->kind) {
	case eCAPTION_DISC:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x24);
		break;
	case eCAPTION_BAR:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x25);
		break;
	case eCAPTION_FLAG:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x7A);
		break;
	case eCAPTION_1ST: case eCAPTION_2ND: case eCAPTION_3RD: case eCAPTION_4TH:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->kind + 0x54);
		if (this->models[0] != NULL) {
			SET_MODEL_FLAG(this->models[0], eMODELFLAG_LIT, TRUE);
		}
		break;
	default:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->kind + 0x1C);
		this->backModel = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x36);
		break;
	}
	this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 7);
	this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 8);
}

// Address: 0x000FC5F0
// Status: matching
// Type 1: the name of a stage and the bar behind it.
void CCaption::LoadStageNameFiles() {
	this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->kind + 0x3C);
	this->backModel = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x62);
	this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 9);
}

// Address: 0x000FC630
// Status: matching
// Type 2: up to three models (13, 14 and 44 have their own) and the animations 0x10, 7 and 8.
void CCaption::LoadLayeredFiles() {
	switch (this->kind) {
	case eCAPTION_FINISH: case eCAPTION_GAMEOVER: case eCAPTION_GAMESET: case eCAPTION_YOULOSE:
	case eCAPTION_CLEARED: case eCAPTION_PERFECT: case eCAPTION_TIMEOVER: case eCAPTION_YOUWIN:
	case eCAPTION_DISC:
	case 10: case eCAPTION_TIMEUP: case eCAPTION_COMPLETE:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->kind + 0x1C);
		this->models[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, this->kind + 0x29);
		this->backModel = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x36);
		break;
	case eCAPTION_GRAFFITICLEARED:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x20);
		this->models[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x2D);
		this->models[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x37);
		this->backModel = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x36);
		break;
	case eCAPTION_GRAFFITICOMPLETE:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x28);
		this->models[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x35);
		this->models[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x37);
		this->backModel = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x36);
		break;
	case eCAPTION_FINALLAP:
		this->models[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x38);
		if (this->models[0] != NULL) {
			SET_MODEL_FLAG(this->models[0], eMODELFLAG_LIT, FALSE);
		}
		break;
	}
	this->animation3 = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x10);
	this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 7);
	this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 8);
}

// Address: 0x000FC7B0
// Status: matching
// The machine of the type 0 (see the header of this file).
void CCaption::UpdateSingle() {
	switch ((UINT)this->state) {
	case STATE_SET_UP:
		this->counter = 0;
		this->alpha = 0.0f;
		this->backAlpha = 0.0f;
		this->pulseStep = -1.0f;
		this->frame = 0.0f;
		if (this->backModel != NULL) {
			this->state = STATE_BACK_FADES_IN;
		} else {
			this->counter = 0x2D;
			this->state = STATE_WORDS_FADE_IN;
		}
	case STATE_BACK_FADES_IN:
		this->backAlpha += 1.0f / 30.0f;
		if (this->backAlpha >= 1.0f) {
			this->backAlpha = 1.0f;
		}
		this->frame += 1.0f;
		this->counter++;
		if (this->counter >= 30) {
			this->backAlpha = 1.0f;
			this->state = STATE_BACK_ALONE;
		}
		break;
	case STATE_BACK_ALONE:
		this->frame += 1.0f;
		if (this->frame > (float)this->animation->frames - 1.0f) {
			this->frame = 0.0f;
		}
		this->counter++;
		if (this->counter >= 45) {
			this->state = STATE_WORDS_FADE_IN;
			this->animation = this->animations[1];
			this->frame = 0.0f;
		}
		break;
	case STATE_WORDS_FADE_IN:
		this->alpha += 0.05f;
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		this->counter++;
		if (this->counter >= 65) {
			this->alpha = 1.0f;
			this->state = STATE_TELL_DONE;
		}
		break;
	case STATE_TELL_DONE:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->done != NULL) {
			*this->done = 1;
		}
		this->state = STATE_STAY;
		break;
	case STATE_STAY:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->flags & eCAPTIONFLAG_PULSES) {
			this->alpha += this->pulseStep * (1.0f / 30.0f);
			this->backAlpha += this->pulseStep * (1.0f / 30.0f);
			if (this->pulseStep < 0.0f) {
				if (this->alpha <= 0.0f) {
					this->pulseStep = this->pulseStep * -1.0f;
				}
			} else if (this->alpha >= 1.0f) {
				this->pulseStep = this->pulseStep * -1.0f;
			}
		}
		if (this->delay > 0) {
			this->delay--;
			if (this->delay >= 0) {
				this->state = STATE_FADE_OUT;
			}
		}
		break;
	case STATE_FADE_OUT:
		this->alpha -= 0.05f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
		}
		this->backAlpha -= 0.05f;
		if (this->backAlpha <= 0.0f) {
			this->backAlpha = 0.0f;
		}
		if (this->alpha == 0.0f && this->backAlpha == 0.0f) {
			this->state = STATE_DELETE;
		}
		break;
	case STATE_DELETE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000FCB40
// Status: matching
// The machine of the type 1: no fade in of the second alpha, no bounce.
void CCaption::UpdateStageName() {
	switch ((UINT)this->state) {
	case STATE_SET_UP:
		this->counter = 0;
		this->alpha = 0.0f;
		this->backAlpha = 1.0f;
		this->pulseStep = -1.0f;
		this->frame = 0.0f;
		this->state = STATE_BACK_FADES_IN;
	case STATE_BACK_FADES_IN:
		this->frame += 1.0f;
		this->counter++;
		if (this->counter >= 30) {
			this->state = STATE_BACK_ALONE;
		}
		break;
	case STATE_BACK_ALONE:
		this->frame += 1.0f;
		if (this->frame > (float)this->animation->frames - 1.0f) {
			this->frame = 0.0f;
		}
		this->counter++;
		if (this->counter >= 45) {
			this->state = STATE_WORDS_FADE_IN;
			this->animation = this->animations[1];
			this->frame = 0.0f;
		}
		break;
	case STATE_WORDS_FADE_IN:
		this->alpha += 0.05f;
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		this->counter++;
		if (this->counter >= 65) {
			this->alpha = 1.0f;
			this->state = STATE_TELL_DONE;
		}
		break;
	case STATE_TELL_DONE:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->done != NULL) {
			*this->done = 1;
		}
		this->state = STATE_STAY;
		break;
	case STATE_STAY:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->delay > 0) {
			this->delay--;
			if (this->delay >= 0) {
				this->state = STATE_FADE_OUT;
			}
		}
		break;
	case STATE_FADE_OUT:
		this->alpha -= 0.05f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
		}
		this->backAlpha -= 0.05f;
		if (this->backAlpha <= 0.0f) {
			this->backAlpha = 0.0f;
		}
		if (this->alpha == 0.0f && this->backAlpha == 0.0f) {
			this->state = STATE_DELETE;
		}
		break;
	case STATE_DELETE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000FCE20
// Status: matching
// The machine of the type 2: also runs the third animation, once.
void CCaption::UpdateLayered() {
	switch ((UINT)this->state) {
	case STATE_SET_UP:
		this->counter = 0;
		this->alpha = 0.0f;
		this->frame3 = 0.0f;
		this->backAlpha = 0.0f;
		this->pulseStep = -1.0f;
		this->frame = 0.0f;
		if (this->kind == eCAPTION_BAR || this->kind == eCAPTION_FINALLAP) {
			this->counter = 0x2D;
			this->state = STATE_WORDS_FADE_IN;
		} else {
			this->state = STATE_BACK_FADES_IN;
		}
	case STATE_BACK_FADES_IN:
		this->backAlpha += 1.0f / 30.0f;
		if (this->backAlpha >= 1.0f) {
			this->backAlpha = 1.0f;
		}
		this->frame += 1.0f;
		this->counter++;
		if (this->counter >= 30) {
			this->backAlpha = 1.0f;
			this->state = STATE_BACK_ALONE;
		}
		break;
	case STATE_BACK_ALONE:
		this->frame += 1.0f;
		if (this->frame > (float)this->animation->frames - 1.0f) {
			this->frame = 0.0f;
		}
		this->counter++;
		if (this->counter >= 45) {
			this->state = STATE_WORDS_FADE_IN;
			this->animation = this->animations[1];
			this->frame = 0.0f;
		}
		break;
	case STATE_WORDS_FADE_IN:
		this->alpha += 0.05f;
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->animation3 != NULL) {
			this->frame3 += 1.0f;
			float last = (float)this->animation3->frames - 1.0f;
			if (this->frame3 > last) {
				this->frame3 = last;
			}
		}
		this->counter++;
		if (this->counter >= 65) {
			this->alpha = 1.0f;
			this->state = STATE_TELL_DONE;
		}
		break;
	case STATE_TELL_DONE:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->done != NULL) {
			*this->done = 1;
		}
		this->state = STATE_STAY;
		break;
	case STATE_STAY:
		if (this->animation != NULL) {
			this->frame += 1.0f;
			if (this->frame > (float)this->animation->frames - 1.0f) {
				this->frame = 0.0f;
			}
		}
		if (this->delay > 0) {
			this->delay--;
			if (this->delay <= 0) {
				this->state = STATE_FADE_OUT;
			}
		}
		break;
	case STATE_FADE_OUT:
		this->alpha -= 0.05f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
		}
		this->backAlpha -= 0.05f;
		if (this->backAlpha <= 0.0f) {
			this->backAlpha = 0.0f;
		}
		if (this->alpha == 0.0f && this->backAlpha == 0.0f) {
			this->state = STATE_DELETE;
		}
		break;
	case STATE_DELETE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000FD190
// Status: matching
// The draw of the types 0 and 1: the model 0x7C fading with the second alpha and the
// model 0x60 with the first, both lit from the front.
void CCaption::DrawSingle() {
	LightSettings light = *g_lightStack.currentPart;
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0xFFFFFF;
	g_lightStack.PushPart();
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
	if (this->backModel != NULL) {
		if (this->backAlpha < 1.0f) {
			this->backModel->SetPartColour((rint(this->backAlpha * 255.0f) << 24) | 0xFFFFFF);
		}
		if (this->drawFlags & DRAW_IN_VIEWPORT) {
			TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
			TranslateCoord(&this->backModel->meshes->placement.position);
			TranslateCoord(&this->backModel->meshes->sphere.centre);
			Scale(this->scale, this->scale, this->scale);
			TranslateNegativeCoord(&this->backModel->meshes->sphere.centre);
			TranslateNegativeCoord(&this->backModel->meshes->placement.position);
		}
		this->backModel->Draw(this->animation, this->frame);
		if (this->backAlpha < 1.0f) {
			this->backModel->SetPartColour(-1);
		}
	}
	if (this->models[0] != NULL && this->alpha > 0.0f) {
		if (this->alpha < 1.0f) {
			this->models[0]->alphaOverride = this->alpha;
		}
		if (this->drawFlags & DRAW_IN_VIEWPORT) {
			TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
			TranslateCoord(&this->models[0]->meshes->placement.position);
			TranslateCoord(&this->models[0]->meshes->sphere.centre);
			Scale(this->scale, this->scale, this->scale);
			TranslateNegativeCoord(&this->models[0]->meshes->sphere.centre);
			TranslateNegativeCoord(&this->models[0]->meshes->placement.position);
		}
		this->models[0]->Draw(0, 0);
		if (this->alpha < 1.0f) {
			this->models[0]->alphaOverride = 1.0f;
		}
	}
	g_lightStack.PopPart();
}

// Address: 0x000FD3E0
// Status: matching
// The draw of the type 2: the models 0x7C, 0x68, 0x60 and 0x64 in this order, each in its
// own matrix; the model 0x60 is also drawn with a push towards the camera (the glow).
void CCaption::DrawLayered() {
	PushMatrix();
	if (this->kind != eCAPTION_DISC) {
		TranslateY(5.0f);
	}
	if (this->backModel != NULL) {
		if (this->backAlpha < 1.0f) {
			this->backModel->SetPartColour((rint(this->backAlpha * 255.0f) << 24) | 0xFFFFFF);
		}
		PushMatrix();
		if (this->drawFlags & DRAW_IN_VIEWPORT) {
			TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
		}
		this->backModel->Draw(this->animation, this->frame);
		PopMatrix();
		if (this->backAlpha < 1.0f) {
			this->backModel->SetPartColour(-1);
		}
	}
	if (this->models[2] != NULL && this->alpha > 0.0f) {
		if (this->state == STATE_FADE_OUT && this->alpha < 1.0f) {
			this->models[2]->alphaOverride = this->alpha;
		}
		PushMatrix();
		if (this->drawFlags & DRAW_IN_VIEWPORT) {
			TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
		}
		this->models[2]->Draw(0, 0);
		PopMatrix();
		if (this->state == STATE_FADE_OUT) {
			this->models[2]->alphaOverride = 1.0f;
		}
	}
	if (this->models[0] != NULL) {
		if (0.0f < this->alpha && this->alpha < 1.0f) {
			if (this->alpha < 1.0f) {
				this->models[0]->alphaOverride = this->alpha;
			}
			PushMatrix();
			TranslateZ(0.1f);
			if (this->drawFlags & DRAW_IN_VIEWPORT) {
				TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
			}
			if (this->kind != eCAPTION_FINALLAP) {
				this->models[0]->Draw(this->animation3, this->frame3);
			} else if (this->state == STATE_WORDS_FADE_IN) {
				float s = (3.0f - (this->alpha + this->alpha)) * this->scale;
				TranslateCoord(&this->models[0]->meshes->placement.position);
				TranslateCoord(&this->models[0]->meshes->sphere.centre);
				Scale(s, s, s);
				TranslateNegativeCoord(&this->models[0]->meshes->sphere.centre);
				TranslateNegativeCoord(&this->models[0]->meshes->placement.position);
				this->models[0]->Draw(0, 0);
			}
			PopMatrix();
			this->models[0]->alphaOverride = 1.0f;
		}
		if (this->alpha > 0.0f) {
			if (this->kind != eCAPTION_FINALLAP) {
				if (this->state == STATE_FADE_OUT && this->alpha < 1.0f) {
					this->models[0]->alphaOverride = this->alpha;
				}
			} else if (this->alpha < 1.0f) {
				this->models[0]->alphaOverride = this->alpha;
			}
			PushMatrix();
			if (this->drawFlags & DRAW_IN_VIEWPORT) {
				TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
				TranslateCoord(&this->models[0]->meshes->placement.position);
				TranslateCoord(&this->models[0]->meshes->sphere.centre);
				Scale(this->scale, this->scale, this->scale);
				TranslateNegativeCoord(&this->models[0]->meshes->sphere.centre);
				TranslateNegativeCoord(&this->models[0]->meshes->placement.position);
			}
			g_pMGameGLInterface->SetDepthBias(-26.0f);
			this->models[0]->Draw(0, 0);
			g_pMGameGLInterface->SetDepthBias(-25.0f);
			PopMatrix();
			if (this->state == STATE_FADE_OUT) {
				this->models[0]->alphaOverride = 1.0f;
			}
		}
	}
	g_pMGameGLInterface->SetDepthBias(-25.5f);
	if (this->models[1] != NULL && this->alpha > 0.0f) {
		if (this->alpha < 1.0f) {
			this->models[1]->SetPartColour((rint(this->alpha * 255.0f) << 24) | 0xFFFFFF);
		} else {
			this->models[1]->SetPartColour(-1);
		}
		PushMatrix();
		if (this->drawFlags & DRAW_IN_VIEWPORT) {
			TranslateCoord(&g_captionDrawOffsets[this->viewportIndex + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4]);
		}
		this->models[1]->Draw(0, 0);
		PopMatrix();
		if (this->alpha < 1.0f) {
			this->models[1]->SetPartColour(-1);
		}
	}
	PopMatrix();
}

// Address: 0x000FD850
// Status: matching
// CCaption::`scalar_deleting_destructor', generated with the vtable.

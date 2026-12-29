/* JSRF Decompilation: JSRF/Menu/CUncoveredPauseMenu.cpp
CUncoveredPauseMenu, a choice of three. CPlayDemo and CDemoCamera, which CUncoveredPauseMenu.hpp declares too,
are in Files/CPlayDemo.cpp.
*/

#include "CUncoveredPauseMenu.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../Mission/CMission.hpp"

// The menu's entries in each language
// Address: 0x0020D254
char * g_uncoveredMenuTextsJa[4] = {
	"\203\212\203g\203\211\203C",
	"\203Q\201[\203\200\202\311\202\340\202\307\202\351",
	"\220\335\222\350\202\360\202\342\202\350\202\310\202\250\202\267",
	"\203^\203C\203g\203\213\202\311\202\340\202\307\202\351"
};

// Address: 0x0020D264
char * g_uncoveredMenuTextsEn[4] = {
	"Retry",
	"Return to Game",
	"Back to Settings",
	"Return to Title"
};

// Address: 0x0020D274
char * g_uncoveredMenuTextsFr[4] = {
	"Retry",
	"Return to Game",
	"Back to Settings",
	"Return to Title"
};

// Address: 0x0020D284
char * g_uncoveredMenuTextsGer[4] = {
	"Retry",
	"Return to Game",
	"Back to Settings",
	"Return to Title"
};

// Address: 0x0020D294
char * g_uncoveredMenuTextsEsp[4] = {
	"Retry",
	"Return to Game",
	"Back to Settings",
	"Return to Title"
};

// Address: 0x0020D2A4
char ** g_uncoveredMenuTexts[5] = {
	g_uncoveredMenuTextsJa,
	g_uncoveredMenuTextsEn,
	g_uncoveredMenuTextsFr,
	g_uncoveredMenuTextsGer,
	g_uncoveredMenuTextsEsp
};

// Address: 0x0007A8B0
// Status: matching
CUncoveredPauseMenu::CUncoveredPauseMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode) : CDrawBase(lpParent, ActID, ActFlag) {
	CMissionOverlay * child;
	g_lpActMan->SetGlobal(eGLOBAL_PAUSEMENUCLOSED, 0);
	g_lpActMan->SetGlobal(eGLOBAL_CHANGECHARACTER, 0);
	g_lpActMan->SetGlobal(eGLOBAL_RESTARTMISSION, 0);
	g_lpActMan->SetGlobal(eGLOBAL_RETURNTOVERSUSMENU, 0);
	g_lpActMan->SetGlobal(eGLOBAL_RETURNTOTITLE, 0);
	child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (child != NULL) {
		child->SetChoicesOpen(1);
	}
	this->mode = mode;
	this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xF0);
	this->sprites[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xF1);
	this->sprites[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xF2);
	this->sprites[3] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xF3);
	this->anims[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x28);
	this->anims[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x29);
	this->anims[2] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2A);
	this->anims[3] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2B);
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	if (this->sprites[0] != NULL) {
		SET_MODEL_FLAG(this->sprites[0], eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprites[0], eMODELFLAG_CULLED, FALSE);
	}
	if (this->sprites[1] != NULL) {
		SET_MODEL_FLAG(this->sprites[1], eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprites[1], eMODELFLAG_CULLED, FALSE);
	}
	if (this->sprites[2] != NULL) {
		SET_MODEL_FLAG(this->sprites[2], eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprites[2], eMODELFLAG_CULLED, FALSE);
	}
	if (this->sprites[3] != NULL) {
		SET_MODEL_FLAG(this->sprites[3], eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprites[3], eMODELFLAG_CULLED, FALSE);
	}
	this->frame = 0.0f;
	for (int i = 0; i < 3; i++) {
		this->highlight[i] = 0xFF;
	}
	this->selection = ENTRY_RESTART;
	this->selectionNext = ENTRY_RESTART;
	this->alpha = 0;
	this->alphaNext = 0;
	this->fade = 0.0f;
	this->angle = 0;
	this->state = STATE_NEW;
}

// Address: 0x00079B50
// Status: matching
CUncoveredPauseMenu::~CUncoveredPauseMenu() {
	CMissionOverlay * child;
	g_lpActMan->setUncoveredPauseNextFrame(FALSE);
	child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	if (child != NULL) {
		child->SetChoicesOpen(0);
	}
	g_lpActMan->SetGlobal(eGLOBAL_PAUSEMENUCLOSED, 1);
}

// Address: 0x00079BE0
// Status: matching
// Draws the children, the four sprites (the last three tinted by their highlight) and the strings of the
// current and the next selection, centred on x = 345.
void CUncoveredPauseMenu::DrawListUncoveredPause(unsigned) {
	D3DRECT viewport = { 0, 0, 640, 480 };
	LightSettings light;
	BOOL blend;
	D3DVECTOR pos;

	g_pMGameGLInterface->SetDepthBias(0);
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
	g_lpActMan->DrawChildren();
	blend = g_alphaBlendEnabled;
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	g_pMGameGLInterface->SetDepthBias(-24.9f);
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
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
	if (this->sprites[0] != NULL) {
		this->sprites[0]->Draw(this->anims[0], this->frame);
	}
	if (this->sprites[1] != NULL) {
		this->sprites[1]->SetPartColour(this->highlight[0] | 0xFFFFFF00);
		this->sprites[1]->Draw(this->anims[1], this->frame);
	}
	if (this->sprites[2] != NULL) {
		this->sprites[2]->SetPartColour(this->highlight[2] | 0xFFFFFF00);
		this->sprites[2]->Draw(this->anims[2], this->frame);
	}
	if (this->sprites[3] != NULL) {
		this->sprites[3]->SetPartColour(this->highlight[1] | 0xFFFFFF00);
		this->sprites[3]->Draw(this->anims[3], this->frame);
	}
	// each string is drawn in both arms: chosen first and drawn behind them, it compiles differently
	if (this->alphaNext != 0) {
		if (this->selectionNext == ENTRY_GO_ON && this->mode == 1) {
			pos.x = 345.0f - TextStringWidth(0.8f, g_uncoveredMenuTexts[g_Language.Get()][3]);
			pos.y = 274.0f;
			pos.z = 1.1f;
			drawTextNow(pos.x, pos.y, pos.z, (this->alphaNext << 24) | 0xFFFFFF, 0.8f, 0.8f, g_uncoveredMenuTexts[g_Language.Get()][3]);
		} else {
			pos.x = 345.0f - TextStringWidth(0.8f, g_uncoveredMenuTexts[g_Language.Get()][this->selectionNext]);
			pos.y = 274.0f;
			pos.z = 1.1f;
			drawTextNow(pos.x, pos.y, pos.z, (this->alphaNext << 24) | 0xFFFFFF, 0.8f, 0.8f, g_uncoveredMenuTexts[g_Language.Get()][this->selectionNext]);
		}
	}
	if (this->selection == ENTRY_GO_ON && this->mode == 1) {
		pos.x = 345.0f - TextStringWidth(0.8f, g_uncoveredMenuTexts[g_Language.Get()][3]);
		pos.y = 274.0f;
		pos.z = 1.1f;
		drawTextNow(pos.x, pos.y, pos.z, (this->alpha << 24) | 0xFFFFFF, 0.8f, 0.8f, g_uncoveredMenuTexts[g_Language.Get()][3]);
	} else {
		pos.x = 345.0f - TextStringWidth(0.8f, g_uncoveredMenuTexts[g_Language.Get()][this->selection]);
		pos.y = 274.0f;
		pos.z = 1.1f;
		drawTextNow(pos.x, pos.y, pos.z, (this->alpha << 24) | 0xFFFFFF, 0.8f, 0.8f, g_uncoveredMenuTexts[g_Language.Get()][this->selection]);
	}
	g_lightStack.PopPart();
	PopMatrix();
	g_pMGameGLInterface->SetDepthBias(0);
	if (g_alphaBlendEnabled != blend) {
		g_alphaBlendEnabled = blend;
		g_pMGameGLInterface->setAlphaBlendEnabled(blend);
	}
}

// Address: 0x00079FB0
// Status: matching
// Looks for a pad of a player in the game that is not connected, shows the reconnect message for it
// and makes it the active one.
BOOL CUncoveredPauseMenu::ShowReconnectMessage() {
	int i;
	for (i = 0; i < 4; i++) {
		if ((int)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i)) > 0 && !g_inputs[i].connected) {
			showReconnectNAndStartAsActiveMessage(i);
			g_activeController = i;
			this->state = STATE_WAITS_FOR_MESSAGE;
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0007A010
// Status: matching
// Takes the selection. The menu then fades out.
void CUncoveredPauseMenu::ConfirmSelection() {
	if (this->state != STATE_READS_INPUT) {
		return;
	}
	if (this->selection == ENTRY_RESTART) {
		g_lpActMan->SetGlobal(eGLOBAL_RESTARTMISSION, 1);
		this->state = STATE_FADES_OUT;
	} else if (this->selection == ENTRY_VERSUS_MENU) {
		g_lpActMan->SetGlobal(eGLOBAL_RETURNTOVERSUSMENU, 1);
		this->state = STATE_FADES_OUT;
	} else if (this->selection == ENTRY_GO_ON) {
		if (this->mode == 1) {
			g_lpActMan->SetGlobal(eGLOBAL_RETURNTOTITLE, 1);
		}
		this->state = STATE_FADES_OUT;
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
}

// Address: 0x0007A080
// Status: matching
// Back (mode 0 only).
void CUncoveredPauseMenu::GoBack() {
	if (this->state == STATE_READS_INPUT && this->mode == 0) {
		this->state = STATE_FADES_OUT;
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
	}
}

// Address: 0x0007A0B0
// Status: matching
// Previous selection (wrapping over three).
void CUncoveredPauseMenu::SelectPrevious() {
	if (this->state == STATE_READS_INPUT) {
		this->selectionNext = this->selection - 1;
		if (this->selectionNext < 0) {
			this->selectionNext = ENTRY_VERSUS_MENU;
		}
		for (int i = 0; i < 3; i++) {
			this->highlight[i] = 0xFF;
		}
		this->angle = 0;
		this->state = STATE_MOVES_SELECTION;
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
	}
}

// Address: 0x0007A110
// Status: matching
// Next selection.
void CUncoveredPauseMenu::SelectNext() {
	if (this->state == STATE_READS_INPUT) {
		this->selectionNext = this->selection + 1;
		if (this->selectionNext > ENTRY_VERSUS_MENU) {
			this->selectionNext = ENTRY_RESTART;
		}
		for (int i = 0; i < 3; i++) {
			this->highlight[i] = 0xFF;
		}
		this->angle = 0;
		this->state = STATE_MOVES_SELECTION;
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
	}
}

// Address: 0x0007A170
// Status: matching
// Input from the active controller (mode 0). Up and down only run their
// repeat timers; left and right change the selection.
void CUncoveredPauseMenu::ReadInput() {
	if (g_activeControllerInput.pressedButtonMask & ePAD_A) {
		this->ConfirmSelection();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_START) {
		this->ConfirmSelection();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_B) {
		this->GoBack();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_BACK) {
		this->GoBack();
		return;
	}

	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		if (++this->timers[eREPEAT_UP].count > this->timers[eREPEAT_UP].delay) {
			this->timers[eREPEAT_UP].count = 0;
			if (--this->timers[eREPEAT_UP].delay < 10) {
				this->timers[eREPEAT_UP].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_UP].count = 0;
		this->timers[eREPEAT_UP].delay = 15;
	}
	if (g_activeControllerInput.lStickY <= -0.5f) {
		if (this->timers[eREPEAT_STICKUP].count == -1) {
			this->timers[eREPEAT_STICKUP].count = 0;
		} else if (++this->timers[eREPEAT_STICKUP].count > this->timers[eREPEAT_STICKUP].delay) {
			this->timers[eREPEAT_STICKUP].count = 0;
			if (--this->timers[eREPEAT_STICKUP].delay < 10) {
				this->timers[eREPEAT_STICKUP].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_STICKUP].count = -1;
		this->timers[eREPEAT_STICKUP].delay = 15;
	}

	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		if (++this->timers[eREPEAT_DOWN].count > this->timers[eREPEAT_DOWN].delay) {
			this->timers[eREPEAT_DOWN].count = 0;
			if (--this->timers[eREPEAT_DOWN].delay < 10) {
				this->timers[eREPEAT_DOWN].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_DOWN].count = 0;
		this->timers[eREPEAT_DOWN].delay = 15;
	}
	if (g_activeControllerInput.lStickY >= 0.5f) {
		if (this->timers[eREPEAT_STICKDOWN].count == -1) {
			this->timers[eREPEAT_STICKDOWN].count = 0;
		} else if (++this->timers[eREPEAT_STICKDOWN].count > this->timers[eREPEAT_STICKDOWN].delay) {
			this->timers[eREPEAT_STICKDOWN].count = 0;
			if (--this->timers[eREPEAT_STICKDOWN].delay < 10) {
				this->timers[eREPEAT_STICKDOWN].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_STICKDOWN].count = -1;
		this->timers[eREPEAT_STICKDOWN].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
		this->SelectPrevious();
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		if (++this->timers[eREPEAT_LEFT].count > this->timers[eREPEAT_LEFT].delay) {
			this->SelectPrevious();
			this->timers[eREPEAT_LEFT].count = 0;
			if (--this->timers[eREPEAT_LEFT].delay < 10) {
				this->timers[eREPEAT_LEFT].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_LEFT].count = 0;
		this->timers[eREPEAT_LEFT].delay = 15;
	}
	if (g_activeControllerInput.lStickX <= -0.5f) {
		if (this->timers[eREPEAT_STICKLEFT].count == -1) {
			this->timers[eREPEAT_STICKLEFT].count = 0;
			this->SelectPrevious();
		} else if (++this->timers[eREPEAT_STICKLEFT].count > this->timers[eREPEAT_STICKLEFT].delay) {
			this->SelectPrevious();
			this->timers[eREPEAT_STICKLEFT].count = 0;
			if (--this->timers[eREPEAT_STICKLEFT].delay < 10) {
				this->timers[eREPEAT_STICKLEFT].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_STICKLEFT].count = -1;
		this->timers[eREPEAT_STICKLEFT].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
		this->SelectNext();
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		if (++this->timers[eREPEAT_RIGHT].count > this->timers[eREPEAT_RIGHT].delay) {
			this->SelectNext();
			this->timers[eREPEAT_RIGHT].count = 0;
			if (--this->timers[eREPEAT_RIGHT].delay < 10) {
				this->timers[eREPEAT_RIGHT].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_RIGHT].count = 0;
		this->timers[eREPEAT_RIGHT].delay = 15;
	}
	if (g_activeControllerInput.lStickX >= 0.5f) {
		if (this->timers[eREPEAT_STICKRIGHT].count == -1) {
			this->timers[eREPEAT_STICKRIGHT].count = 0;
			this->SelectNext();
		} else if (++this->timers[eREPEAT_STICKRIGHT].count > this->timers[eREPEAT_STICKRIGHT].delay) {
			this->SelectNext();
			this->timers[eREPEAT_STICKRIGHT].count = 0;
			if (--this->timers[eREPEAT_STICKRIGHT].delay < 10) {
				this->timers[eREPEAT_STICKRIGHT].delay = 10;
			}
		}
	} else {
		this->timers[eREPEAT_STICKRIGHT].count = -1;
		this->timers[eREPEAT_STICKRIGHT].delay = 15;
	}
}

// Address: 0x0007A4E0
// Status: matching
// Input from every used controller (mode 1), as ReadInput; back is
// written out here, without calling GoBack.
void CUncoveredPauseMenu::ReadAllControllers() {
	int i;
	for (i = 0; i < 4; i++) {
		if ((int)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i)) > 0) {
			Inputs * input = &g_inputs[i];
			if (input->pressedButtonMask & ePAD_A) {
				this->ConfirmSelection();
				return;
			}
			if (input->pressedButtonMask & ePAD_START) {
				this->ConfirmSelection();
				return;
			}
			if (input->pressedButtonMask & ePAD_B) {
				if (this->state == STATE_READS_INPUT && this->mode == 0) {
					this->state = STATE_FADES_OUT;
					playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
				}
				return;
			}
			if (input->pressedButtonMask & ePAD_BACK) {
				if (this->state == STATE_READS_INPUT && this->mode == 0) {
					this->state = STATE_FADES_OUT;
					playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
				}
				return;
			}

			if (input->heldButtonMask & ePAD_UP) {
				if (++this->timers[eREPEAT_UP].count > this->timers[eREPEAT_UP].delay) {
					this->timers[eREPEAT_UP].count = 0;
					if (--this->timers[eREPEAT_UP].delay < 10) {
						this->timers[eREPEAT_UP].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_UP].count = 0;
				this->timers[eREPEAT_UP].delay = 15;
			}
			if (input->lStickY <= -0.5f) {
				if (this->timers[eREPEAT_STICKUP].count == -1) {
					this->timers[eREPEAT_STICKUP].count = 0;
				} else if (++this->timers[eREPEAT_STICKUP].count > this->timers[eREPEAT_STICKUP].delay) {
					this->timers[eREPEAT_STICKUP].count = 0;
					if (--this->timers[eREPEAT_STICKUP].delay < 10) {
						this->timers[eREPEAT_STICKUP].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_STICKUP].count = -1;
				this->timers[eREPEAT_STICKUP].delay = 15;
			}

			if (input->heldButtonMask & ePAD_DOWN) {
				if (++this->timers[eREPEAT_DOWN].count > this->timers[eREPEAT_DOWN].delay) {
					this->timers[eREPEAT_DOWN].count = 0;
					if (--this->timers[eREPEAT_DOWN].delay < 10) {
						this->timers[eREPEAT_DOWN].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_DOWN].count = 0;
				this->timers[eREPEAT_DOWN].delay = 15;
			}
			if (input->lStickY >= 0.5f) {
				if (this->timers[eREPEAT_STICKDOWN].count == -1) {
					this->timers[eREPEAT_STICKDOWN].count = 0;
				} else if (++this->timers[eREPEAT_STICKDOWN].count > this->timers[eREPEAT_STICKDOWN].delay) {
					this->timers[eREPEAT_STICKDOWN].count = 0;
					if (--this->timers[eREPEAT_STICKDOWN].delay < 10) {
						this->timers[eREPEAT_STICKDOWN].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_STICKDOWN].count = -1;
				this->timers[eREPEAT_STICKDOWN].delay = 15;
			}

			if (input->pressedButtonMask & ePAD_LEFT) {
				this->SelectPrevious();
			}
			if (input->heldButtonMask & ePAD_LEFT) {
				if (++this->timers[eREPEAT_LEFT].count > this->timers[eREPEAT_LEFT].delay) {
					this->SelectPrevious();
					this->timers[eREPEAT_LEFT].count = 0;
					if (--this->timers[eREPEAT_LEFT].delay < 10) {
						this->timers[eREPEAT_LEFT].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_LEFT].count = 0;
				this->timers[eREPEAT_LEFT].delay = 15;
			}
			if (input->lStickX <= -0.5f) {
				if (this->timers[eREPEAT_STICKLEFT].count == -1) {
					this->timers[eREPEAT_STICKLEFT].count = 0;
					this->SelectPrevious();
				} else if (++this->timers[eREPEAT_STICKLEFT].count > this->timers[eREPEAT_STICKLEFT].delay) {
					this->SelectPrevious();
					this->timers[eREPEAT_STICKLEFT].count = 0;
					if (--this->timers[eREPEAT_STICKLEFT].delay < 10) {
						this->timers[eREPEAT_STICKLEFT].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_STICKLEFT].count = -1;
				this->timers[eREPEAT_STICKLEFT].delay = 15;
			}

			if (input->pressedButtonMask & ePAD_RIGHT) {
				this->SelectNext();
			}
			if (input->heldButtonMask & ePAD_RIGHT) {
				if (++this->timers[eREPEAT_RIGHT].count > this->timers[eREPEAT_RIGHT].delay) {
					this->SelectNext();
					this->timers[eREPEAT_RIGHT].count = 0;
					if (--this->timers[eREPEAT_RIGHT].delay < 10) {
						this->timers[eREPEAT_RIGHT].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_RIGHT].count = 0;
				this->timers[eREPEAT_RIGHT].delay = 15;
			}
			if (input->lStickX >= 0.5f) {
				if (this->timers[eREPEAT_STICKRIGHT].count == -1) {
					this->timers[eREPEAT_STICKRIGHT].count = 0;
					this->SelectNext();
				} else if (++this->timers[eREPEAT_STICKRIGHT].count > this->timers[eREPEAT_STICKRIGHT].delay) {
					this->SelectNext();
					this->timers[eREPEAT_STICKRIGHT].count = 0;
					if (--this->timers[eREPEAT_STICKRIGHT].delay < 10) {
						this->timers[eREPEAT_STICKRIGHT].delay = 10;
					}
				}
			} else {
				this->timers[eREPEAT_STICKRIGHT].count = -1;
				this->timers[eREPEAT_STICKRIGHT].delay = 15;
			}
		}
	}
}

// Address: 0x0007AB20
// Status: matching
// CUncoveredPauseMenu::`scalar_deleting_destructor', generated here with the
// vtable by the constructor.

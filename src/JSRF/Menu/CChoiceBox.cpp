/* JSRF Decompilation: JSRF/Menu/CChoiceBox.cpp
CChoiceBox, a box with two choices.
*/

#include <string.h>
#include "CChoiceBox.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../Mission/CMission.hpp"
#include "../Player/PlayerHelpers.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Address: 0x000F98B0
// Status: matching
// The box answers through two integers of its creator: done is set once a choice is made, choice holds the
// choice. Without a message it asks which is chosen.
CChoiceBox::CChoiceBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int * answer, int * choice, UINT unusedArgument, char * message, int inGarage)
	: CActBase(lpParent, ActID, ActFlag) {
	this->done = answer;
	this->choice = choice;
	this->unusedArgument = unusedArgument;
	this->firstChoice = NULL;
	this->secondChoice = NULL;
	this->frame = NULL;
	this->message = NULL;
	if (message != NULL) {
		this->message = new char[strlen(message) + 1];
		strcpy(this->message, message);
	} else {
		this->message = new char[strlen(whichIsChosen[g_Language.Get()]) + 1];
		strcpy(this->message, whichIsChosen[g_Language.Get()]);
	}
	this->alpha = 0.0f;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->state = STATE_NEW;
	this->unused_0x80 = 0;
	*this->done = 0;
	*this->choice = CHOICE_NO;
	for (int i = 0; i < 10; i++) {
		this->repeats[i].count = 0;
		this->repeats[i].delay = 0xF;
	}
	this->repeats[eREPEAT_STICKUP].count = -1;
	this->repeats[eREPEAT_STICKDOWN].count = -1;
	this->repeats[eREPEAT_STICKRIGHT].count = -1;
	this->repeats[eREPEAT_STICKLEFT].count = -1;
	if (inGarage == 0) {
		this->firstChoice = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x48);
		this->secondChoice = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x49);
		this->frame = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x4A);
	} else {
		this->firstChoice = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 8);
		this->secondChoice = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 9);
		this->frame = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 7);
	}
}

// Address: 0x000FA440
// Status: matching
// CChoiceBox::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000FA460
// Status: matching
// Asks at once, and again once the reconnect message is gone: runs ShowMissingPad, then
// the input handler for one pad or for all four. The alpha rises by 1/60 per frame and is cleared
// when it reaches 0.5 or when the choice changed.
void CChoiceBox::Exec0Default() {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	int before = *this->choice;
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_ASKS;
		break;
	case STATE_ASKS:
		if (!this->ShowMissingPad() && mission != NULL) {
			if (((CMission *)mission)->bin->multipleControllers == 0) {
				this->ReadChoiceInput();
			} else {
				this->ReadChoiceAnyPad();
			}
		}
		break;
	case STATE_PAD_MISSING:
		if (IsMessageBoxAbsent()) {
			this->state = STATE_ASKS;
		}
		break;
	}
	this->alpha += (1.0f / 60.0f);
	if (this->alpha >= 0.5f) {
		this->alpha = 0.0f;
	}
	if (before != *this->choice) {
		this->alpha = 0.0f;
	}
}

// Address: 0x000F9A80
// Status: matching
// Frees the copy of the message.
CChoiceBox::~CChoiceBox() {
	if (this->message != NULL) {
		delete[] this->message;
	}
}

// Address: 0x000F9AE0
// Status: matching
// Pass 0 and 8 draw the two choices (the lit one at full colour, the other
// faded by alpha) in a frame, with the message above; pass 7 sorts the box in front.
void CChoiceBox::DrawListDefault(unsigned phase) {
	int a;
	int * choice;
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		a = rint(this->alpha * 255.0f);
		g_pMGameGLInterface->SetDepthBias(-27.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		if (this->firstChoice != NULL) {
			if (*this->choice == CHOICE_YES) {
				this->firstChoice->SetPartColour(((a | 0xFFFFFF00) << 8) | a);
			}
			this->firstChoice->Draw(0, 0);
			choice = this->choice;
			if (*choice == CHOICE_YES) {
				this->firstChoice->SetPartColour(0xFFFFFFFF);
			}
		}
		if (this->secondChoice != NULL) {
			if (*this->choice == CHOICE_NO) {
				this->secondChoice->SetPartColour(((a | 0xFFFFFF00) << 8) | a);
			}
			this->secondChoice->Draw(0, 0);
			if (*this->choice == CHOICE_NO) {
				this->secondChoice->SetPartColour(0xFFFFFFFF);
			}
		}
		if (this->frame != NULL) {
			this->frame->Draw(0, 0);
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (this->message != NULL) {
			float width = TextStringWidth(1.0f, this->message);
			// The parentheses and the temporaries are needed for code generation (the argument order of drawText).
			float x = 320.0f - (width * 0.5f);
			drawText(x, 210.0f, 1.1f, 0xFF000000, 1.0f, 1.0f, this->message);
		}
		break;
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x000F9C40
// Status: matching
// Input of the box for any pad: the same as ReadChoiceInput over g_inputs[0-3] (a button counts if any pad
// has it).
void CChoiceBox::ReadChoiceAnyPad() {
	if (!(g_inputs[0].pressedButtonMask & (ePAD_A | ePAD_START) || g_inputs[1].pressedButtonMask & (ePAD_A | ePAD_START)
	    || g_inputs[2].pressedButtonMask & (ePAD_A | ePAD_START) || g_inputs[3].pressedButtonMask & (ePAD_A | ePAD_START))) {
		if (!(g_inputs[0].pressedButtonMask & (ePAD_B | ePAD_BACK) || g_inputs[1].pressedButtonMask & (ePAD_B | ePAD_BACK)
		    || g_inputs[2].pressedButtonMask & (ePAD_B | ePAD_BACK) || g_inputs[3].pressedButtonMask & (ePAD_B | ePAD_BACK))) {
			if (g_inputs[0].pressedButtonMask & ePAD_LEFT || g_inputs[1].pressedButtonMask & ePAD_LEFT
			    || g_inputs[2].pressedButtonMask & ePAD_LEFT || g_inputs[3].pressedButtonMask & ePAD_LEFT) {
				(*this->choice)--;
				if (*this->choice < 0) {
					*this->choice = CHOICE_NO;
				}
				playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
			}
			BOOL leftHeld = g_inputs[0].heldButtonMask & ePAD_LEFT || g_inputs[1].heldButtonMask & ePAD_LEFT
			    || g_inputs[2].heldButtonMask & ePAD_LEFT || g_inputs[3].heldButtonMask & ePAD_LEFT;
			if (leftHeld) {
				this->repeats[eREPEAT_LEFT].count++;
				if (this->repeats[eREPEAT_LEFT].count > this->repeats[eREPEAT_LEFT].delay) {
					(*this->choice)--;
					if (*this->choice < 0) {
						*this->choice = CHOICE_NO;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_LEFT].count = 0;
					this->repeats[eREPEAT_LEFT].delay--;
					if (this->repeats[eREPEAT_LEFT].delay < 10) {
						this->repeats[eREPEAT_LEFT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_LEFT].count = 0;
				this->repeats[eREPEAT_LEFT].delay = 15;
			}
			if (g_inputs[0].lStickX <= -0.5f || g_inputs[1].lStickX <= -0.5f || g_inputs[2].lStickX <= -0.5f || g_inputs[3].lStickX <= -0.5f) {
				if (this->repeats[eREPEAT_STICKLEFT].count == -1) {
					this->repeats[eREPEAT_STICKLEFT].count = 0;
					(*this->choice)--;
					if (*this->choice < 0) {
						*this->choice = CHOICE_NO;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
				} else {
					this->repeats[eREPEAT_STICKLEFT].count++;
					if (this->repeats[eREPEAT_STICKLEFT].count > this->repeats[eREPEAT_STICKLEFT].delay) {
						(*this->choice)--;
						if (*this->choice < 0) {
							*this->choice = CHOICE_NO;
						}
						playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
						this->repeats[eREPEAT_STICKLEFT].count = 0;
						this->repeats[eREPEAT_STICKLEFT].delay--;
						if (this->repeats[eREPEAT_STICKLEFT].delay < 10) {
							this->repeats[eREPEAT_STICKLEFT].delay = 10;
						}
					}
				}
			} else {
				this->repeats[eREPEAT_STICKLEFT].count = -1;
				this->repeats[eREPEAT_STICKLEFT].delay = 15;
			}
			if (g_inputs[0].pressedButtonMask & ePAD_RIGHT || g_inputs[1].pressedButtonMask & ePAD_RIGHT
			    || g_inputs[2].pressedButtonMask & ePAD_RIGHT || g_inputs[3].pressedButtonMask & ePAD_RIGHT) {
				(*this->choice)++;
				if (*this->choice >= 2) {
					*this->choice = CHOICE_YES;
				}
				playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
			}
			BOOL rightHeld = g_inputs[0].heldButtonMask & ePAD_RIGHT || g_inputs[1].heldButtonMask & ePAD_RIGHT
			    || g_inputs[2].heldButtonMask & ePAD_RIGHT || g_inputs[3].heldButtonMask & ePAD_RIGHT;
			if (rightHeld) {
				this->repeats[eREPEAT_RIGHT].count++;
				if (this->repeats[eREPEAT_RIGHT].count > this->repeats[eREPEAT_RIGHT].delay) {
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_RIGHT].count = 0;
					this->repeats[eREPEAT_RIGHT].delay--;
					if (this->repeats[eREPEAT_RIGHT].delay < 10) {
						this->repeats[eREPEAT_RIGHT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_RIGHT].count = 0;
				this->repeats[eREPEAT_RIGHT].delay = 15;
			}
			if (g_inputs[0].lStickX >= 0.5f || g_inputs[1].lStickX >= 0.5f || g_inputs[2].lStickX >= 0.5f || g_inputs[3].lStickX >= 0.5f) {
				if (this->repeats[eREPEAT_STICKRIGHT].count == -1) {
					this->repeats[eREPEAT_STICKRIGHT].count = 0;
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					return;
				}
				this->repeats[eREPEAT_STICKRIGHT].count++;
				if (this->repeats[eREPEAT_STICKRIGHT].count > this->repeats[eREPEAT_STICKRIGHT].delay) {
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_STICKRIGHT].count = 0;
					this->repeats[eREPEAT_STICKRIGHT].delay--;
					if (this->repeats[eREPEAT_STICKRIGHT].delay < 10) {
						this->repeats[eREPEAT_STICKRIGHT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_STICKRIGHT].count = -1;
				this->repeats[eREPEAT_STICKRIGHT].delay = 15;
			}
		} else {
			*this->choice = CHOICE_NO;
			*this->done = 1;
			SetDelete(this);
			SetDeleteChild(this->m_lpChild);
			playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		}
	} else {
		*this->done = 1;
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		playSound(eSFXFILE_SYS, eSYSSOUND_SET, NULL);
	}
}

// Address: 0x000FA070
// Status: matching
// Input of the box for the active controller (the same as ReadChoiceAnyPad over the four pads, which
// the mission action chooses when it flags a multi-pad session).
void CChoiceBox::ReadChoiceInput() {
	if (!(g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
		if (!(g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
			if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
				(*this->choice)--;
				if (*this->choice < 0) {
					*this->choice = CHOICE_NO;
				}
				playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
			}
			if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
				this->repeats[eREPEAT_LEFT].count++;
				if (this->repeats[eREPEAT_LEFT].count > this->repeats[eREPEAT_LEFT].delay) {
					(*this->choice)--;
					if (*this->choice < 0) {
						*this->choice = CHOICE_NO;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_LEFT].count = 0;
					this->repeats[eREPEAT_LEFT].delay--;
					if (this->repeats[eREPEAT_LEFT].delay < 10) {
						this->repeats[eREPEAT_LEFT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_LEFT].count = 0;
				this->repeats[eREPEAT_LEFT].delay = 15;
			}
			if (g_activeControllerInput.lStickX <= -0.5f) {
				if (this->repeats[eREPEAT_STICKLEFT].count == -1) {
					this->repeats[eREPEAT_STICKLEFT].count = 0;
					(*this->choice)--;
					if (*this->choice < 0) {
						*this->choice = CHOICE_NO;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
				} else {
					this->repeats[eREPEAT_STICKLEFT].count++;
					if (this->repeats[eREPEAT_STICKLEFT].count > this->repeats[eREPEAT_STICKLEFT].delay) {
						(*this->choice)--;
						if (*this->choice < 0) {
							*this->choice = CHOICE_NO;
						}
						playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
						this->repeats[eREPEAT_STICKLEFT].count = 0;
						this->repeats[eREPEAT_STICKLEFT].delay--;
						if (this->repeats[eREPEAT_STICKLEFT].delay < 10) {
							this->repeats[eREPEAT_STICKLEFT].delay = 10;
						}
					}
				}
			} else {
				this->repeats[eREPEAT_STICKLEFT].count = -1;
				this->repeats[eREPEAT_STICKLEFT].delay = 15;
			}
			if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
				(*this->choice)++;
				if (*this->choice >= 2) {
					*this->choice = CHOICE_YES;
				}
				playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
			}
			if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
				this->repeats[eREPEAT_RIGHT].count++;
				if (this->repeats[eREPEAT_RIGHT].count > this->repeats[eREPEAT_RIGHT].delay) {
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_RIGHT].count = 0;
					this->repeats[eREPEAT_RIGHT].delay--;
					if (this->repeats[eREPEAT_RIGHT].delay < 10) {
						this->repeats[eREPEAT_RIGHT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_RIGHT].count = 0;
				this->repeats[eREPEAT_RIGHT].delay = 15;
			}
			if (g_activeControllerInput.lStickX >= 0.5f) {
				if (this->repeats[eREPEAT_STICKRIGHT].count == -1) {
					this->repeats[eREPEAT_STICKRIGHT].count = 0;
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					return;
				}
				this->repeats[eREPEAT_STICKRIGHT].count++;
				if (this->repeats[eREPEAT_STICKRIGHT].count > this->repeats[eREPEAT_STICKRIGHT].delay) {
					(*this->choice)++;
					if (*this->choice >= 2) {
						*this->choice = CHOICE_YES;
					}
					playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
					this->repeats[eREPEAT_STICKRIGHT].count = 0;
					this->repeats[eREPEAT_STICKRIGHT].delay--;
					if (this->repeats[eREPEAT_STICKRIGHT].delay < 10) {
						this->repeats[eREPEAT_STICKRIGHT].delay = 10;
					}
				}
			} else {
				this->repeats[eREPEAT_STICKRIGHT].count = -1;
				this->repeats[eREPEAT_STICKRIGHT].delay = 15;
			}
		} else {
			*this->choice = CHOICE_NO;
			*this->done = 1;
			SetDelete(this);
			SetDeleteChild(this->m_lpChild);
			playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		}
	} else {
		*this->done = 1;
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		playSound(eSFXFILE_SYS, eSYSSOUND_SET, NULL);
	}
}

// Address: 0x000FA390
// Status: matching
// Looks for a pad that is needed but not connected: the active one, or in a mission for several pads that of
// any player in the game. Shows the reconnect message.
BOOL CChoiceBox::ShowMissingPad() {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	if (mission != NULL) {
		if (((CMission *)mission)->bin->multipleControllers == 0) {
			if (g_inputs[g_activeController].connected == 0) {
				showReconnectNMessage(g_activeController);
				this->state = STATE_PAD_MISSING;
				return TRUE;
			}
		} else {
			for (int n = 0; n < 4; n++) {
				if ((int)g_lpActMan->GetGlobal((eGLOBAL)(n + eGLOBAL_VERSUSNUMBER_PAD1)) > 0 && g_inputs[n].connected == 0) {
					showReconnectNMessage(n);
					this->state = STATE_PAD_MISSING;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

// Address: 0x0021D5B8
char * whichIsChosen[5] = {
	"\202\307\202\244\202\267\202\351\201H",
	"Which is chosen?",
	"Which is chosen?(Fr)",
	"Which is chosen?(Ger)",
	"Which is chosen?(Esp)"
};

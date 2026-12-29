/* JSRF Decompilation: JSRF/Input/VersusModeSelectInput.cpp
The input of CVersusModeSelect, by step, its states and the order of its drawing.
*/

#include "PadHost.hpp"
#include "../Menu/VersusModeSelect.hpp"
#include "../Event/CFadeManager.hpp"

// The buttons of the four pads as one; each test makes them anew, as from a variable it compiles differently
#define MERGED_PAD_BUTTONS(buttons) ((buttons) | ((buttons) >> 8) | ((buttons) >> 16) | ((buttons) >> 24))

// PlayMenuSound written out, for the places where the original does not call it
#define PLAY_MENU_SOUND(id) \
	do { \
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER); \
		if (sound != NULL) { \
			sound->PlaySound(eSFXFILE_SYS, (id), NULL); \
		} \
	} while (0)

// Address: 0x00139B50
// Status: matching
// The kind of game: cancel leaves the page, left and right change the kind, confirm goes on to the game.
void CVersusModeSelect::ReadKindInput() {

	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->state = STATE_CANCELLED;
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
		if (sound != NULL) {
			sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		}
	} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_LEFT) == 0 && (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_RIGHT) == 0) {
		if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CONFIRM) != 0) {
			this->step = STEP_GAME;
			this->PlayMenuSound(eSYSSOUND_OK);
		}
	} else {
		this->kind = (this->kind == eVERSUSKIND_BATTLE);
		for (int i = 1; i < 5; i++) {
			this->picks[i] = 0;
		}
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
		if (sound != NULL) {
			sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
		}
	}
}

// Address: 0x00139C00
// Status: matching
// The game: confirm goes on to the stages, to the first from the last choice on that stageMask allows.
void CVersusModeSelect::ReadGameInput() {
	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->step = STEP_KIND;
		PLAY_MENU_SOUND(eSYSSOUND_BACK);
	} else {
		if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_LEFT) != 0) {
			if (this->game == eVERSUSGAME_CITYRUSH) {
				this->game = eVERSUSGAME_TAGGERSTAG;
			} else {
				this->game--;
			}
		} else if (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_RIGHT) {
			if (this->game == eVERSUSGAME_TAGGERSTAG) {
				this->game = eVERSUSGAME_CITYRUSH;
			} else {
				this->game++;
			}
		} else {
			if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CONFIRM) != 0) {
				this->step = STEP_STAGE;
				while ((this->stageMask & (1 << this->stage)) == 0) {
					this->stage++;
					if (this->stage > eVERSUSSTAGE_HIGHWAYZERO) {
						this->stage = eVERSUSSTAGE_SHOWAPARK;
					}
				}
				this->PlayMenuSound(eSYSSOUND_OK);
			}
			return;
		}
		PLAY_MENU_SOUND(eSYSSOUND_CURSOR);
	}
}

// Address: 0x00139CF0
// Status: matching
// The stage, one that stageMask allows: left and right go through the three parks or the other six, up and
// down change between the parks and the three stages after them. After confirm the players join; practice of
// a game for one starts at once with the pad that confirmed.
void CVersusModeSelect::ReadStageInput() {

	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->step = STEP_GAME;
		PLAY_MENU_SOUND(eSYSSOUND_BACK);
	} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_UP) == 0 && (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_DOWN) == 0) {
		if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_LEFT) != 0) {
			if (this->stage > eVERSUSSTAGE_SHOWAPARK) {
				if (this->stage == eVERSUSSTAGE_EXPOSTADIUM) {
					this->stage = eVERSUSSTAGE_HIGHWAYZERO;
				} else {
					this->stage--;
				}
			} else {
				this->stage = eVERSUSSTAGE_TSUZURAPARK;
			}
			while ((this->stageMask & (1 << this->stage)) == 0) {
				this->stage--;
				if (this->stage == -1) {
					this->stage = eVERSUSSTAGE_HIGHWAYZERO;
				}
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		} else if (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_RIGHT) {
			if (this->stage < eVERSUSSTAGE_HIGHWAYZERO) {
				if (this->stage == eVERSUSSTAGE_TSUZURAPARK) {
					this->stage = eVERSUSSTAGE_SHOWAPARK;
				} else {
					this->stage++;
				}
			} else {
				this->stage = eVERSUSSTAGE_EXPOSTADIUM;
			}
			while ((this->stageMask & (1 << this->stage)) == 0) {
				this->stage++;
				if (this->stage > eVERSUSSTAGE_HIGHWAYZERO) {
					this->stage = eVERSUSSTAGE_EXPOSTADIUM;
				}
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CONFIRM) != 0) {
			for (int j = 0; j < 4; j++) { this->players[j] = 0; }
			if (this->kind == eVERSUSKIND_BATTLE || this->game == eVERSUSGAME_BALLHOG) {
				this->playerCount = 0;
				this->step = STEP_PLAYERS;
				this->PlayMenuSound(eSYSSOUND_OK);
			} else {
				int player = 0;
				this->state = STATE_PICKED;
				this->playerCount = 1;
				UINT shift = 0;
				do {
					if ((this->buttons >> shift) & eMENUBUTTON_CONFIRM) {
						this->players[player] = 1;
						break;
					}
					shift += 8;
					player++;
				} while (shift < 0x20);
				PLAY_MENU_SOUND(eSYSSOUND_SET);
			}
		}
	} else {
		if (this->stage < eVERSUSSTAGE_EXPOSTADIUM && (this->stageMask & (1 << (this->stage + 3)))) {
			this->stage = this->stage + 3;
		} else if (this->stage > eVERSUSSTAGE_TSUZURAPARK && this->stage < eVERSUSSTAGE_CHUOSTREET && (this->stageMask & (1 << (this->stage - 3)))) {
			this->stage = this->stage - 3;
		}
		PLAY_MENU_SOUND(eSYSSOUND_CURSOR);
	}
}

// Address: 0x00139F40
// Status: matching
// The players join with confirm and leave with cancel or without their pad; cancel of one who has not joined
// goes back to the stages. As soon as enough have joined the teams can be picked too.
void CVersusModeSelect::ReadJoinInput() {
	int index;
	UINT shift;
	for (index = 0, shift = 0; shift < 0x20; index++, shift += 8) {
		if (this->players[index] != 0 && this->pads[index] == 0) {
			this->players[index] = 0; // a defect: firstPlayer and secondPlayer keep the player
			this->playerCount--;
			if ((this->kind == eVERSUSKIND_BATTLE && this->playerCount < 2) ||
				(this->kind == eVERSUSKIND_PRACTICE && this->game == eVERSUSGAME_BALLHOG && this->playerCount < 1)) {
				this->step = STEP_PLAYERS;
			}
			PLAY_MENU_SOUND(eSYSSOUND_BACK);
		} else if ((this->buttons >> shift) & eMENUBUTTON_CANCEL) {
			if (this->players[index] == 0) {
				this->step = STEP_STAGE;
				for (int j = 0; j < 4; j++) { this->players[j] = 0; }
				this->firstPlayer = -1;
				this->secondPlayer = -1;
				this->playerCount = 0;
				this->teams = 0;
				PLAY_MENU_SOUND(eSYSSOUND_BACK);
				return;
			}
			this->players[index] = 0;
			this->playerCount--;
			if ((this->kind == eVERSUSKIND_BATTLE && this->playerCount < 2) ||
				(this->kind == eVERSUSKIND_PRACTICE && this->game == eVERSUSGAME_BALLHOG && this->playerCount < 1)) {
				this->step = STEP_PLAYERS;
			}
			if (this->firstPlayer == index) {
				this->firstPlayer = this->secondPlayer;
			}
			this->secondPlayer = -1;
			PLAY_MENU_SOUND(eSYSSOUND_BACK);
		} else if (((this->buttons >> shift) & eMENUBUTTON_CONFIRM) && this->players[index] == 0) {
			if (this->kind != eVERSUSKIND_BATTLE || this->stage >= eVERSUSSTAGE_CHUOSTREET) { // for two players at most
				if (this->playerCount == 2) {
					PLAY_MENU_SOUND(eSYSSOUND_FAIL);
					continue;
				}
				if (this->firstPlayer == -1) {
					this->firstPlayer = index;
				} else {
					this->secondPlayer = index;
				}
			}
			this->players[index] = 1;
			this->playerCount++;
			if ((this->kind == eVERSUSKIND_BATTLE && this->playerCount >= 2) ||
				(this->kind == eVERSUSKIND_PRACTICE && this->game == eVERSUSGAME_BALLHOG)) {
				this->step = STEP_TEAMS;
			}
			PLAY_MENU_SOUND(eSYSSOUND_SUCCESS);
		}
	}
}

// Address: 0x0013A140
// Status: matching
// The teams: left and right change them in a battle, confirm of a player who has joined
// ends the page. Returns 1 then.
int CVersusModeSelect::ReadTeamsInput() {
	g_lpActMan->GetAction(eACTID_VERSUSMENU); // for nothing
	UINT type = this->kind;
	UINT limit = 0;
	if (type == eVERSUSKIND_BATTLE && this->playerCount > 2) {
		limit = 3;
	}
	if (this->game == eVERSUSGAME_CITYRUSH) {
		limit = 0;
	}
	if (this->teams > limit) {
		this->teams = limit;
	}
	if (type == eVERSUSKIND_PRACTICE) {
		this->teams = this->playerCount - 1;
	}
	UINT shift = 0;
	DWORD * player = this->players;
	do {
		if (*player != 0) {
			if (type == eVERSUSKIND_BATTLE) {
				UINT held = this->buttons >> shift;
				if (held & eMENUBUTTON_LEFT) {
					if (this->teams == 0) {
						this->teams = limit;
					} else {
						this->teams--;
					}
					goto moved;
				}
				if (held & eMENUBUTTON_RIGHT) {
					if (this->teams == limit) {
						this->teams = 0;
					} else {
						this->teams++;
					}
					goto moved;
				}
			}
			if ((this->buttons >> shift) & eMENUBUTTON_CONFIRM) {
				this->state = STATE_PICKED;
				CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
				if (sound != NULL) {
					sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_SET, NULL);
				}
				return 1;
			}
		}
		shift += 8;
		player++;
	} while (shift < 0x20);
	return 0;
moved:
	{
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
		if (sound != NULL) {
			sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
		}
	}
	return 0;
}

// Address: 0x0013A240
// Status: matching
// Draws the page while the versus menu shows it, from the back to the front.
void CVersusModeSelect::DrawListDefault(unsigned drawPass) {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (menu->ShownPage() == eVERSUSPAGE_GAME && this->created != 0) {
		g_pMGameGLInterface->setClearColour(0);
		g_pMGameGLInterface->clear(-1);
		this->SetButtonLooks();
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			this->DrawButtonHighlights(90.0f);
			this->DrawTeamSlots(80.0f);
			this->DrawBackdrop(70.0f);
			this->DrawPlayerNumbers(60.0f);
			this->DrawButtonShades(50.0f);
			this->DrawStagePicture(40.0f);
			this->DrawLabels(30.0f);
			this->DrawPanelShades(20.0f);
			this->DrawPadNotice(10.0f);
			this->DrawMotionSprite(5.0f);
			g_pMGameGLInterface->EndScene();
		}
	}
}

// Address: 0x0013A340
// Status: matching
// The page by its state; STATE_PICK reads the pads for the current step.
void CVersusModeSelect::Exec0Default() {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	switch (this->state) {
	case STATE_START:
		this->MakeQuads();
		this->state = STATE_FADE_IN;
		SetFadeStartColour(0xFF000000);
		SetFadeEndColour(0, 0.05f);
		return;
	case STATE_FADE_IN:
		if (IsFadeOver() != 0) {
			SetFadeEndColour(0, (1.0f / 60.0f));
			this->state = STATE_PICK;
		}
		break;
	case STATE_FADE_OUT:
		if (IsFadeOver() != 0) {
			menu->RequestPage(eVERSUSPAGE_LEAVE);
			this->ReleaseQuads();
			return;
		}
		break;
	case STATE_PICKED:
		this->state = STATE_OTHER_PAGE;
		menu->RequestPage(eVERSUSPAGE_CHARACTERS);
		this->SetGameGlobals();
		this->ReleaseQuads();
		return;
	case STATE_CANCELLED:
		SetFadeEndColour(0xFF000000, 0.05f);
		this->state = STATE_FADE_OUT;
		return;
	case STATE_OTHER_PAGE:
		if (menu->ShownPage() == eVERSUSPAGE_GAME) {
			this->state = STATE_BACK;
			return;
		}
		break;
	case STATE_BACK:
		this->MakeQuads();
		this->state = STATE_PICK;
		return;
	case STATE_NO_PAD:
		this->StepPulse();
		if (this->ReadPads() == 0) {
			switch (this->padWaitKind) {
			case 1: // never comes up: ReadPads sets only 0
				if (this->kind == eVERSUSKIND_BATTLE) {
					if (this->playerCount + 2 <= this->padCount) {
						this->state = STATE_PICK;
						return;
					}
				} else if (this->padCount != 0) {
					this->state = STATE_PICK;
					return;
				}
				break;
			case 0:
				if (this->padCount > 0) {
					this->state = STATE_PICK;
					return;
				}
				break;
			}
		}
		break;
	case STATE_PICK:
		this->StepPulse();
		if (this->ReadPads() != 0) {
			return;
		}
		this->MergePadButtons();
		switch (this->step) {
		case STEP_KIND:
			this->ReadKindInput();
			break;
		case STEP_GAME:
			this->ReadGameInput();
			break;
		case STEP_STAGE:
			this->ReadStageInput();
			break;
		case STEP_TEAMS:
			if (this->ReadTeamsInput() == 1) {
				break;
			}
			// falls through: the players can still join and leave
		case STEP_PLAYERS:
			this->ReadJoinInput();
			break;
		}
		break;
	}
}

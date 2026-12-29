/* JSRF Decompilation: JSRF/Input/VersusModeSelectInput.cpp
Object 0x00139B50-0x0013A52B: the other members of the action CVersusModeSelect (declared in
VersusModeSelect.hpp): the four handlers of the steps 0 to 3, which Exec0Default jumps to (at 0x00139B50,
0x00139C00, 0x00139CF0 and 0x00139F40), the handler of step 4, DrawListDefault
(slot 3) and Exec0Default (slot 1), then the jump tables of the latter.
*/

#include "PadHost.hpp"
#include "../Menu/VersusModeSelect.hpp"
#include "../Event/CFadeManager.hpp"

// Merge each pad byte at each test: caching a partial merge changes VC7 register allocation.
#define MERGED_PAD_BUTTONS(buttons) ((buttons) | ((buttons) >> 8) | ((buttons) >> 16) | ((buttons) >> 24))

// Plays sound `id` of kind 8 on the sound manager, if there is one (written out at each place in the original)
#define PLAY_MENU_SOUND(id) \
	do { \
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER); \
		if (sound != NULL) { \
			sound->PlaySound(8, (id), NULL); \
		} \
	} while (0)

// Address: 0x00139B50
// Status: matching
// Step 0 (the kind of game): a button of the cancel kind (0xA) goes back to state 3 (the page closes), the
// d-pad (0x40 or 0x80) switches the kind, a button of the pick kind (0x5) moves on to step 1. The
// buttons of the four pads are merged first.
void CVersusModeSelect::ReadKindInput() {

	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->state = STATE_CANCELLED;
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
		if (sound != NULL) {
			sound->PlaySound(8, 2, NULL);
		}
	} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_LEFT) == 0 && (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_RIGHT) == 0) {
		if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CONFIRM) != 0) {
			this->step = STEP_GAME;
			this->PlayMenuSound(0);
		}
	} else {
		this->kind = (this->kind == eVERSUSKIND_BATTLE);
		for (int i = 1; i < 5; i++) {
			this->picks[i] = 0;
		}
		CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
		if (sound != NULL) {
			sound->PlaySound(8, 3, NULL);
		}
	}
}

// Address: 0x00139C00
// Status: matching
// Step 1 (the second row): a button of the cancel kind goes back to step 0, the d-pad moves the game
// (0 to 4, wrapping), a button of the pick kind moves on to step 2 and finds the first entry of
// the third row that gameStageMasks allows (the mask 0x60), starting at the one that was selected.
void CVersusModeSelect::ReadGameInput() {
	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->step = STEP_KIND;
		PLAY_MENU_SOUND(2);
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
					if (this->stage > 8) {
						this->stage = 0;
					}
				}
				this->PlayMenuSound(0);
			}
			return;
		}
		PLAY_MENU_SOUND(3);
	}
}

// Address: 0x00139CF0
// Status: matching
// Step 2 (the third row, the stage list): a cancel button goes back to step 1; the buttons 0x10 and 0x20
// jump between the two halves of the list; left and right move through the entries the mask allows (wrapping
// inside 0-2 and 3-8); a pick button joins the first player (or moves on to step 3 for a single player
// game).
void CVersusModeSelect::ReadStageInput() {

	UINT pressed = this->buttons;
	if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CANCEL) != 0) {
		this->step = STEP_GAME;
		PLAY_MENU_SOUND(2);
	} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_UP) == 0 && (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_DOWN) == 0) {
		if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_LEFT) != 0) {
			if (this->stage > 0) {
				if (this->stage == 3) {
					this->stage = 8;
				} else {
					this->stage--;
				}
			} else {
				this->stage = 2;
			}
			while ((this->stageMask & (1 << this->stage)) == 0) {
				this->stage--;
				if (this->stage == -1) {
					this->stage = 8;
				}
			}
			this->PlayMenuSound(3);
		} else if (MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_RIGHT) {
			if (this->stage < 8) {
				if (this->stage == 2) {
					this->stage = 0;
				} else {
					this->stage++;
				}
			} else {
				this->stage = 3;
			}
			while ((this->stageMask & (1 << this->stage)) == 0) {
				this->stage++;
				if (this->stage > 8) {
					this->stage = 3;
				}
			}
			this->PlayMenuSound(3);
		} else if ((MERGED_PAD_BUTTONS(pressed) & eMENUBUTTON_CONFIRM) != 0) {
			for (int j = 0; j < 4; j++) { this->players[j] = 0; }
			if (this->kind == eVERSUSKIND_BATTLE || this->game == eVERSUSGAME_BALLHOG) {
				this->playerCount = 0;
				this->step = STEP_PLAYERS;
				this->PlayMenuSound(0);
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
				PLAY_MENU_SOUND(1);
			}
		}
	} else {
		if (this->stage < 3 && (this->stageMask & (1 << (this->stage + 3)))) {
			this->stage = this->stage + 3;
		} else if (this->stage > 2 && this->stage < 6 && (this->stageMask & (1 << (this->stage - 3)))) {
			this->stage = this->stage - 3;
		}
		PLAY_MENU_SOUND(3);
	}
}

// Address: 0x00139F40
// Status: matching
// Steps 3 and 4 (the players join): for each of the four players, a player whose pad is gone is taken
// out; a cancel button takes the player out (or, for a player who has not joined, goes back to step 2); a
// pick button of a player who has not joined puts the player in, up to the number of players the game
// allows (5 and the sound 5 when it is full). The page moves to step 3 when too few remain and to step 4
// when enough have joined.
void CVersusModeSelect::ReadJoinInput() {
	int index;
	UINT shift;
	for (index = 0, shift = 0; shift < 0x20; index++, shift += 8) {
		if (this->players[index] != 0 && this->pads[index] == 0) {
			this->players[index] = 0;
			this->playerCount--;
			if ((this->kind == eVERSUSKIND_BATTLE && this->playerCount < 2) ||
				(this->kind == eVERSUSKIND_PRACTICE && this->game == eVERSUSGAME_BALLHOG && this->playerCount < 1)) {
				this->step = STEP_PLAYERS;
			}
			PLAY_MENU_SOUND(2);
		} else if ((this->buttons >> shift) & eMENUBUTTON_CANCEL) {
			if (this->players[index] == 0) {
				this->step = STEP_STAGE;
				for (int j = 0; j < 4; j++) { this->players[j] = 0; }
				this->firstPlayer = -1;
				this->secondPlayer = -1;
				this->playerCount = 0;
				this->teams = 0;
				PLAY_MENU_SOUND(2);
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
			PLAY_MENU_SOUND(2);
		} else if (((this->buttons >> shift) & eMENUBUTTON_CONFIRM) && this->players[index] == 0) {
			if (this->kind != eVERSUSKIND_BATTLE || this->stage >= 6) {
				if (this->playerCount == 2) {
					PLAY_MENU_SOUND(5);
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
			PLAY_MENU_SOUND(4);
		}
	}
}

// Address: 0x0013A140
// Status: matching
// Step 4 (the players pick the team setting): keeps it within what the game and the players allow,
// moves it with the d-pad (0x40 and 0x80) in a battle, and sends the page to state 2
// when a player presses a button (0x1 or 0x4). Returns 1 for that.
int CVersusModeSelect::ReadTeamsInput() {
	g_lpActMan->GetAction(eACTID_VERSUSMENU);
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
					sound->PlaySound(8, 1, NULL);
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
			sound->PlaySound(8, 3, NULL);
		}
	}
	return 0;
}

// Address: 0x0013A240
// Status: matching
// Slot 3. Draws the page once the versus menu is in state 1 and the quads exist: the clear, the state of
// the buttons, then the highlights, the slots, the pictures, the labels, the shades, the notice and the sprite, each at a
// depth 10 nearer than the one before (90 down to 5).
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
// Slot 1. The states of the page: 0 and 4 make the quads (once), 5 and 6 wait for the fade, 1 waits for
// the versus menu to leave state 1, 2 sends the picks to the globals and releases the quads, 3 closes
// the page with a fade, 7 is the page (MergePadButtons reads the pads, then the handler of the step), 10
// waits for the pads to come back. The handlers of the steps are tail calls in the original; the case
// blocks are in this order in the object.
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
			case 1:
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
		case STEP_PLAYERS:
			this->ReadJoinInput();
			break;
		}
		break;
	}
}

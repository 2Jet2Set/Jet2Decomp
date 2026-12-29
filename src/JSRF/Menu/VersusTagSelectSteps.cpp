/* JSRF Decompilation: JSRF/Menu/VersusTagSelectSteps.cpp
CVersusTagSelect: the steps of the page.
*/

#include "VersusTagSelectStart.hpp"
#include "../Files/Files.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00134D70
// Status: matching
// Gives every player who is not in the game (number not above 0) a pick for each of the five kinds: the
// first tag number (0 to 0x1B) that no other player has taken for a tag of the game of that kind.
// Tail-called by Exec0Default.
void CVersusTagSelect::AssignFreeTags() {
	for (int i = 0; i < 4; i++) {
		if (this->players[i].number <= 0) {
			for (int j = 0; j < 5; j++) {
				for (int tag = 0; tag < 0x1C; tag++) {
					int k = 0;
					while (k == i || this->tags[k].driveSlot[j] >= 0 || tag != this->tags[k].selected[j]) {
						k++;
						if (k >= 4) {
							this->tags[i].selected[j] = tag;
							goto nextKind;
						}
					}
				}
nextKind:;
			}
		}
	}
}

// Address: 0x00134E00
// Status: matching
// Whether a player in the game who is not on the confirm field has pressed B or back; the page then goes to
// state 6.
int CVersusTagSelect::IsBackPressed() {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (menu->ShownPage() == eVERSUSPAGE_TAGS) {
		int count = 0;
		if (this->players[0].number >= 0 && this->players[0].state != PLAYER_CONFIRM && ((g_inputs[g_playerControllers[0]].pressedButtonMask & ePAD_B) || (g_inputs[g_playerControllers[0]].pressedButtonMask & ePAD_BACK))) {
			count = 1;
		}
		if (this->players[1].number >= 0 && this->players[1].state != PLAYER_CONFIRM && ((g_inputs[g_playerControllers[1]].pressedButtonMask & ePAD_B) || (g_inputs[g_playerControllers[1]].pressedButtonMask & ePAD_BACK))) {
			count++;
		}
		if (this->players[2].number >= 0 && this->players[2].state != PLAYER_CONFIRM && ((g_inputs[g_playerControllers[2]].pressedButtonMask & ePAD_B) || (g_inputs[g_playerControllers[2]].pressedButtonMask & ePAD_BACK))) {
			count++;
		}
		if (this->players[3].number >= 0 && this->players[3].state != PLAYER_CONFIRM && ((g_inputs[g_playerControllers[3]].pressedButtonMask & ePAD_B) || (g_inputs[g_playerControllers[3]].pressedButtonMask & ePAD_BACK))) {
			count++;
		}
		if (count != 0) {
			this->state = STATE_BACK;
			CTrtSoundXbox * sound = (CTrtSoundXbox *)g_lpActMan->GetAction(eACTID_SOUNDMANAGER);
			if (sound != NULL) {
				sound->PlaySound(eSFXFILE_SYS, eSYSSOUND_BACK, 0);
			}
			return 1;
		}
	}
	return 0;
}

// Address: 0x00134F00
// Status: matching
// The steps of the page. 0 and 1 wait for the menu to show it, 2 starts the choice, 4 starts it over. In 5
// the players pick, until all are done; then the players who are not in the game get free tags (7). 6 goes
// back to the characters, 9 waits for missing pads. 8 saves the picks, 10 and 11 wait for the textures of the
// tags; then the menu moves on.
void CVersusTagSelect::Exec0Default() {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	switch (this->state) {
	case STATE_START:
		this->state = STATE_OTHER_PAGE;
		return;
	case STATE_OTHER_PAGE:
		if (menu->ShownPage() == eVERSUSPAGE_TAGS) {
			this->state = STATE_BEGIN;
		}
		break;
	case STATE_BEGIN:
		this->StartSelection();
		this->state = STATE_PICK;
		return;
	case 3:
		break;
	case 4:
		this->state = STATE_PICK;
		this->ResetPicks();
		for (int i = 0; i < 4; i++) {
			this->players[i].state = PLAYER_START;
			this->repeat[i].up = 0;
			this->repeat[i].down = 0;
			this->repeat[i].left = 0;
			this->repeat[i].right = 0;
		}
		return;
	case STATE_NO_PAD:
		if (this->HasAllPads() == 1) {
			this->state = STATE_PICK;
		}
		break;
	case STATE_PICK:
		if (this->HasAllPads() == 0) {
			this->state = STATE_NO_PAD;
			return;
		}
		if (this->IsBackPressed() != 1) {
			this->StepPulse();
			for (int i = 0; i < 4; i++) {
				this->StepPlayer(i);
			}
			int count = 0;
			if (this->players[0].state == PLAYER_DONE || this->players[0].state == PLAYER_ABSENT) {
				count = 1;
			}
			if (this->players[1].state == PLAYER_DONE || this->players[1].state == PLAYER_ABSENT) {
				count++;
			}
			if (this->players[2].state == PLAYER_DONE || this->players[2].state == PLAYER_ABSENT) {
				count++;
			}
			if (this->players[3].state == PLAYER_DONE || this->players[3].state == PLAYER_ABSENT) {
				count++;
			}
			if (count == 4) {
				this->state = STATE_PICKED;
				this->AssignFreeTags();
				return;
			}
		}
		break;
	case STATE_BACK:
		this->ReleaseQuads();
		this->ReleaseTagSurfaces();
		this->state = STATE_OTHER_PAGE;
		menu->RequestPage(eVERSUSPAGE_CHARACTERS);
		return;
	case STATE_PICKED:
		this->state = STATE_SAVE;
		g_lpProgress->Show(0, 1);
		return;
	case STATE_SAVE:
		this->state = STATE_QUEUE_TAGS;
		this->SavePicks();
		return;
	case STATE_QUEUE_TAGS:
		if (FileQueue(eFILETYPE_MARKPRESSORTEX, 7) == 1) {
			this->state = STATE_LOAD_TAGS;
		}
		break;
	case STATE_LOAD_TAGS:
		if (FileCheck(eFILETYPE_MARKPRESSORTEX, 1)) {
			this->ReleaseQuads();
			this->ReleaseTagSurfaces();
			menu->RequestPage(eVERSUSPAGE_MISSION);
		}
		break;
	}
}

// Address: 0x0022C6E4
int g_playerControllers[4] = { 0, 1, 2, 3 };

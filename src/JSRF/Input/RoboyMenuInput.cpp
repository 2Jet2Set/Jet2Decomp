/* JSRF Decompilation: JSRF/Input/RoboyMenuInput.cpp
The input of CRoboyMenuFull, the garage menu; its pages; and the default high scores.
*/

#include <string.h>
#include "../Menu/RoboyMenuFull.hpp"
#include "../Event/CFadeManager.hpp"
#include "PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../SharedTables.hpp"

// Address: 0x00075DE0
// Status: matching
void CreateFullRoboyMenu(void * unused, DWORD inGarage) {
	if (inGarage == 0) {
		SetFadeEndColour(0xFF000000, 1/12.f);
	}
	if (g_lpActMan->GetAction(eACTID_ROBOYMENUFULL) == NULL) {
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYINGARAGE, inGarage);
		new CRoboyMenuFull(g_lpActMan->GetAction(eACTID_ACTSEQUENCE), eACTID_ROBOYMENUFULL, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST));
	}
}

// Address: 0x00075E90
// Status: matching
// Acts on the selected item of the page.
void CRoboyMenuFull::SelectItem() {
	SXboxSaveInfoHeader headers[9];
	switch (this->page) {
	case 0:
		switch (this->pages[0].selection) {
		case 3:
			g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, 0);
			g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
			g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_MENU);
			g_lpActMan->SetGlobal(eGLOBAL_OPENGRAFFITIMENU, 1);
			this->state = 7;
			SetFadeEndColour(0xFF000000, 1/12.f);
			break;
		case 4: {
			UINT i;
			DWORD music;
			this->SetPageChild(0, FALSE);
			this->page = this->items[0][this->pages[0].selection].page;
			music = g_SaveData.GetGarageMusic();
			for (i = 0; i < this->songCount; i++) {
				if (music == (DWORD)this->items[this->page][i].value) {
					this->pages[this->page].selection = i;
					break;
				}
			}
			if (this->inGarage == 0) {
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, this->page);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_MENU);
				this->state = 7;
			} else {
				this->SetPageChild(this->page, TRUE);
			}
			break;
		}
		case 1:
			this->SetPageChild(0, FALSE);
			g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, 0);
			if (this->inGarage != 0) {
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, 1);
			} else {
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, 0);
			}
			g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_CHARACTERSELECT);
			this->state = 7;
			break;
		case 5:
			this->SetPageChild(0, FALSE);
			this->page = this->items[0][this->pages[0].selection].page;
			this->pages[this->page].selection = 0;
			while (!this->items[this->page][this->pages[this->page].selection].enabled) {
				this->pages[this->page].selection++;
				if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
					this->pages[this->page].selection = 0;
				}
			}
			if (this->inGarage == 0) {
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, this->page);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_MENU);
				this->state = 7;
			} else {
				this->SetPageChild(this->page, TRUE);
			}
			break;
		case 2:
			this->SetPageChild(0, FALSE);
			this->page = this->items[0][this->pages[0].selection].page;
			this->pages[this->page].selection = 0;
			while (!this->items[this->page][this->pages[this->page].selection].enabled) {
				this->pages[this->page].selection++;
				if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
					this->pages[this->page].selection = 0;
				}
			}
			this->SetPageChild(this->page, TRUE);
			break;
		default:
			this->SetPageChild(0, FALSE);
			this->page = this->items[0][this->pages[0].selection].page;
			this->pages[this->page].selection = 0;
			this->SetPageChild(this->page, TRUE);
			break;
		}
		break;
	case 6:
		this->SetPageChild(6, FALSE);
		this->page = this->items[6][this->pages[6].selection].page;
		this->pages[this->page].selection = 0;
		while (!this->items[this->page][this->pages[this->page].selection].enabled) {
			this->pages[this->page].selection++;
			if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
				this->pages[this->page].selection = 0;
			}
		}
		this->SetPageChild(this->page, TRUE);
		break;
	case 1:
		switch (this->pages[1].selection) {
		case 0:
			if (g_XboxSaveManager.CanSave(headers)) {
				this->SetPageChild(this->page, FALSE);
				this->page = 12;
				CreateSaveMenu(0, headers);
			} else {
				this->state = 5;
				showInsufficientMemory(g_activeController);
			}
			this->pages[this->page].selection = 0;
			break;
		case 1:
			this->FillOptionItems();
			this->SetPageChild(this->page, FALSE);
			this->page = 13;
			this->pages[13].selection = 0;
			if (this->inGarage == 0) {
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, this->page);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
				g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_MENU);
				this->state = 7;
			} else {
				this->SetPageChild(this->page, TRUE);
			}
			break;
		}
		break;
	case 13:
		g_SaveData.SetRumbleEnabled(this->items[13][0].value);
		g_SaveData.SetVolumeSettings(this->items[13][1].fValue, this->items[13][2].fValue);
		this->SetPageChild(this->page, FALSE);
		this->page = this->pages[this->page].parent;
		this->SetPageChild(this->page, TRUE);
		break;
	case 5: {
		CGarageMusicPage * music = (CGarageMusicPage *)g_lpActMan->GetAction(this->children[9]);
		if (music != NULL) {
			g_SaveData.SetGarageMusic(this->items[5][this->pages[this->page].selection].value);
			music->StartSongChange();
		}
		break;
	}
	case 7:
		this->SetPageChild(7, FALSE);
		this->page = this->pages[this->page].parent;
		break;
	case 8:
	case 9:
	case 10:
	case 11:
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, this->page);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
		g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDCHAPTER, this->items[this->page][this->pages[this->page].selection].value);
		g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDMISSIONDIGITS34, this->items[this->page][this->pages[this->page].selection].page);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_MENU);
		this->state = 7;
		break;
	case 3:
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, 3);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, this->pages[this->page].selection);
		g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDCHAPTER, 0x22);
		g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDMISSIONDIGITS34, this->pages[this->page].selection);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_TUTORIAL);
		this->state = 7;
		break;
	case 2:
	case 4:
	case 12:
		break;
	}
	playSound(eSFXFILE_SYS, 0, NULL);
}

// Address: 0x00076660
// Status: matching
// Goes back to the parent page, or closes the menu from the main page.
void CRoboyMenuFull::GoBack() {
	int parent;
	switch (this->page) {
	case 0:
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYPAGE, 0);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYSELECTION, 0);
		g_lpActMan->SetGlobal(eGLOBAL_ROBOYEXITTYPE, eROBOYEXIT_CLOSED);
		this->state = 7;
		SetFadeEndColour(0xFF000000, 1/12.f);
		break;
	case 16:
		this->SetPageChild(16, FALSE);
		this->page = this->pages[this->page].parent;
		playSound(eSFXFILE_SYS, 2, NULL);
		return;
	case 5: {
		CGarageMusicPage * music = (CGarageMusicPage *)g_lpActMan->GetAction(this->children[9]);
		if (music == NULL || !music->IsMovable()) {
			break;
		}
		this->SetPageChild(this->page, FALSE);
		parent = this->pages[this->page].parent;
		this->page = parent;
		this->SetPageChild(parent, TRUE);
		break;
	}
	case 7:
		this->SetPageChild(7, FALSE);
		this->page = this->pages[this->page].parent;
		playSound(eSFXFILE_SYS, 2, NULL);
		return;
	case 13:
		g_SaveData.SetVolumeSettings(this->musicVolume, this->effectVolume);
		this->SetPageChild(this->page, FALSE);
		parent = this->pages[this->page].parent;
		this->page = parent;
		this->SetPageChild(parent, TRUE);
		break;
	default:
		this->SetPageChild(this->page, FALSE);
		parent = this->pages[this->page].parent;
		this->page = parent;
		this->SetPageChild(parent, TRUE);
		break;
	}
	playSound(eSFXFILE_SYS, 2, NULL);
}

// Address: 0x00076850
// Status: matching
// To the item above, from the first to the last; the stages of the test runs (8 to 11) pass over disabled ones.
void CRoboyMenuFull::CursorUp() {
	switch (this->page) {
	case 13:
		this->pages[this->page].selection--;
		if (this->pages[this->page].selection < 0) {
			this->pages[this->page].selection = this->pages[this->page].count - 1;
		}
		break;
	case 5: {
		CGarageMusicPage * music = (CGarageMusicPage *)g_lpActMan->GetAction(this->children[9]);
		if (music != NULL && music->IsMovable()) {
			this->pages[this->page].selection--;
			if (this->pages[this->page].selection < 0) {
				this->pages[this->page].selection = this->pages[this->page].count - 1;
			}
		}
		break;
	}
	case 8:
	case 9:
	case 10:
	case 11:
		this->pages[this->page].selection--;
		if (this->pages[this->page].selection < 0) {
			this->pages[this->page].selection = this->pages[this->page].count - 1;
		}
		while (!this->items[this->page][this->pages[this->page].selection].enabled) {
			this->pages[this->page].selection--;
			if (this->pages[this->page].selection < 0) {
				this->pages[this->page].selection = this->pages[this->page].count - 1;
			}
		}
		break;
	case 6:
	case 7:
	case 12:
		break;
	}
}

// Address: 0x000769F0
// Status: matching
// To the item below, as CursorUp.
void CRoboyMenuFull::CursorDown() {
	switch (this->page) {
	case 13:
		this->pages[this->page].selection++;
		if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
			this->pages[this->page].selection = 0;
		}
		break;
	case 5: {
		CGarageMusicPage * music = (CGarageMusicPage *)g_lpActMan->GetAction(this->children[9]);
		if (music != NULL && music->IsMovable()) {
			this->pages[this->page].selection++;
			if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
				this->pages[this->page].selection = 0;
			}
		}
		break;
	}
	case 8:
	case 9:
	case 10:
	case 11:
		this->pages[this->page].selection++;
		if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
			this->pages[this->page].selection = 0;
		}
		while (!this->items[this->page][this->pages[this->page].selection].enabled) {
			this->pages[this->page].selection++;
			if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
				this->pages[this->page].selection = 0;
			}
		}
		break;
	case 6:
	case 7:
	case 12:
		break;
	}
}

// Address: 0x00076BA0
// Status: matching
// To the item on the left where a page has them in a row; on the options page turns the setting down.
void CRoboyMenuFull::CursorLeft() {
	float volume;
	switch (this->page) {
	case 1:
		this->pages[1].selection--;
		if (this->pages[this->page].selection < 0) {
			this->pages[this->page].selection = this->pages[this->page].count - 1;
		}
		break;
	case 0:
	case 3:
	case 6:
		this->pages[this->page].selection--;
		if (this->pages[this->page].selection < 0) {
			this->pages[this->page].selection = this->pages[this->page].count - 1;
		}
		while (!this->items[this->page][this->pages[this->page].selection].enabled) {
			this->pages[this->page].selection--;
			if (this->pages[this->page].selection < 0) {
				this->pages[this->page].selection = this->pages[this->page].count - 1;
			}
		}
		break;
	case 13:
		switch (this->pages[13].selection) {
		case 0:
			this->items[13][0].value--;
			if (this->items[this->page][this->pages[this->page].selection].value < 0) {
				this->items[this->page][this->pages[this->page].selection].value = 1;
			}
			// a defect: the pad shakes only if rumble was on already; the new setting is saved in SelectItem
			if (this->items[this->page][this->pages[this->page].selection].value == 1) {
				g_rumble.Start(g_activeController, 1, NULL);
			}
			break;
		case 1:
			volume = this->items[13][1].fValue - 0.05f;
			if (volume < 0.0f) {
				volume = 0.0f;
			}
			this->items[13][1].fValue = volume;
			g_SaveData.SetVolumeSettings(this->items[13][1].fValue, this->items[13][2].fValue);
			break;
		case 2:
			volume = this->items[13][2].fValue - 0.05f;
			if (volume < 0.0f) {
				volume = 0.0f;
			}
			this->items[13][2].fValue = volume;
			g_SaveData.SetVolumeSettings(this->items[13][1].fValue, this->items[13][2].fValue);
			break;
		}
		break;
	case 2:
	case 4:
	case 5:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
		break;
	}
}

// Address: 0x00076DC0
// Status: matching
// To the item on the right, as CursorLeft; on the options page turns the setting up.
void CRoboyMenuFull::CursorRight() {
	float volume;
	switch (this->page) {
	case 1:
		this->pages[1].selection++;
		if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
			this->pages[this->page].selection = 0;
		}
		break;
	case 0:
	case 3:
	case 6:
		this->pages[this->page].selection++;
		if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
			this->pages[this->page].selection = 0;
		}
		while (!this->items[this->page][this->pages[this->page].selection].enabled) {
			this->pages[this->page].selection++;
			if (this->pages[this->page].selection > this->pages[this->page].count - 1) {
				this->pages[this->page].selection = 0;
			}
		}
		break;
	case 13:
		switch (this->pages[13].selection) {
		case 0:
			this->items[13][0].value++;
			if (this->items[this->page][this->pages[this->page].selection].value > 1) {
				this->items[this->page][this->pages[this->page].selection].value = 0;
			}
			if (this->items[this->page][this->pages[this->page].selection].value == 1) {
				g_rumble.Start(g_activeController, 1, NULL);
			}
			break;
		case 1:
			volume = this->items[13][1].fValue + 0.05f;
			if (volume > 1.0f) {
				volume = 1.0f;
			}
			this->items[13][1].fValue = volume;
			g_SaveData.SetVolumeSettings(this->items[13][1].fValue, this->items[13][2].fValue);
			break;
		case 2:
			volume = this->items[13][2].fValue + 0.05f;
			if (volume > 1.0f) {
				volume = 1.0f;
			}
			this->items[13][2].fValue = volume;
			g_SaveData.SetVolumeSettings(this->items[13][1].fValue, this->items[13][2].fValue);
			break;
		}
		break;
	case 2:
	case 4:
	case 5:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
		break;
	}
}

// Address: 0x00077000
// Status: matching
// Reads the active controller. A direction that is held repeats after 15 frames, then faster, down to 10. The
// timers 0 to 3 are for the d-pad, 4 to 7 for the left stick.
void CRoboyMenuFull::PollController() {
	if (!this->inputEnabled) {
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_A) {
		this->SelectItem();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_START) {
		this->SelectItem();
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

	if (g_activeControllerInput.pressedButtonMask & ePAD_UP) {
		this->CursorUp();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		if (++this->timers[0].count > this->timers[0].delay) {
			this->CursorUp();
			this->timers[0].count = 0;
			if (--this->timers[0].delay < 10) {
				this->timers[0].delay = 10;
			}
			return;
		}
	} else {
		this->timers[0].count = 0;
		this->timers[0].delay = 15;
	}
	if (g_activeControllerInput.lStickY <= -0.5f) {
		if (this->timers[4].count == -1) {
			this->timers[4].count = 0;
			this->CursorUp();
			return;
		}
		if (++this->timers[4].count > this->timers[4].delay) {
			this->CursorUp();
			this->timers[4].count = 0;
			if (--this->timers[4].delay < 10) {
				this->timers[4].delay = 10;
			}
			return;
		}
	} else {
		this->timers[4].count = -1;
		this->timers[4].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_DOWN) {
		this->CursorDown();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		if (++this->timers[1].count > this->timers[1].delay) {
			this->CursorDown();
			this->timers[1].count = 0;
			if (--this->timers[1].delay < 10) {
				this->timers[1].delay = 10;
			}
			return;
		}
	} else {
		this->timers[1].count = 0;
		this->timers[1].delay = 15;
	}
	if (g_activeControllerInput.lStickY >= 0.5f) {
		if (this->timers[5].count == -1) {
			this->timers[5].count = 0;
			this->CursorDown();
			return;
		}
		if (++this->timers[5].count > this->timers[5].delay) {
			this->CursorDown();
			this->timers[5].count = 0;
			if (--this->timers[5].delay < 10) {
				this->timers[5].delay = 10;
			}
			return;
		}
	} else {
		this->timers[5].count = -1;
		this->timers[5].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
		this->CursorLeft();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		if (++this->timers[3].count > this->timers[3].delay) {
			this->CursorLeft();
			this->timers[3].count = 0;
			if (--this->timers[3].delay < 10) {
				this->timers[3].delay = 10;
			}
			return;
		}
	} else {
		this->timers[3].count = 0;
		this->timers[3].delay = 15;
	}
	if (g_activeControllerInput.lStickX <= -0.5f) {
		if (this->timers[7].count == -1) {
			this->timers[7].count = 0;
			this->CursorLeft();
			return;
		}
		if (++this->timers[7].count > this->timers[7].delay) {
			this->CursorLeft();
			this->timers[7].count = 0;
			if (--this->timers[7].delay < 10) {
				this->timers[7].delay = 10;
			}
			return;
		}
	} else {
		this->timers[7].count = -1;
		this->timers[7].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
		this->CursorRight();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		if (++this->timers[2].count > this->timers[2].delay) {
			this->CursorRight();
			this->timers[2].count = 0;
			if (--this->timers[2].delay < 10) {
				this->timers[2].delay = 10;
			}
			return;
		}
	} else {
		this->timers[2].count = 0;
		this->timers[2].delay = 15;
	}
	if (g_activeControllerInput.lStickX >= 0.5f) {
		if (this->timers[6].count == -1) {
			this->timers[6].count = 0;
			this->CursorRight();
			return;
		}
		if (++this->timers[6].count > this->timers[6].delay) {
			this->CursorRight();
			this->timers[6].count = 0;
			if (--this->timers[6].delay < 10) {
				this->timers[6].delay = 10;
			}
		}
	} else {
		this->timers[6].count = -1;
		this->timers[6].delay = 15;
	}
}

// Address: 0x00077400
// Status: matching
// Fills the high scores of the four test runs: four scores of the stage's ranks and a fixed worst one.
void resetHighScores() {
	ePLAYERCHARID characters[5] = {
		ePLAYERCHARID_BEAT, ePLAYERCHARID_CORN, ePLAYERCHARID_GUM, ePLAYERCHARID_COMBO, ePLAYERCHARID_YOYO
	};
	STestRunScoreUnpacked score; // a defect: m_dwMinute is not set; nothing reads the date and the time
	DWORD stageId;
	int i;
	int rank;

	for (i = 0; i < 13; i++) {
		stageId = g_iStageIndexToId[g_iJetGraffitiStageIds[i]];
		for (rank = 0; rank < 5; rank++) {
			score.m_Character = characters[rank];
			if (rank < 4) {
				score.m_dwScore = g_dwJetGraffitiScoresPerStage[3 - rank][i];
			} else {
				score.m_dwScore = 180000;
			}
			score.m_dwScoreRank = 0;
			score.m_dwTimeRank = 4 - rank;
			score.m_dwYear = 2002;
			score.m_dwMonth = i + 2;
			score.m_dwDay = rank + 1;
			score.m_dwHour = 0;
			score.m_dwSecond = 0;
			g_SaveData.AddHighScore(stageId, eTESTRUN_GRAFFITI, &score);
		}
	}
	for (i = 0; i < 13; i++) {
		stageId = g_iStageIndexToId[g_iJetTechStageIds[i]];
		for (rank = 0; rank < 5; rank++) {
			score.m_Character = characters[rank];
			if (rank < 4) {
				score.m_dwScore = g_dwJetTechScoresPerStage[4 - rank][i];
			} else {
				score.m_dwScore = 100;
			}
			score.m_dwScoreRank = 4 - rank;
			score.m_dwTimeRank = 0;
			score.m_dwYear = 2002;
			score.m_dwMonth = i + 2;
			score.m_dwDay = rank + 1;
			score.m_dwHour = 0;
			score.m_dwSecond = 0;
			g_SaveData.AddHighScore(stageId, eTESTRUN_TECH, &score);
		}
	}
	for (i = 0; i < 6; i++) {
		stageId = g_iStageIndexToId[g_iJetDashStageIds[i]];
		for (rank = 0; rank < 5; rank++) {
			score.m_Character = characters[rank];
			if (rank < 4) {
				score.m_dwScore = g_dwJetDashScoresPerStage[3 - rank][i];
			} else {
				score.m_dwScore = 54000;
			}
			score.m_dwScoreRank = 0;
			score.m_dwTimeRank = 4 - rank;
			score.m_dwYear = 2002;
			score.m_dwMonth = i + 2;
			score.m_dwDay = rank + 1;
			score.m_dwHour = 0;
			score.m_dwSecond = 0;
			g_SaveData.AddHighScore(stageId, eTESTRUN_DASH, &score);
		}
	}
	for (i = 0; i < 7; i++) {
		stageId = g_iStageIndexToId[g_iJetFlagStageIds[i]];
		for (rank = 0; rank < 5; rank++) {
			score.m_Character = characters[rank];
			if (rank < 4) {
				score.m_dwScore = g_dwJetFlagScoresPerStage[3 - rank][i];
			} else {
				score.m_dwScore = 108000;
			}
			score.m_dwScoreRank = 0;
			score.m_dwTimeRank = 4 - rank;
			score.m_dwYear = 2002;
			score.m_dwMonth = i + 2;
			score.m_dwDay = rank + 1;
			score.m_dwHour = 0;
			score.m_dwSecond = 0;
			g_SaveData.AddHighScore(stageId, eTESTRUN_FLAG, &score);
		}
	}
}

// 0 the main page, 1 system, 3 tutorial, 5 music, 6 the test runs, 8 to 11 the stages of each of them, 12
// saving, 13 options. 2 and 4 have no page: the characters and the graffiti are menus of their own.
// Address: 0x0020CFC0
RoboyMenuPage g_roboyMenuPages[17] = {
	{ 0, 6, 0, -1 },
	{ 1, 2, 0, 0 },
	{ 2, 0, 0, 0 },
	{ 3, 0xd, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 5, 0, 0, 0 },
	{ 6, 4, 0, 0 },
	{ 7, 0, 0, 1 },
	{ 8, 0xd, 0, 6 },
	{ 9, 0xd, 0, 6 },
	{ 0xa, 6, 0, 6 },
	{ 0xb, 7, 0, 6 },
	{ 0xc, 2, 0, 1 },
	{ 0xd, 3, 0, 1 },
	{ 0xe, 3, 0, 0xc },
	{ 0xf, 3, 0, 0xc },
	{ 0x10, 2, 0, 0 }
};


// Address: 0x0020D0D0
RoboyMenuItem g_roboyMenuRootItems[6] = {
	{ 0, 1, 1, { 0 } },
	{ 1, 2, 1, { 0 } },
	{ 2, 3, 0, { 0 } },
	{ 3, 4, 1, { 0 } },
	{ 4, 5, 0, { 0 } },
	{ 5, 6, 0, { 0 } }
};

// Address: 0x0020D130
DWORD g_roboyCounts[4] = {
	5, 5, 5, 5
};

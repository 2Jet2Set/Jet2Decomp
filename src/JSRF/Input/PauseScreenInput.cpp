/* JSRF Decompilation: JSRF/Input/PauseScreenInput.cpp
The input of CPauseScreen, and SpawnMenuFromFlags, which opens the pause menus.
*/

#include "../Menu/PauseScreen.hpp"
#include "../Files/Language.hpp"
#include "PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"


// Address: 0x00078B50
// Status: matching
// Opens the pause menu that SetPauseMenuFlag has allowed, but none during a countdown. TRUE if it opened one.
BOOL SpawnMenuFromFlags(CActBase * lpParent, DWORD missionId) {
	DWORD flags;
	if (g_lpActMan->GetGlobal(eGLOBAL_COUNTDOWN) != 0) {
		return FALSE;
	}
	flags = g_lpActMan->GetGlobal(eGLOBAL_PAUSEMENUFLAGS);
	if (flags & ePAUSEMENUFLAG_CITY) {
		if (flags & ePAUSEMENUFLAG_CITYFULL) {
			new CPauseScreen(lpParent, eACTID_PAUSESCREEN, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), CPauseScreen::MODE_CITY_FULL, missionId);
		} else {
			new CPauseScreen(lpParent, eACTID_PAUSESCREEN, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), CPauseScreen::MODE_CITY, missionId);
		}
		g_lpActMan->setCoveredPauseNextFrame(TRUE);
		return TRUE;
	} else if (flags & ePAUSEMENUFLAG_MISSION) {
		new CPauseScreen(lpParent, eACTID_PAUSESCREEN, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), CPauseScreen::MODE_MISSION, missionId);
		g_lpActMan->setCoveredPauseNextFrame(TRUE);
		return TRUE;
	} else if (flags & ePAUSEMENUFLAG_UNCOVERED) {
		new CUncoveredPauseMenu(lpParent, eACTID_PAUSESCREEN, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), 0);
		g_lpActMan->setUncoveredPauseNextFrame(TRUE);
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00078CC0
// Status: matching
// Acts on the selected item of the page.
void CPauseScreen::SelectItem() {
	SXboxSaveInfoHeader headers[9];
	int i;
	switch (this->page) {
	case ePAUSEPAGE_MAIN: {
		int selection = this->pages[ePAUSEPAGE_MAIN].selection; // written out in the next line it compiles differently
		this->page = this->items[ePAUSEPAGE_MAIN][selection].page;
		switch (this->page) {
		case ePAUSEPAGE_CHARACTERS:
			g_lpActMan->SetGlobal(eGLOBAL_CHANGECHARACTER, 0);
			this->SetPageChildren(ePAUSEPAGE_MAIN, FALSE);
			for (i = 0; i < 24; i++) {
				if (this->items[ePAUSEPAGE_CHARACTERS][i].enabled) {
					this->pages[ePAUSEPAGE_CHARACTERS].selection = i;
					break;
				}
			}
			this->SetPageChildren(this->page, TRUE);
			break;
		case ePAUSEPAGE_SAVE:
			if (g_XboxSaveManager.CanSave(headers)) {
				this->SetPageChildren(ePAUSEPAGE_MAIN, FALSE);
				CreateSaveMenu(eSAVEMODE_SAVE, headers);
			} else {
				this->state = STATE_MESSAGE;
				showInsufficientMemory(g_activeController);
			}
			break;
		case ePAUSEPAGE_NOTEBOOK: {
			DWORD kind;
			this->SetPageChildren(ePAUSEPAGE_MAIN, FALSE);
			this->SetPageChildren(this->page, TRUE);
			kind = StageIndex(this->stageId);
			switch (kind) {
			case eSTAGE_EXPOSTADIUM:
			case eSTAGE_LASTSTAGE:
			case eSTAGE_TOKYOLINE:
			case eSTAGE_TOWER:
			case eSTAGE_SHOWAPARK:
			case eSTAGE_RADENPARK:
			case eSTAGE_TSUZURAPARK:
			case eSTAGE_REGULATORYDISTRICT:
			case eSTAGE_SECONDSTADIUM:
			case eSTAGE_GARAGE:
				for (i = 0; i < 23; i++) {
					if (this->items[ePAUSEPAGE_NOTEBOOK][i].enabled == TRUE) {
						this->pages[ePAUSEPAGE_NOTEBOOK].selection = i;
						break;
					}
				}
				break;
			default:
				for (i = 0; i < 23; i++) {
					if (this->items[ePAUSEPAGE_NOTEBOOK][i].id == (int)StageIndex(this->stageId)) {
						this->pages[ePAUSEPAGE_NOTEBOOK].selection = i;
						break;
					}
				}
				break;
			}
			this->ShowStageGoals(this->items[this->page][this->pages[ePAUSEPAGE_NOTEBOOK].selection].id, this->items[this->page][this->pages[ePAUSEPAGE_NOTEBOOK].selection].value, TRUE);
			playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
			break;
		}
		case ePAUSEPAGE_RETURN:
			this->flags |= FLAG_CLOSES;
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
			break;
		case ePAUSEPAGE_RESTART:
			playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
			this->state = STATE_ASKS;
			this->closed = 0;
			new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, (int *)&this->closed, (int *)&this->choice, 0, g_retryPrompts[g_Language.Get()], 0);
			break;
		}
		break;
	}
	case ePAUSEPAGE_CHARACTERS:
		g_lpActMan->SetGlobal(eGLOBAL_CHANGECHARACTER, 1);
		g_lpActMan->SetGlobal(eGLOBAL_SELECTEDCHARID, g_portraitCharIds[this->items[ePAUSEPAGE_CHARACTERS][this->pages[ePAUSEPAGE_CHARACTERS].selection].id]);
		this->flags |= FLAG_CLOSES;
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		break;
	case 6:
		this->page = ePAUSEPAGE_MAIN;
		playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
		break;
	}
}

// Address: 0x00079030
// Status: matching
// Goes back to the main page, or closes the screen from there.
void CPauseScreen::GoBack() {
	switch (this->page) {
	case ePAUSEPAGE_MAIN:
		this->SetPageChildren(ePAUSEPAGE_MAIN, FALSE);
		this->flags |= FLAG_CLOSES;
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	case ePAUSEPAGE_CHARACTERS:
		this->SetPageChildren(ePAUSEPAGE_CHARACTERS, FALSE);
		this->page = ePAUSEPAGE_MAIN;
		this->SetPageChildren(ePAUSEPAGE_MAIN, TRUE);
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		return;
	case ePAUSEPAGE_NOTEBOOK:
		this->ShowStageGoals(0, 0, FALSE);
		this->page = ePAUSEPAGE_MAIN;
		this->SetPageChildren(ePAUSEPAGE_MAIN, TRUE);
		playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
		return;
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_BACK, NULL);
}

// Address: 0x000790D0
// Status: matching
void CPauseScreen::PreviousMap() {
	if (this->page == ePAUSEPAGE_MAIN && this->hasCityMap && (this->mode == MODE_CITY || this->mode == MODE_CITY_FULL)) {
		this->ShowMap(this->shownMap, FALSE);
		if (--this->shownMap < 0) {
			this->shownMap = MAP_CITY;
		}
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
		this->ShowMap(this->shownMap, TRUE);
	}
}

// Address: 0x00079140
// Status: matching
void CPauseScreen::NextMap() {
	if (this->page == ePAUSEPAGE_MAIN && this->hasCityMap && (this->mode == MODE_CITY || this->mode == MODE_CITY_FULL)) {
		this->ShowMap(this->shownMap, FALSE);
		if (++this->shownMap > MAP_CITY) {
			this->shownMap = MAP_STAGE;
		}
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
		this->ShowMap(this->shownMap, TRUE);
	}
}

// Address: 0x000791C0
// Status: matching
// The first enabled item from start on: down the column, then down each column to its left. Gives stop
// when it comes by there first.
int CPauseScreen::FindEnabledInGrid(int page, int start, int stop) {
	PauseItem * items = this->items[page];
	int cur;
	for (;;) {
		cur = start;
		for (;;) {
			if (items[cur].enabled) {
				return cur;
			}
			cur = items[cur].link[eITEMLINK_DOWN];
			if (cur == stop) {
				return stop;
			}
			if (cur == start) {
				break;
			}
		}
		start = items[start].link[eITEMLINK_LEFT];
	}
}

// Address: 0x00079210
// Status: matching
// The first enabled item down the column of start, else by FindEnabledInGrid from the column to the right on.
int CPauseScreen::FindEnabledDown(int page, int start, int stop) {
	int cur = start;
	while (!this->items[page][cur].enabled) {
		cur = this->items[page][cur].link[eITEMLINK_DOWN];
		if (cur == stop) {
			return stop;
		}
		if (cur == start) {
			return this->FindEnabledInGrid(page, this->items[page][start].link[eITEMLINK_RIGHT], stop);
		}
	}
	return cur;
}

// Address: 0x00079280
// Status: matching
// The first enabled item along the row of start, else by FindEnabledInGrid from the item above on.
int CPauseScreen::FindEnabledRight(int page, int start, int stop) {
	int cur = start;
	while (!this->items[page][cur].enabled) {
		cur = this->items[page][cur].link[eITEMLINK_RIGHT];
		if (cur == stop) {
			return stop;
		}
		if (cur == start) {
			return this->FindEnabledInGrid(page, this->items[page][start].link[eITEMLINK_UP], stop);
		}
	}
	return cur;
}

// Address: 0x000792F0
// Status: matching
// The first enabled item along the row of start, else by FindEnabledInGrid from the item below on.
int CPauseScreen::FindEnabledRightDown(int page, int start, int stop) {
	int cur = start;
	while (!this->items[page][cur].enabled) {
		cur = this->items[page][cur].link[eITEMLINK_RIGHT];
		if (cur == stop) {
			return stop;
		}
		if (cur == start) {
			return this->FindEnabledInGrid(page, this->items[page][start].link[eITEMLINK_DOWN], stop);
		}
	}
	return cur;
}

// Address: 0x00079360
// Status: matching
// To the enabled item above, on the main page and on the page of the characters.
void CPauseScreen::MoveCursorUp() {
	switch (this->page) {
	case ePAUSEPAGE_MAIN: {
		RoboyMenuPage * pg = this->pages;
		int sel = pg[ePAUSEPAGE_MAIN].selection - 1;
		if (sel < 0) {
			sel = pg[ePAUSEPAGE_MAIN].count - 1;
		}
		while (!this->items[ePAUSEPAGE_MAIN][sel].enabled) {
			if (--sel < 0) {
				sel = pg[ePAUSEPAGE_MAIN].count - 1;
			}
		}
		pg[ePAUSEPAGE_MAIN].selection = sel;
		break;
	}
	case ePAUSEPAGE_CHARACTERS: {
		PauseItem * items = this->items[ePAUSEPAGE_CHARACTERS];
		RoboyMenuPage * pg = this->pages;
		int cur = pg[ePAUSEPAGE_CHARACTERS].selection;
		int n = items[cur].link[eITEMLINK_UP];
		PauseItem * p = &items[n];
		while (!p->enabled) {
			n = p->link[eITEMLINK_UP];
			if (n == cur) {
				n = this->FindEnabledRight(ePAUSEPAGE_CHARACTERS, items[cur].link[eITEMLINK_UP], cur);
				break;
			}
			p = &items[n];
		}
		pg[ePAUSEPAGE_CHARACTERS].selection = n;
		break;
	}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
}

// Address: 0x00079440
// Status: matching
// To the enabled item below, as MoveCursorUp.
void CPauseScreen::MoveCursorDown() {
	switch (this->page) {
	case ePAUSEPAGE_MAIN: {
		RoboyMenuPage * pg = this->pages;
		int sel = pg[ePAUSEPAGE_MAIN].selection + 1;
		if (sel >= pg[ePAUSEPAGE_MAIN].count) {
			sel = 0;
		}
		while (!this->items[ePAUSEPAGE_MAIN][sel].enabled) {
			if (++sel >= pg[ePAUSEPAGE_MAIN].count) {
				sel = 0;
			}
		}
		pg[ePAUSEPAGE_MAIN].selection = sel;
		break;
	}
	case ePAUSEPAGE_CHARACTERS: {
		PauseItem * items = this->items[ePAUSEPAGE_CHARACTERS];
		RoboyMenuPage * pg = this->pages;
		int cur = pg[ePAUSEPAGE_CHARACTERS].selection;
		int n = items[cur].link[eITEMLINK_DOWN];
		PauseItem * p = &items[n];
		while (!p->enabled) {
			n = p->link[eITEMLINK_DOWN];
			if (n == cur) {
				n = this->FindEnabledRightDown(ePAUSEPAGE_CHARACTERS, items[cur].link[eITEMLINK_DOWN], cur);
				break;
			}
			p = &items[n];
		}
		pg[ePAUSEPAGE_CHARACTERS].selection = n;
		break;
	}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
}

// Address: 0x00079520
// Status: matching
// To the enabled item on the left on the page of the characters; to the stage before,
// with its goals, on the map.
void CPauseScreen::MoveCursorLeft() {
	switch (this->page) {
	case ePAUSEPAGE_CHARACTERS: {
		PauseItem * items = this->items[ePAUSEPAGE_CHARACTERS];
		RoboyMenuPage * pg = this->pages;
		int cur = pg[ePAUSEPAGE_CHARACTERS].selection;
		int n = items[cur].link[eITEMLINK_LEFT];
		PauseItem * p = &items[n];
		while (!p->enabled) {
			n = p->link[eITEMLINK_LEFT];
			if (n == cur) {
				n = this->FindEnabledInGrid(ePAUSEPAGE_CHARACTERS, items[cur].link[eITEMLINK_LEFT], cur);
				break;
			}
			p = &items[n];
		}
		pg[ePAUSEPAGE_CHARACTERS].selection = n;
		break;
	}
	case ePAUSEPAGE_NOTEBOOK: {
		RoboyMenuPage * pg;
		int sel;
		this->ShowStageGoals(0, 0, FALSE);
		pg = &this->pages[this->page];
		sel = this->pages[this->page].selection - 1;
		if (sel < 0) {
			sel = pg->count - 1;
		}
		while (!this->items[this->page][sel].enabled) {
			if (--sel < 0) {
				sel = pg->count - 1;
			}
		}
		pg->selection = sel;
		this->ShowStageGoals(this->items[this->page][sel].id, this->items[this->page][sel].value, TRUE);
		break;
	}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
}

// Address: 0x00079630
// Status: matching
// To the item on the right or to the next stage, as MoveCursorLeft.
void CPauseScreen::MoveCursorRight() {
	switch (this->page) {
	case ePAUSEPAGE_CHARACTERS: {
		PauseItem * items = this->items[ePAUSEPAGE_CHARACTERS];
		RoboyMenuPage * pg = this->pages;
		int cur = pg[ePAUSEPAGE_CHARACTERS].selection;
		int n = items[cur].link[eITEMLINK_RIGHT];
		PauseItem * p = &items[n];
		while (!p->enabled) {
			n = p->link[eITEMLINK_RIGHT];
			if (n == cur) {
				n = this->FindEnabledDown(ePAUSEPAGE_CHARACTERS, items[cur].link[eITEMLINK_RIGHT], cur);
				break;
			}
			p = &items[n];
		}
		pg[ePAUSEPAGE_CHARACTERS].selection = n;
		break;
	}
	case ePAUSEPAGE_NOTEBOOK: {
		RoboyMenuPage * pg;
		int sel;
		int count;
		this->ShowStageGoals(0, 0, FALSE);
		count = this->pages[this->page].count;
		pg = &this->pages[this->page];
		sel = pg->selection + 1;
		if (sel >= count) {
			sel = 0;
		}
		while (!this->items[this->page][sel].enabled) {
			if (++sel >= count) {
				sel = 0;
			}
		}
		pg->selection = sel;
		this->ShowStageGoals(this->items[this->page][sel].id, this->items[this->page][sel].value, TRUE);
		playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
		return;
	}
	}
	playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR2, NULL);
}

// Address: 0x00079740
// Status: matching
// Reads the active controller as CRoboyMenuFull::PollController does; the triggers change the map.
void CPauseScreen::ReadInput() {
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
		this->MoveCursorUp();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		if (++this->timers[eREPEAT_UP].count > this->timers[eREPEAT_UP].delay) {
			this->MoveCursorUp();
			this->timers[eREPEAT_UP].count = 0;
			if (--this->timers[eREPEAT_UP].delay < 10) {
				this->timers[eREPEAT_UP].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_UP].count = 0;
		this->timers[eREPEAT_UP].delay = 15;
	}
	if (g_activeControllerInput.lStickY <= -0.5f) {
		if (this->timers[eREPEAT_STICKUP].count == -1) {
			this->timers[eREPEAT_STICKUP].count = 0;
			this->MoveCursorUp();
			return;
		}
		if (++this->timers[eREPEAT_STICKUP].count > this->timers[eREPEAT_STICKUP].delay) {
			this->MoveCursorUp();
			this->timers[eREPEAT_STICKUP].count = 0;
			if (--this->timers[eREPEAT_STICKUP].delay < 10) {
				this->timers[eREPEAT_STICKUP].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_STICKUP].count = -1;
		this->timers[eREPEAT_STICKUP].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_DOWN) {
		this->MoveCursorDown();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		if (++this->timers[eREPEAT_DOWN].count > this->timers[eREPEAT_DOWN].delay) {
			this->MoveCursorDown();
			this->timers[eREPEAT_DOWN].count = 0;
			if (--this->timers[eREPEAT_DOWN].delay < 10) {
				this->timers[eREPEAT_DOWN].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_DOWN].count = 0;
		this->timers[eREPEAT_DOWN].delay = 15;
	}
	if (g_activeControllerInput.lStickY >= 0.5f) {
		if (this->timers[eREPEAT_STICKDOWN].count == -1) {
			this->timers[eREPEAT_STICKDOWN].count = 0;
			this->MoveCursorDown();
			return;
		}
		if (++this->timers[eREPEAT_STICKDOWN].count > this->timers[eREPEAT_STICKDOWN].delay) {
			this->MoveCursorDown();
			this->timers[eREPEAT_STICKDOWN].count = 0;
			if (--this->timers[eREPEAT_STICKDOWN].delay < 10) {
				this->timers[eREPEAT_STICKDOWN].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_STICKDOWN].count = -1;
		this->timers[eREPEAT_STICKDOWN].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
		this->MoveCursorLeft();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		if (++this->timers[eREPEAT_LEFT].count > this->timers[eREPEAT_LEFT].delay) {
			this->MoveCursorLeft();
			this->timers[eREPEAT_LEFT].count = 0;
			if (--this->timers[eREPEAT_LEFT].delay < 10) {
				this->timers[eREPEAT_LEFT].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_LEFT].count = 0;
		this->timers[eREPEAT_LEFT].delay = 15;
	}
	if (g_activeControllerInput.lStickX <= -0.5f) {
		if (this->timers[eREPEAT_STICKLEFT].count == -1) {
			this->timers[eREPEAT_STICKLEFT].count = 0;
			this->MoveCursorLeft();
			return;
		}
		if (++this->timers[eREPEAT_STICKLEFT].count > this->timers[eREPEAT_STICKLEFT].delay) {
			this->MoveCursorLeft();
			this->timers[eREPEAT_STICKLEFT].count = 0;
			if (--this->timers[eREPEAT_STICKLEFT].delay < 10) {
				this->timers[eREPEAT_STICKLEFT].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_STICKLEFT].count = -1;
		this->timers[eREPEAT_STICKLEFT].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
		this->MoveCursorRight();
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		if (++this->timers[eREPEAT_RIGHT].count > this->timers[eREPEAT_RIGHT].delay) {
			this->MoveCursorRight();
			this->timers[eREPEAT_RIGHT].count = 0;
			if (--this->timers[eREPEAT_RIGHT].delay < 10) {
				this->timers[eREPEAT_RIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_RIGHT].count = 0;
		this->timers[eREPEAT_RIGHT].delay = 15;
	}
	if (g_activeControllerInput.lStickX >= 0.5f) {
		if (this->timers[eREPEAT_STICKRIGHT].count == -1) {
			this->timers[eREPEAT_STICKRIGHT].count = 0;
			this->MoveCursorRight();
			return;
		}
		if (++this->timers[eREPEAT_STICKRIGHT].count > this->timers[eREPEAT_STICKRIGHT].delay) {
			this->MoveCursorRight();
			this->timers[eREPEAT_STICKRIGHT].count = 0;
			if (--this->timers[eREPEAT_STICKRIGHT].delay < 10) {
				this->timers[eREPEAT_STICKRIGHT].delay = 10;
			}
			return;
		}
	} else {
		this->timers[eREPEAT_STICKRIGHT].count = -1;
		this->timers[eREPEAT_STICKRIGHT].delay = 15;
	}

	if (g_activeControllerInput.pressedButtonMask & ePAD_LTRIGGER) {
		this->PreviousMap();
		return;
	}
	if (g_activeControllerInput.pressedButtonMask & ePAD_RTRIGGER) {
		this->NextMap();
	}
}

// Address: 0x0020D240
char * g_retryPrompts[5] = {
	"\203\212\203g\203\211\203C\202\267\202\351\201H",
	"Retry?",
	"Retry?",
	"Retry?",
	"Retry?"
};

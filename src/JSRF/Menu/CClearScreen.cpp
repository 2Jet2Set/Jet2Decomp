/* JSRF Decompilation: JSRF/Menu/CClearScreen.cpp
CClearScreen, the clear screen of a test run.
*/

#include "CClearScreen.hpp"
#include "../Mission/MissionClock.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "../SharedTables.hpp"

// Fills a 0x118-byte block from the mission (id 9); the block is left as it was
// when there is no mission (the constructor reads it anyway).
#include "../Mission/MissionStats.hpp"
#include "../Input/PadHost.hpp"
void FillPauseSummary(struct MissionStats * out);
BOOL AllFlagsTaken();
UINT PlayerFlagCount(UINT playerIndex);
DWORD StageIndex(DWORD dwStageId);
BOOL IsMessageBoxAbsent();
void showReconnectNMessage(UINT controllerId);
void SetMenuOpen(UINT val);
void __cdecl SetClockHidden(struct CMissionClock * clock, BOOL hidden);
void __cdecl SetBarsTarget(int target);
void SetBarsFrames(float frames);

extern CSysTagManager g_lpTagManager;
extern DWORD g_dwTestRunStageIndices[4][14];

// Address: 0x00072BA0
// Status: matching
// Hands the pad to the CMissionOverlay once (SetPadAction and ConfirmPad with this
// actor id and padId) and remembers it in statusFlags.
void CClearScreen::ConfirmPad() {
	if (!(this->statusFlags & eCLEARSTATUS_PADGIVENBACK)) {
		CMissionOverlay * child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		if (child != NULL) {
			child->SetPadAction(this->m_ActID, this->padId);
			child->ConfirmPad(this->m_ActID, this->padId);
			this->statusFlags |= eCLEARSTATUS_PADGIVENBACK;
		}
	}
}

// Address: 0x00072C00
// Status: matching
// Starts what follows state current and returns its state: 1 the bars, 2 and 3 the captions, 4 the rank, 5 to
// 10 the lines of the result (time, score, stamina, cans, items, total), 0xB and 0xC the rank roulette, 0xD
// and 0xE the counters. After the last comes 0x10, which waits for A, or with option 0x8000 0x11, which gives
// the pad back.
UINT CClearScreen::NextState(UINT current) {
	UINT state = eCLEARSTATE_START;
	UINT kind = eCAPTION_CLEARED;
	int extra = -1;
	switch (current) {
	case eCLEARSTATE_START:
		if (this->options & eCLEAROPTION_BARS) {
			state = eCLEARSTATE_BARS;
			SetBarsTarget(state);
			if (this->options & eCLEAROPTION_BARSATONCE) {
				SetBarsFrames(1.0f);
			} else {
				SetBarsFrames(60.0f);
			}
			break;
		}
		if (this->options & eCLEAROPTION_YOUWIN) {
			kind = eCAPTION_YOUWIN;
		} else if (this->options & eCLEAROPTION_FINISH) {
			kind = eCAPTION_FINISH;
			extra = 0xB4;
		} else if (this->options & eCLEAROPTION_GRAFFITICLEARED) {
			kind = eCAPTION_GRAFFITICLEARED;
		} else if (this->options & eCLEAROPTION_GRAFFITICOMPLETE) {
			kind = eCAPTION_GRAFFITICOMPLETE;
		} else if (this->options & eCLEAROPTION_GAMESET) {
			kind = eCAPTION_GAMESET;
		} else if (this->options & eCLEAROPTION_TIMEUP) {
			kind = eCAPTION_TIMEUP;
		} else if (this->options & eCLEAROPTION_PERFECT) {
			kind = eCAPTION_PERFECT;
		}
		new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, kind, &this->childReady, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFCLEARSCREEN, extra);
		state = eCLEARSTATE_CAPTION;
		break;
	case eCLEARSTATE_BARS:
		if (this->options & eCLEAROPTION_YOUWIN) {
			kind = eCAPTION_YOUWIN;
		} else if (this->options & eCLEAROPTION_FINISH) {
			kind = eCAPTION_FINISH;
			extra = 0xB4;
		} else if (this->options & eCLEAROPTION_GRAFFITICLEARED) {
			kind = eCAPTION_GRAFFITICLEARED;
		} else if (this->options & eCLEAROPTION_GRAFFITICOMPLETE) {
			kind = eCAPTION_GRAFFITICOMPLETE;
		} else if (this->options & eCLEAROPTION_GAMESET) {
			kind = eCAPTION_GAMESET;
		} else if (this->options & eCLEAROPTION_TIMEUP) {
			kind = eCAPTION_TIMEUP;
		} else if (this->options & eCLEAROPTION_PERFECT) {
			kind = eCAPTION_PERFECT;
		}
		new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, kind, &this->childReady, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFCLEARSCREEN, extra);
		state = eCLEARSTATE_CAPTION;
		break;
	case eCLEARSTATE_CAPTION:
		if (this->options & eCLEAROPTION_STAGENAME) {
			new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, this->stageIndex + eCAPTION_STAGENAME, &this->childReady, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFCLEARSCREEN, -1);
			state = eCLEARSTATE_STAGENAME;
		} else if (this->options & eCLEAROPTION_RANK) {
			this->childReady = 0;
			new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, this->rank + eCAPTION_1ST - 1, &this->childReady, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFCLEARSCREEN, -1);
			state = eCLEARSTATE_RANK;
		} else if (this->options & eCLEAROPTION_TIME) {
			this->revealFlags |= eCLEARREVEAL_TIME;
			state = eCLEARSTATE_TIME;
			SetClockHidden((CMissionClock *)(g_lpActMan->GetAction((eACTID)this->clockId)), 0);
		} else if (this->options & eCLEAROPTION_SCORE) {
			this->revealFlags |= eCLEARREVEAL_SCORE;
			state = eCLEARSTATE_SCORE;
		} else if (this->options & eCLEAROPTION_STAMINA) {
			this->revealFlags |= eCLEARREVEAL_STAMINA;
			state = eCLEARSTATE_STAMINA;
		} else if (this->options & eCLEAROPTION_CANS) {
			this->revealFlags |= eCLEARREVEAL_CANS;
			state = eCLEARSTATE_CANS;
		} else if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else if (this->options & eCLEAROPTION_TAGCOUNTS) {
			if (this->childIds[1] != 0) {
				CActBase * old = g_lpActMan->GetAction(this->childIds[1]);
				if (old != NULL) {
					old->SetDelete(old);
					old->SetDeleteChild(old->m_lpChild);
				}
			}
			this->childIds[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CResultCounters(this, this->childIds[1], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), 1, 0);
			state = eCLEARSTATE_TAGCOUNTS;
		} else if (this->options & eCLEAROPTION_FLAGCOUNTS) {
			if (this->childIds[1] != 0) {
				CActBase * old = g_lpActMan->GetAction(this->childIds[1]);
				if (old != NULL) {
					old->SetDelete(old);
					old->SetDeleteChild(old->m_lpChild);
				}
			}
			this->childIds[1] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CResultCounters(this, this->childIds[1], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), 0, 0);
			state = eCLEARSTATE_FLAGCOUNTS;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_RANK:
		if (this->options & eCLEAROPTION_TIME) {
			this->revealFlags |= eCLEARREVEAL_TIME;
			state = eCLEARSTATE_TIME;
			SetClockHidden((CMissionClock *)(g_lpActMan->GetAction((eACTID)this->clockId)), 0);
		} else if (this->options & eCLEAROPTION_SCORE) {
			this->revealFlags |= eCLEARREVEAL_SCORE;
			state = eCLEARSTATE_SCORE;
		} else if (this->options & eCLEAROPTION_STAMINA) {
			this->revealFlags |= eCLEARREVEAL_STAMINA;
			state = eCLEARSTATE_STAMINA;
		} else if (this->options & eCLEAROPTION_CANS) {
			this->revealFlags |= eCLEARREVEAL_CANS;
			state = eCLEARSTATE_CANS;
		} else if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_TIME:
		if (this->options & eCLEAROPTION_SCORE) {
			this->revealFlags |= eCLEARREVEAL_SCORE;
			state = eCLEARSTATE_SCORE;
		} else if (this->options & eCLEAROPTION_STAMINA) {
			this->revealFlags |= eCLEARREVEAL_STAMINA;
			state = eCLEARSTATE_STAMINA;
		} else if (this->options & eCLEAROPTION_CANS) {
			this->revealFlags |= eCLEARREVEAL_CANS;
			state = eCLEARSTATE_CANS;
		} else if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else if (this->options & eCLEAROPTION_TIMERANK) {
			if (this->childIds[0] != 0) {
				CActBase * old = g_lpActMan->GetAction(this->childIds[0]);
				if (old != NULL) {
					old->SetDelete(old);
					old->SetDeleteChild(old->m_lpChild);
				}
			}
			this->childIds[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CRankRoulette(this, this->childIds[0], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->timeRank, 1);
			state = eCLEARSTATE_TIMERANK;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_SCORE:
		if (this->options & eCLEAROPTION_STAMINA) {
			this->revealFlags |= eCLEARREVEAL_STAMINA;
			state = eCLEARSTATE_STAMINA;
		} else if (this->options & eCLEAROPTION_CANS) {
			this->revealFlags |= eCLEARREVEAL_CANS;
			state = eCLEARSTATE_CANS;
		} else if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_STAMINA:
		if (this->options & eCLEAROPTION_CANS) {
			this->revealFlags |= eCLEARREVEAL_CANS;
			state = eCLEARSTATE_CANS;
		} else if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_CANS:
		if (this->options & eCLEAROPTION_ITEMS) {
			this->revealFlags |= eCLEARREVEAL_ITEMS;
			state = eCLEARSTATE_ITEMS;
		} else if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_ITEMS:
		if (this->options & eCLEAROPTION_TOTAL) {
			this->revealFlags |= eCLEARREVEAL_TOTAL;
			state = eCLEARSTATE_TOTAL;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_TOTAL:
		if (this->options & eCLEAROPTION_SCORERANK) {
			if (this->childIds[0] != 0) {
				CActBase * old = g_lpActMan->GetAction(this->childIds[0]);
				if (old != NULL) {
					old->SetDelete(old);
					old->SetDeleteChild(old->m_lpChild);
				}
			}
			this->childIds[0] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CRankRoulette(this, this->childIds[0], (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->scoreRank, 1);
			state = eCLEARSTATE_SCORERANK;
		} else {
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				state = eCLEARSTATE_WAITSFORA;
			} else {
				state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
			}
		}
		break;
	case eCLEARSTATE_STAGENAME:
	case eCLEARSTATE_SKIPPED:
		if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
			this->frameCount = 0;
			state = eCLEARSTATE_WAITSFORA;
		} else {
			state = eCLEARSTATE_PADGIVENBACK;
			this->ConfirmPad();
		}
		break;
	case eCLEARSTATE_WAITSFORA:
		state = eCLEARSTATE_OVER;
	}
	return state;
}

// Address: 0x000732A0
// Status: matching
// Called by the mission window that made the screen, to close it with its children.
void CClearScreen::Close() {
	this->statusFlags |= eCLEARSTATUS_CLOSEDBYOWNER;
	SetDelete(this);
	SetDeleteChild(this->m_lpChild);
}

// Address: 0x000732D0
// Status: matching
// Whether exactly one of the four players has a flag (clear type 4) or a tag (clear type 5) and that player's
// character is charId. With type 5 it is FALSE while tags are left.
BOOL CClearScreen::IsOnlyPlayerCounted(int clearType, int charId) {
	UINT counts[4];
	int ids[4];
	MissionStats info;
	switch (clearType) {
	case eMISSIONTYPE_TAGS:
		FillPauseSummary(&info);
		if (info.totalTags > info.finishedTags) {
			return FALSE;
		}
		break;
	case eMISSIONTYPE_FLAGS:
		if (!AllFlagsTaken()) {
			return FALSE;
		}
		break;
	}
	int active = 0;
	for (int player = 0; player < 4; player++) {
		CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(eACTID_PLAYERINPUT_MIN + player));
		if (state != NULL) {
			CPlayer * p = (CPlayer *)g_lpActMan->GetAction(state->childActID);
			if (p != NULL) {
				ids[player] = p->charID;
				switch (clearType) {
				case eMISSIONTYPE_TAGS:
					counts[player] = g_lpTagManager.countTagsByPlayer(player, 0);
					break;
				case eMISSIONTYPE_FLAGS:
					counts[player] = PlayerFlagCount(player);
					break;
				}
				if ((int)counts[player] > 0) {
					active++;
				}
			} else {
				ids[player] = -1;
				counts[player] = 0;
			}
		}
	}
	if (active != 1) {
		return FALSE;
	}
	for (int n = 0; n < 4; n++) {
		if (ids[n] >= 0 && (int)counts[n] > 0 && charId == ids[n]) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x000733F0
// Status: matching
// Index of the stage in the test-run table (clear types 9 and above); also
// stores the stage id of the mission.
DWORD CClearScreen::FindStageIndex() {
	CMission * mssn = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
	if (mssn != NULL) {
		this->stageId = mssn->stageId;
		if (this->clearType >= eMISSIONTYPE_JETGRAFFITI) {
			return g_dwTestRunStageIndices[this->clearType - eMISSIONTYPE_JETGRAFFITI][StageIndex(this->stageId)];
		}
	}
	return 0;
}

// Address: 0x00073440
// Status: matching
// Enters the result in the save data with the date and the character of the first player.
void CClearScreen::AddPlayerHighScore() {
	SYSTEMTIME time;
	STestRunScoreUnpacked highScore;
	GetLocalTime(&time);
	highScore.m_Character = (ePLAYERCHARID)g_lpActMan->GetGlobal(eGLOBAL_CHARID_P1);
	int clear = this->clearType;
	switch (clear) {
	case eMISSIONTYPE_JETGRAFFITI:
	case eMISSIONTYPE_JETDASH:
	case eMISSIONTYPE_JETFLAG:
		highScore.m_dwScore = this->finishTime;
		break;
	case eMISSIONTYPE_JETTECH:
		highScore.m_dwScore = this->totalScore;
	}
	highScore.m_dwScoreRank = this->scoreRank;
	highScore.m_dwTimeRank = this->timeRank;
	highScore.m_dwYear = time.wYear;
	highScore.m_dwMonth = time.wMonth;
	highScore.m_dwDay = time.wDay;
	highScore.m_dwHour = time.wHour;
	highScore.m_dwMinute = time.wMinute;
	highScore.m_dwSecond = time.wSecond;
	g_SaveData.AddHighScore(this->stageId, (eTESTRUN)(clear - eMISSIONTYPE_JETGRAFFITI), &highScore);
}

// Address: 0x00073500
// Status: matching
// Takes the result from the player of the window that made it (without one, a sample result) and rates it by
// the tables of the stage. info stays unset when there is no mission.
CClearScreen::CClearScreen(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, eACTID windowId, UINT flags) :
	CActBase(lpParent, ActID, Flags), ownerId(windowId) {
	MissionStats info;
	this->options = flags;
	this->originalOptions = flags;
	FillPauseSummary(&info);
	this->clearType = (info.pauseOptions != NULL) ? info.pauseOptions->missionKind : 0;
	this->scoreIndex = this->FindStageIndex();
	int param = 0;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	CActBase * camera;
	CPlayer * player;
	if (owner != NULL
		&& (camera = g_lpActMan->GetAction(owner->cameraId)) != NULL
		&& (player = (CPlayer *)camera->m_lpParent) != NULL) {
		this->finishTime = player->finishTime;
		this->playerScore = player->score;
		this->staminaBonus = player->stamina;
		this->cansBonus = player->cans;
		this->itemBonus = (player->heldItem == ITEM_NONE) ? 0 : 300;
		this->controllerId = owner->controller;
		this->padId = owner->pad;
		this->rank = player->rank;
		param = player->charID;
	} else {
		this->finishTime = 0;
		this->playerScore = 0xA28;
		this->staminaBonus = 0x4D8;
		this->cansBonus = 0x514;
		this->itemBonus = 300;
		this->controllerId = 0;
		this->padId = -1;
	}
	this->finishTimeTimes10 = this->finishTime * 10;
	this->statusFlags = 0;
	this->state = eCLEARSTATE_START;
	this->frameCount = 0;
	this->totalScore = this->playerScore;
	this->scoreRank = 0;
	this->timeRank = 0;
	switch (this->clearType) {
	case eMISSIONTYPE_JETGRAFFITI:
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[0][this->scoreIndex]) {
			this->timeRank = 1;
		}
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[1][this->scoreIndex]) {
			this->timeRank = 2;
		}
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[2][this->scoreIndex]) {
			this->timeRank = 3;
		}
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[3][this->scoreIndex]) {
			this->timeRank = 4;
		}
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[4][this->scoreIndex]) {
			this->timeRank = 5;
		}
		if (this->finishTime <= g_dwJetGraffitiScoresPerStage[5][this->scoreIndex]) {
			this->timeRank = 6;
		}
		if (this->timeRank > 5) {
			this->timeRank = 5;
		}
		this->AddPlayerHighScore();
		break;
	case eMISSIONTYPE_JETTECH:
		if (this->totalScore >= g_dwJetTechScoresPerStage[0][this->scoreIndex]) {
			this->scoreRank = 0;
		}
		if (this->totalScore >= g_dwJetTechScoresPerStage[1][this->scoreIndex]) {
			this->scoreRank = 1;
		}
		if (this->totalScore >= g_dwJetTechScoresPerStage[2][this->scoreIndex]) {
			this->scoreRank = 2;
		}
		if (this->totalScore >= g_dwJetTechScoresPerStage[3][this->scoreIndex]) {
			this->scoreRank = 3;
		}
		if (this->totalScore >= g_dwJetTechScoresPerStage[4][this->scoreIndex]) {
			this->scoreRank = 4;
		}
		if (this->totalScore >= g_dwJetTechScoresPerStage[5][this->scoreIndex]) {
			this->scoreRank = 5;
		}
		this->AddPlayerHighScore();
		break;
	case eMISSIONTYPE_JETDASH:
		if (this->finishTime <= g_dwJetDashScoresPerStage[0][this->scoreIndex]) {
			this->timeRank = 1;
		}
		if (this->finishTime <= g_dwJetDashScoresPerStage[1][this->scoreIndex]) {
			this->timeRank = 2;
		}
		if (this->finishTime <= g_dwJetDashScoresPerStage[2][this->scoreIndex]) {
			this->timeRank = 3;
		}
		if (this->finishTime <= g_dwJetDashScoresPerStage[3][this->scoreIndex]) {
			this->timeRank = 4;
		}
		if (this->finishTime <= g_dwJetDashScoresPerStage[4][this->scoreIndex]) {
			this->timeRank = 5;
		}
		if (this->finishTime <= g_dwJetDashScoresPerStage[5][this->scoreIndex]) {
			this->timeRank = 6;
		}
		if (this->timeRank > 5) {
			this->timeRank = 5;
		}
		this->AddPlayerHighScore();
		break;
	case eMISSIONTYPE_JETFLAG:
		if (this->finishTime <= g_dwJetFlagScoresPerStage[0][this->scoreIndex]) {
			this->timeRank = 1;
		}
		if (this->finishTime <= g_dwJetFlagScoresPerStage[1][this->scoreIndex]) {
			this->timeRank = 2;
		}
		if (this->finishTime <= g_dwJetFlagScoresPerStage[2][this->scoreIndex]) {
			this->timeRank = 3;
		}
		if (this->finishTime <= g_dwJetFlagScoresPerStage[3][this->scoreIndex]) {
			this->timeRank = 4;
		}
		if (this->finishTime <= g_dwJetFlagScoresPerStage[4][this->scoreIndex]) {
			this->timeRank = 5;
		}
		if (this->finishTime <= g_dwJetFlagScoresPerStage[5][this->scoreIndex]) {
			this->timeRank = 6;
		}
		if (this->timeRank > 5) {
			this->timeRank = 5;
		}
		this->AddPlayerHighScore();
		break;
	case eMISSIONTYPE_FLAGS:
	case eMISSIONTYPE_TAGS:
		if (!(this->options & (eCLEAROPTION_TAGCOUNTS | eCLEAROPTION_FLAGCOUNTS)) && this->IsOnlyPlayerCounted(this->clearType, param)) {
			this->options = (this->options &
			                 ~(eCLEAROPTION_FINISH | eCLEAROPTION_GAMESET | eCLEAROPTION_CLEARED | eCLEAROPTION_YOUWIN |
			                   eCLEAROPTION_TIMEUP | eCLEAROPTION_GRAFFITICLEARED | eCLEAROPTION_GRAFFITICOMPLETE)) | eCLEAROPTION_PERFECT;
		}
	}
	if (this->finishTime == 0 && (this->originalOptions & eCLEAROPTION_GIVESPADBACK)) {
		this->options &= ~eCLEAROPTION_TIME;
	}
	if ((this->options & eCLEAROPTION_BARS)
		&& g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) == 1
		&& g_lpActMan->GetAction(eACTID_SCREENBARS) == NULL) {
		new CScreenBars(this, eACTID_SCREENBARS, eACTFLAG_SORTED2, 0, 4.0f, 0);
	}
	if (this->options & eCLEAROPTION_TOTAL) {
		new CTotalCounter(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, 2, this->totalScore, 1, &this->childReady);
	}
	this->clockId = g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
	if (!(this->options & eCLEAROPTION_LARGECLOCK)) {
		DWORD flag = 0;
		if (this->options & eCLEAROPTION_CLOCKINWINDOW) {
			flag = CMissionClock::IN_WINDOW;
		}
		new CMissionClock(this, (eACTID)this->clockId, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->finishTime, CMissionClock::KIND_RESULT, this->finishTime / 100, this->ownerId, flag);
	} else {
		new CMissionClock(this, (eACTID)this->clockId, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_AFTERSORTED2), this->finishTime, CMissionClock::KIND_LARGE_RESULT, this->finishTime / 100, this->ownerId, 0);
	}
	SetClockHidden((CMissionClock *)(g_lpActMan->GetAction((eACTID)this->clockId)), TRUE);
	SetMenuOpen(1);
	for (int i = 0; i < 2; i++) {
		this->childIds[i] = (eACTID)0;
	}
	this->stageIndex = 0;
	CMission * mssn = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
	if (mssn != NULL) {
		this->stageIndex = StageIndex(mssn->stageId);
	}
}

// Address: 0x00073AD0
// Status: matching
// Closes the creator object and the children the screen made.
CClearScreen::~CClearScreen() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner != NULL && !(this->statusFlags & eCLEARSTATUS_CLOSEDBYOWNER)) {
		owner->ForgetPart(0x12);
		owner->windowFlags |= CMissionWindow::WINDOW_CLEAR_SCREEN_GONE;
	}
	CActBase * act = g_lpActMan->GetAction(eACTID_SCREENBARS);
	if (act != NULL) {
		act->SetDelete(act);
		act->SetDeleteChild(act->m_lpChild);
	}
	for (int i = 0; i < 2; i++) {
		if (this->childIds[i] != 0) {
			act = g_lpActMan->GetAction(this->childIds[i]);
			if (act != NULL) {
				act->SetDelete(act);
				act->SetDeleteChild(act->m_lpChild);
			}
		}
	}
	if ((this->options & eCLEAROPTION_GIVESPADBACK) && !(this->statusFlags & eCLEARSTATUS_PADGIVENBACK)) {
		CMissionOverlay * child = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
		if (child != NULL) {
			child->SetPadAction(this->m_ActID, this->padId);
			child->ConfirmPad(this->m_ActID, this->padId);
			this->statusFlags |= eCLEARSTATUS_PADGIVENBACK;
		}
	}
	SetMenuOpen(0);
}

// Address: 0x00073C20
// Status: matching
// Runs the screen while its pad is connected; the states are those of NextState. A skips to the end of the
// lines and counters.
void CClearScreen::Exec0Default() {
	if (IsMessageBoxAbsent()) {
		if (g_inputs[this->controllerId].connected == 0) {
			showReconnectNMessage(this->controllerId);
			return;
		}
		CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
		if (owner != NULL) {
			owner->CloseWindow();
		}
		switch (this->state) {
		case eCLEARSTATE_START:
			this->frameCount = 0;
			this->revealFlags = 0;
			this->state = this->NextState(eCLEARSTATE_START);
		case eCLEARSTATE_BARS:
			this->frameCount++;
			if (!(this->options & eCLEAROPTION_BARSATONCE)) {
				if (this->frameCount > 0x3C) {
					this->frameCount = 0;
					this->revealFlags |= eCLEARREVEAL_BARSDONE;
					this->state = this->NextState(this->state);
					return;
				}
				break;
			} else {
				this->revealFlags |= eCLEARREVEAL_BARSDONE;
				this->frameCount = 0;
				this->state = this->NextState(this->state);
				return;
			}
		case eCLEARSTATE_CAPTION:
			if (this->childReady == 1) {
				this->state = this->NextState(eCLEARSTATE_CAPTION);
				return;
			}
			break;
		case eCLEARSTATE_STAGENAME:
			if (this->childReady == 1) {
				this->state = this->NextState(eCLEARSTATE_STAGENAME);
				return;
			}
			break;
		case eCLEARSTATE_RANK:
			if (this->childReady == 1) {
				this->state = this->NextState(eCLEARSTATE_RANK);
				return;
			}
			break;
		case eCLEARSTATE_TIME:
			this->state = this->NextState(eCLEARSTATE_TIME);
			return;
		case eCLEARSTATE_STAMINA:
			if (this->revealFlags & eCLEARREVEAL_STAMINADONE) {
				this->totalScore += this->staminaBonus;
				this->state = this->NextState(eCLEARSTATE_STAMINA);
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		case eCLEARSTATE_SCORE:
			if (this->revealFlags & eCLEARREVEAL_SCOREDONE) {
				this->totalScore += this->playerScore;
				this->state = this->NextState(eCLEARSTATE_SCORE);
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		case eCLEARSTATE_ITEMS:
			if (this->revealFlags & eCLEARREVEAL_ITEMSDONE) {
				this->totalScore += this->itemBonus;
				this->state = this->NextState(eCLEARSTATE_ITEMS);
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		case eCLEARSTATE_CANS:
			if (this->revealFlags & eCLEARREVEAL_CANSDONE) {
				this->totalScore += this->cansBonus;
				this->state = this->NextState(eCLEARSTATE_CANS);
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		case eCLEARSTATE_TOTAL:
			if (this->revealFlags & eCLEARREVEAL_TOTALDONE) {
				this->state = this->NextState(eCLEARSTATE_TOTAL);
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		case eCLEARSTATE_TIMERANK:
		case eCLEARSTATE_SCORERANK: {
			CRankRoulette * a = (CRankRoulette *)g_lpActMan->GetAction(this->childIds[0]);
			if (a != NULL) {
				if (a->IsRankShown()) {
					if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
						this->frameCount = 0;
						this->state = eCLEARSTATE_WAITSFORA;
					} else {
						this->state = eCLEARSTATE_PADGIVENBACK;
						this->ConfirmPad();
					}
				}
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		}
		case eCLEARSTATE_TAGCOUNTS:
		case eCLEARSTATE_FLAGCOUNTS: {
			CResultCounters * b = (CResultCounters *)g_lpActMan->GetAction(this->childIds[1]);
			if (b != NULL) {
				if (b->IsFinished()) {
					if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
						this->frameCount = 0;
						this->state = eCLEARSTATE_WAITSFORA;
					} else {
						this->state = eCLEARSTATE_PADGIVENBACK;
						this->ConfirmPad();
					}
				}
			}
			if (this->IsAPressed() == 1) {
				this->FinishChildren();
				this->state = eCLEARSTATE_SKIPPED;
				return;
			}
			break;
		}
		case eCLEARSTATE_SKIPPED:
			if (this->options & eCLEAROPTION_TOTAL) {
				if (!(this->revealFlags & eCLEARREVEAL_TOTALDONE)) {
					break;
				}
				if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
					this->frameCount = 0;
					this->state = eCLEARSTATE_WAITSFORA;
					return;
				}
				this->state = eCLEARSTATE_PADGIVENBACK;
				this->ConfirmPad();
				return;
			}
			if (!(this->options & eCLEAROPTION_GIVESPADBACK)) {
				this->frameCount = 0;
				this->state = eCLEARSTATE_WAITSFORA;
				return;
			}
			this->state = eCLEARSTATE_PADGIVENBACK;
			this->ConfirmPad();
			return;
		case eCLEARSTATE_WAITSFORA:
			this->frameCount++;
			if ((this->options & eCLEAROPTION_CLOSESITSELF) && this->frameCount > 300 && owner != NULL) {
				this->state = eCLEARSTATE_OVER;
				return;
			}
			if (!(this->options & eCLEAROPTION_NOBUTTON) && this->IsAPressed() == 1 && owner != NULL) {
				this->state = eCLEARSTATE_OVER;
				return;
			}
			break;
		case eCLEARSTATE_OVER:
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	}
}

// Address: 0x00074080
// Status: matching
// CClearScreen::`scalar_deleting_destructor', generated with the vtable.

inline void CClearScreen::Exec0Event() {
	this->Exec0Default();
}

inline void CClearScreen::DrawListEvent(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CClearScreen::Exec0CoveredPause() {
	this->Exec0Default();
}

inline void CClearScreen::DrawListCoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x0020CE40
DWORD g_dwTestRunStageIndices[4][14] = { { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0, 0xb, 0xc }, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0, 0xb, 0xc }, { 0, 0, 1, 0, 0, 0, 2, 3, 0, 0, 4, 0, 5, 0 }, { 0, 0, 0, 1, 2, 3, 0, 0, 4, 5, 0, 0, 0, 6 } };

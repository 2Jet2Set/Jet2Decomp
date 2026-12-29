/* JSRF Decompilation: JSRF/Menu/RoboyMenuFull.cpp
CRoboyMenuFull, the full garage menu, and resetHighScores. Its input is in Input/RoboyMenuInput.cpp.
*/

#include <string.h>
#include "RoboyMenuFull.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Files/Files.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x00075A30
// Status: matching
CRoboyMenuFull::CRoboyMenuFull(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CDrawBase(lpParent, ActID, ActFlag) {
	LightSettings light;
	int i;

	this->inputEnabled = TRUE;
	this->state = STATE_NEW;
	g_lpActMan->SetGlobal(eGLOBAL_ROBOYMENUCLOSED, 0);
	this->inGarage = g_lpActMan->GetGlobal(eGLOBAL_ROBOYINGARAGE);
	if (g_lpActMan->GetGlobal(eGLOBAL_ROBOYINGARAGE) == 0) {
		this->file = (RoboyMenuRecord *)FileGet(eFILETYPE_MAP, 0, eMAPDATA_TABLE, 6);
	} else {
		this->file = (RoboyMenuRecord *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_TABLE, 0);
	}
	this->pages = g_roboyMenuPages;
	memset(this->items, 0, sizeof(this->items));
	this->items[eROBOYPAGE_MAIN] = (RoboyMenuItem *)operator new(sizeof(g_roboyMenuRootItems));
	memcpy(this->items[eROBOYPAGE_MAIN], g_roboyMenuRootItems, sizeof(g_roboyMenuRootItems));
	this->items[eROBOYPAGE_TUTORIAL] = (RoboyMenuItem *)operator new(13 * sizeof(RoboyMenuItem));
	this->FillTutorialItems();
	this->items[eROBOYPAGE_OPTIONS] = (RoboyMenuItem *)operator new(3 * sizeof(RoboyMenuItem));
	this->FillOptionItems();
	this->songCount = 30;
	this->pages[eROBOYPAGE_MUSIC].count = 30;
	this->items[eROBOYPAGE_MUSIC] = (RoboyMenuItem *)operator new(this->songCount * sizeof(RoboyMenuItem));
	this->FillMusicItems();
	this->items[eROBOYPAGE_TESTRUNS] = (RoboyMenuItem *)operator new(4 * sizeof(RoboyMenuItem));
	this->items[eROBOYPAGE_JETGRAFFITI] = (RoboyMenuItem *)operator new(13 * sizeof(RoboyMenuItem));
	this->items[eROBOYPAGE_JETTECH] = (RoboyMenuItem *)operator new(13 * sizeof(RoboyMenuItem));
	this->items[eROBOYPAGE_JETDASH] = (RoboyMenuItem *)operator new(6 * sizeof(RoboyMenuItem));
	this->items[eROBOYPAGE_JETFLAG] = (RoboyMenuItem *)operator new(7 * sizeof(RoboyMenuItem));
	this->FillStageItems();
	this->page = g_lpActMan->GetGlobal(eGLOBAL_ROBOYPAGE);
	this->pages[this->page].selection = g_lpActMan->GetGlobal(eGLOBAL_ROBOYSELECTION);
	for (i = 0; i < 10; i++) {
		this->timers[i].count = 0;
		this->timers[i].delay = 15;
	}
	this->timers[eREPEAT_STICKUP].count = -1;
	this->timers[eREPEAT_STICKDOWN].count = -1;
	for (i = 0; i < 11; i++) {
		this->children[i] = (eACTID)0;
	}
	this->SetPageChild(this->page, TRUE);
	g_lightStack.CopyDefaultPart(&light);
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0;
	g_lightStack.SetBasePart(&light);
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
	this->m_dwZSort = 0x14;
}

// Address: 0x00074D60
// Status: matching
// Frees the item arrays; the implicit ~CDrawBase calls ~CActBase.
CRoboyMenuFull::~CRoboyMenuFull() {
	for (int i = 0; i < 17; i++) {
		if (this->items[i] != NULL) {
			operator delete(this->items[i]);
		}
	}
	g_lpActMan->SetGlobal(eGLOBAL_ROBOYMENUCLOSED, 1);
}

// Address: 0x00074DE0
// Status: matching
void CRoboyMenuFull::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		if (IsFadeOver()) {
			g_lpActMan->setCoveredPauseNextFrame(TRUE);
			SetFadeEndColour(0, 1/12.f);
			StopAllSounds();
			this->state = STATE_RUNS;
		}
		break;
	case STATE_MESSAGE:
		if (IsFadeOver()) {
			g_lpActMan->setCoveredPauseNextFrame(TRUE);
			SetFadeEndColour(0, 1/12.f);
		}
		break;
	}
}

// Address: 0x00074E50
// Status: matching
// The item under the cursor of a page.
int CRoboyMenuFull::PageSelection(int page) {
	return this->pages[page].selection;
}

inline void CRoboyMenuFull::DrawListCoveredPause(unsigned) {
	D3DRECT viewport = { 0, 0, 640, 480 };
	g_pMGameGLInterface->SetDepthBias(0);
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
	g_lpActMan->DrawChildren();
}

// Address: 0x00074E70
// Status: matching
// Id of an item, -1 for a page without items.
int CRoboyMenuFull::ItemId(int page, int item) {
	RoboyMenuItem * items = this->items[page];
	if (items != NULL) {
		return items[item].id;
	}
	return -1;
}

// Address: 0x00074EA0
// Status: matching
// Value of an item, -1 for a page without items.
int CRoboyMenuFull::ItemValue(int page, int item) {
	RoboyMenuItem * items = this->items[page];
	if (items != NULL) {
		return items[item].value;
	}
	return -1;
}

// Address: 0x00074ED0
// Status: matching
// Enabled flag of an item, FALSE for a page without items.
BOOL CRoboyMenuFull::IsItemEnabled(int page, int item) {
	RoboyMenuItem * items = this->items[page];
	if (items != NULL) {
		return items[item].enabled;
	}
	return FALSE;
}

// Address: 0x00074F00
// Status: matching
void CRoboyMenuFull::SetState(DWORD state) {
	this->state = state;
}

// Address: 0x00074F10
// Status: matching
// Makes (create) or deletes the child that draws a page.
void CRoboyMenuFull::SetPageChild(int page, BOOL create) {
	CActBase * child;
	switch (page) {
	case eROBOYPAGE_MAIN:
		if (create) {
			if (this->children[CHILD_MAIN] == 0) {
				this->children[CHILD_MAIN] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CMainPage(this, this->children[CHILD_MAIN], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_MAIN]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[CHILD_MAIN] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_TESTRUNS:
		if (create) {
			if (this->children[CHILD_TESTRUNS] == 0) {
				this->children[CHILD_TESTRUNS] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CTestRunPage(this, this->children[CHILD_TESTRUNS], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_TESTRUNS]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[CHILD_TESTRUNS] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_SYSTEM:
		if (create) {
			if (this->children[CHILD_SYSTEM] == 0) {
				this->children[CHILD_SYSTEM] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CSystemPage(this, this->children[CHILD_SYSTEM], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_SYSTEM]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[CHILD_SYSTEM] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_TUTORIAL:
		if (create) {
			if (this->children[CHILD_TUTORIAL] == 0) {
				this->children[CHILD_TUTORIAL] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CTutorialPage(this, this->children[CHILD_TUTORIAL], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_TUTORIAL]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
			this->children[CHILD_TUTORIAL] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_JETGRAFFITI:
	case eROBOYPAGE_JETTECH:
	case eROBOYPAGE_JETDASH:
	case eROBOYPAGE_JETFLAG:
		if (create) {
			if (this->children[CHILD_SCORES] == 0) {
				this->children[CHILD_SCORES] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CStageScores(this, this->children[CHILD_SCORES], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_SCORES]);
			child->SetDeleteChild(child);
			this->children[CHILD_SCORES] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_OPTIONS:
		if (create) {
			if (this->children[CHILD_OPTIONS] == 0) {
				this->children[CHILD_OPTIONS] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new COptionsPage(this, this->children[CHILD_OPTIONS], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_OPTIONS]);
			child->SetDeleteChild(child);
			this->children[CHILD_OPTIONS] = (eACTID)0;
		}
		break;
	case eROBOYPAGE_MUSIC:
		if (create) {
			if (this->children[CHILD_MUSIC] == 0) {
				this->children[CHILD_MUSIC] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CGarageMusicPage(this, this->children[CHILD_MUSIC], eACTFLAG_SORTED2);
			}
		} else {
			child = g_lpActMan->GetAction(this->children[CHILD_MUSIC]);
			child->SetDeleteChild(child);
			this->children[CHILD_MUSIC] = (eACTID)0;
		}
		break;
	}
}

// Address: 0x00075490
// Status: matching
// Items of the 13 tutorials: an item is enabled when flag
// 0x180 + n of eFLAGLIST_RIDDLETAPE is set, and its value is flag 0x1A0 + n. Any enabled item
// enables the main page's.
void CRoboyMenuFull::FillTutorialItems() {
	int i;
	if (this->items[eROBOYPAGE_TUTORIAL] != NULL) {
		for (i = 0; i < 13; i++) {
			this->items[eROBOYPAGE_TUTORIAL][i].id = i;
			this->items[eROBOYPAGE_TUTORIAL][i].page = 0;
			this->items[eROBOYPAGE_TUTORIAL][i].enabled = FALSE;
			this->items[eROBOYPAGE_TUTORIAL][i].value = -1;
		}
		for (i = 0; i < 13; i++) {
			if (g_SaveData.CheckFlagConditionUnpacked(eFLAGLIST_RIDDLETAPE, 0x1A0 + i - 0x20)) {
				this->items[eROBOYPAGE_MAIN][eROBOYITEM_TUTORIAL].enabled = TRUE;
				this->items[eROBOYPAGE_TUTORIAL][i].enabled = TRUE;
				if (g_SaveData.CheckFlagConditionUnpacked(eFLAGLIST_RIDDLETAPE, 0x1A0 + i)) {
					this->items[eROBOYPAGE_TUTORIAL][i].value = 1;
				} else {
					this->items[eROBOYPAGE_TUTORIAL][i].value = 0;
				}
			}
		}
	}
}

// Address: 0x00075560
// Status: matching
// Items of the options page: rumble, music volume and effect volume, from
// the save data. The volumes are also kept to restore them on cancel.
void CRoboyMenuFull::FillOptionItems() {
	float volMusic;
	float volSfx;
	if (this->items[eROBOYPAGE_OPTIONS] != NULL) {
		this->items[eROBOYPAGE_OPTIONS][OPTION_RUMBLE].id = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_RUMBLE].page = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_RUMBLE].enabled = TRUE;
		this->items[eROBOYPAGE_OPTIONS][OPTION_RUMBLE].value = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_MUSIC].id = 1;
		this->items[eROBOYPAGE_OPTIONS][OPTION_MUSIC].page = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_MUSIC].enabled = TRUE;
		this->items[eROBOYPAGE_OPTIONS][OPTION_MUSIC].value = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_EFFECTS].id = 2;
		this->items[eROBOYPAGE_OPTIONS][OPTION_EFFECTS].page = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_EFFECTS].enabled = TRUE;
		this->items[eROBOYPAGE_OPTIONS][OPTION_EFFECTS].value = 0;
		this->items[eROBOYPAGE_OPTIONS][OPTION_RUMBLE].value = g_SaveData.GetRumbleEnabled();
		g_SaveData.GetVolumeSettings(&volMusic, &volSfx);
		this->items[eROBOYPAGE_OPTIONS][OPTION_MUSIC].fValue = volMusic;
		this->items[eROBOYPAGE_OPTIONS][OPTION_EFFECTS].fValue = volSfx;
		this->musicVolume = volMusic;
		this->effectVolume = volSfx;
	}
}

// Address: 0x00075640
// Status: matching
// The items of the music page, the songs of the garage. The page can be opened once there is one.
void CRoboyMenuFull::FillMusicItems() {
	UINT i;
	if (this->items[eROBOYPAGE_MUSIC] != NULL) {
		for (i = 0; i < this->songCount; i++) {
			this->items[eROBOYPAGE_MUSIC][i].id = i;
			this->items[eROBOYPAGE_MUSIC][i].page = 0;
			this->items[eROBOYPAGE_MUSIC][i].enabled = TRUE;
			this->items[eROBOYPAGE_MUSIC][i].value = 0;
			this->items[eROBOYPAGE_MUSIC][i].value = i + 0x1E;
			this->items[eROBOYPAGE_MUSIC][i].enabled = TRUE;
			if (this->items[eROBOYPAGE_MUSIC][i].enabled) {
				this->items[eROBOYPAGE_MAIN][eROBOYITEM_MUSIC].enabled = TRUE;
			}
		}
	}
}

// Address: 0x000756E0
// Status: matching
// Quality: stand-in (a copy of this in a local is used for the items and this for the file)
// Items of page 6 and pages 8 to 11 (only in chapter 9): one flag per stage
// for "all souls held", then the four pages from the four runs of file
// records; an item whose stage is complete is enabled and enables item 5 of
// page 0 and its page's item of page 6.
void CRoboyMenuFull::FillStageItems() {
	BOOL complete[14];
	int i;
	CRoboyMenuFull * self = this;
	if (self->items[6] != NULL && g_SaveData.GetReturnChapterNo() == 9) {
		for (i = 0; i < 14; i++) {
			DWORD total = g_SaveData.GetTotalSoulsInStage(g_iStageIndexToId[i]);
			complete[i] = total == g_SaveData.GetHeldSoulsInStage(g_iStageIndexToId[i]);
		}
		self->items[6][0].id = 0;
		self->items[6][0].page = 8;
		self->items[6][0].enabled = FALSE;
		self->items[6][0].value = -1;
		self->items[6][1].id = 1;
		self->items[6][1].page = 9;
		self->items[6][1].enabled = FALSE;
		self->items[6][1].value = -1;
		self->items[6][2].id = 2;
		self->items[6][2].page = 10;
		self->items[6][2].enabled = FALSE;
		self->items[6][2].value = -1;
		self->items[6][3].id = 3;
		self->items[6][3].page = 11;
		self->items[6][3].enabled = FALSE;
		self->items[6][3].value = -1;
		for (i = 0; i < 13; i++) {
			self->items[8][i].id = this->file[i].stageIndex;
			self->items[8][i].page = this->file[i].page;
			self->items[8][i].enabled = FALSE;
			self->items[8][i].value = this->file[i].value;
			if (complete[this->file[i].stageIndex] == TRUE) {
				self->items[8][i].enabled = TRUE;
				self->items[0][5].enabled = TRUE;
				self->items[6][0].enabled = TRUE;
			}
		}
		for (i = 0; i < 13; i++) {
			self->items[9][i].id = this->file[i + 13].stageIndex;
			self->items[9][i].page = this->file[i + 13].page;
			self->items[9][i].enabled = FALSE;
			self->items[9][i].value = this->file[i + 13].value;
			if (complete[this->file[i + 13].stageIndex] == TRUE) {
				self->items[9][i].enabled = TRUE;
				self->items[0][5].enabled = TRUE;
				self->items[6][1].enabled = TRUE;
			}
		}
		for (i = 0; i < 6; i++) {
			self->items[10][i].id = this->file[26 + i].stageIndex;
			self->items[10][i].page = this->file[26 + i].page;
			self->items[10][i].enabled = FALSE;
			self->items[10][i].value = this->file[26 + i].value;
			if (complete[this->file[26 + i].stageIndex] == TRUE) {
				self->items[10][i].enabled = TRUE;
				self->items[0][5].enabled = TRUE;
				self->items[6][2].enabled = TRUE;
			}
		}
		for (i = 0; i < 7; i++) {
			self->items[11][i].id = this->file[i + 32].stageIndex;
			self->items[11][i].page = this->file[i + 32].page;
			self->items[11][i].enabled = FALSE;
			self->items[11][i].value = this->file[i + 32].value;
			if (complete[this->file[i + 32].stageIndex] == TRUE) {
				self->items[11][i].enabled = TRUE;
				self->items[0][5].enabled = TRUE;
				self->items[6][3].enabled = TRUE;
			}
		}
	}
}

// Address: 0x00075CE0
// Status: matching
// CRoboyMenuFull::`scalar_deleting_destructor', generated with the vtable.

inline void CRoboyMenuFull::Exec0UncoveredPause() {
	this->Exec0Default();
}

inline void CRoboyMenuFull::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}


/* JSRF Decompilation: JSRF/Menu/VersusMenu.cpp
CVersusMenu, the versus menu: its pages (the game, the characters, the tags) and the mission they lead to.
*/

#include "VersusMenu.hpp"
#include "../Effect/LightStack.hpp"

// Address: 0x00137570
// Status: matching
CVersusMenu::CVersusMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED2);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSLEFT, 1);
	new CVersusCamera(this, eACTID_VERSUSCAMERA, eACTFLAG_CAMERA);
	new CVersusModeSelect(this, eACTID_VERSUSMODESELECT, eACTFLAG_AFTERSORTED2);
	new CCharacterGrid(this, eACTID_ROBOYMENUFULL, eACTFLAG_AFTERSORTED2, 1);
	new CVersusTagSelect(this, eACTID_VERSUSTAGSELECT, eACTFLAG_AFTERSORTED2);
	LightSettings part;
	g_lightStack.CopyDefaultPart(&part);
	part.shadowColour2 = 0xFFFFFF;
	part.shadowColour1 = 0xFFFFFF;
	part.lightDirection1.x = 0.0f;
	part.lightDirection1.y = 0.0f;
	part.lightDirection1.z = 1.0f;
	part.fogEnable = 0;
	part.lightColour = 0xFFFFFF;
	part.ambient = 0;
	g_lightStack.SetPart(&part);
	g_lightStack.ApplyPartLights(0);
	SET_TEXTURE_OP(0, eTEXTUREOP_MODULATE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	this->shownPage = 0;
	this->previousPage = 0;
	this->requestedPage = 0;
	for (DWORD player = 0; player < 4; player++) {
		for (UINT type = 0; type < 5; type++) {
			g_SaveData.SetSelectedTag(player, (eTAGTYPE)type, g_dwDefaultVsTagIDs[player * 5 + type], 1);
		}
	}
}

// Address: 0x00137930
// Status: matching
// CVersusMenu::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00137950
// Status: matching
// Moves to the page asked for: 4 sets the mission and ends the menu, 5 ends it without a mission
// (eGLOBAL_VERSUSLEFT); any other page becomes the shown one. Page 0 asks for page 1.
void CVersusMenu::Exec0Default() {
	UINT request = this->requestedPage;
	if (request > 0) {
		switch (request) {
		case eVERSUSPAGE_MISSION:
			this->SetVsMission();
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSLEFT, 0);
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			return;
		case eVERSUSPAGE_LEAVE:
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSLEFT, 1);
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			return;
		}
		this->previousPage = this->shownPage;
		this->shownPage = request;
		this->requestedPage = 0;
	}
	if (this->shownPage == 0) {
		this->requestedPage = eVERSUSPAGE_GAME;
	}
}

// Address: 0x001377C0
// Status: matching
// For practice, puts the characters of the players that picked one in the first places from
// eGLOBAL_CHARID_P1 on and clears the others.
CVersusMenu::~CVersusMenu() {
	DWORD teams = g_lpActMan->GetGlobal(eGLOBAL_VERSUSTEAMS);
	if (teams >= eVERSUSTEAMS_PRACTICE1 && teams <= eVERSUSTEAMS_PRACTICE2) {
		DWORD characters[4];
		eGLOBAL global = eGLOBAL_CHARID_P1;
		DWORD * character = characters;
		for (int i = 0; i < 4; i++) {
			*character = g_lpActMan->GetGlobal(global);
			g_lpActMan->SetGlobal(global, 0xFFFFFFFF);
			character++;
			global = (eGLOBAL)(global + 1);
		}
		int j = 0;
		global = eGLOBAL_CHARID_P1;
		do {
			if ((int)characters[j] >= 0) {
				g_lpActMan->SetGlobal(global, characters[j]);
				global = (eGLOBAL)(global + 1);
			}
			j++;
		} while (j < 4);
	}
}

// Address: 0x00137890
// Status: matching
// Sets the chapter and the mission that eGLOBAL_VERSUSMISSION names (1 to 111; the first on a bad one).
void CVersusMenu::SetVsMission() {
	UINT index = g_lpActMan->GetGlobal(eGLOBAL_VERSUSMISSION) - 1;
	if (index >= 111) {
		index = 0;
	}
	g_lpActMan->SetGlobal(eGLOBAL_CHAPTER, g_VsMissionIDs[index].m_dwChapter);
	g_lpActMan->SetGlobal(eGLOBAL_MISSIONDIGITS34, g_VsMissionIDs[index].m_dwMissionDigits34);
	g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDCHAPTER, g_VsMissionIDs[index].m_dwChapter);
	g_lpActMan->SetGlobal(eGLOBAL_MENUSELECTEDMISSIONDIGITS34, g_VsMissionIDs[index].m_dwMissionDigits34);
}

// Address: 0x00137910
// Status: matching
void CVersusMenu::RequestPage(int page) {
	this->requestedPage = page;
}

// Address: 0x00137920
// Status: matching
int CVersusMenu::ShownPage() {
	return this->shownPage;
}

// Address: 0x0022CB18
SVsMissionId g_VsMissionIDs[111] = {
	{ 20, 0 },
	{ 20, 1 },
	{ 20, 2 },
	{ 20, 10 },
	{ 20, 11 },
	{ 20, 12 },
	{ 20, 20 },
	{ 20, 21 },
	{ 20, 22 },
	{ 20, 30 },
	{ 20, 40 },
	{ 20, 50 },
	{ 21, 0 },
	{ 21, 10 },
	{ 21, 20 },
	{ 21, 30 },
	{ 21, 40 },
	{ 21, 50 },
	{ 22, 0 },
	{ 22, 0 },
	{ 22, 0 },
	{ 22, 0 },
	{ 22, 0 },
	{ 22, 10 },
	{ 22, 10 },
	{ 22, 10 },
	{ 22, 10 },
	{ 22, 10 },
	{ 22, 20 },
	{ 22, 20 },
	{ 22, 20 },
	{ 22, 20 },
	{ 22, 20 },
	{ 23, 0 },
	{ 23, 1 },
	{ 23, 10 },
	{ 23, 11 },
	{ 23, 20 },
	{ 23, 21 },
	{ 24, 0 },
	{ 24, 0 },
	{ 24, 0 },
	{ 24, 0 },
	{ 24, 0 },
	{ 24, 10 },
	{ 24, 10 },
	{ 24, 10 },
	{ 24, 10 },
	{ 24, 10 },
	{ 24, 20 },
	{ 24, 20 },
	{ 24, 20 },
	{ 24, 20 },
	{ 24, 20 },
	{ 25, 0 },
	{ 25, 10 },
	{ 25, 20 },
	{ 26, 0 },
	{ 26, 0 },
	{ 26, 0 },
	{ 26, 0 },
	{ 26, 0 },
	{ 26, 10 },
	{ 26, 10 },
	{ 26, 10 },
	{ 26, 10 },
	{ 26, 10 },
	{ 26, 20 },
	{ 26, 20 },
	{ 26, 20 },
	{ 26, 20 },
	{ 26, 20 },
	{ 27, 0 },
	{ 27, 10 },
	{ 27, 20 },
	{ 28, 0 },
	{ 28, 0 },
	{ 28, 0 },
	{ 28, 0 },
	{ 28, 0 },
	{ 28, 10 },
	{ 28, 10 },
	{ 28, 10 },
	{ 28, 10 },
	{ 28, 10 },
	{ 28, 20 },
	{ 28, 20 },
	{ 28, 20 },
	{ 28, 20 },
	{ 28, 20 },
	{ 28, 30 },
	{ 28, 30 },
	{ 28, 30 },
	{ 28, 30 },
	{ 28, 30 },
	{ 28, 40 },
	{ 28, 40 },
	{ 28, 40 },
	{ 28, 40 },
	{ 28, 40 },
	{ 28, 50 },
	{ 28, 50 },
	{ 28, 50 },
	{ 28, 50 },
	{ 28, 50 },
	{ 29, 0 },
	{ 29, 10 },
	{ 29, 20 },
	{ 29, 30 },
	{ 29, 40 },
	{ 29, 50 }
};

// Address: 0x0022CE90
DWORD g_dwDefaultVsTagIDs[20] = { 0, 28, 56, 84, 112, 1, 29, 57, 85, 113, 2, 30, 58, 86, 114, 3, 31, 59, 87, 115 };




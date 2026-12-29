/* JSRF Decompilation: JSRF/Hud/StageScores.cpp
CStageScores, the page of the full garage menu with the best scores of a stage. When all test runs of a stage
are done, it unlocks the stage's character.
*/

#include "StageScores.hpp"
#include "../Files/Files.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../SharedTables.hpp"

// Address: 0x0011A8B0
// Status: matching
// Takes the test run picked in the menu and makes its five score rows. Once the story is done (chapter
// 9), a complete stage unlocks its character, some with their tags.
CStageScores::CStageScores(CActBase * parent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(parent, ActID, ActFlag) {
	int i;
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (menu->PageSelection(eROBOYPAGE_TESTRUNS)) {
	case eTESTRUN_TECH:
		this->page = eTESTRUN_TECH;
		break;
	case eTESTRUN_DASH:
		this->page = eTESTRUN_DASH;
		break;
	case eTESTRUN_FLAG:
		this->page = eTESTRUN_FLAG;
		break;
	default:
		this->page = eTESTRUN_GRAFFITI;
		break;
	}
	this->cellMarker = NULL;
	this->pageTitle = NULL;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = STATE_NEW;
	this->unused_0x7C = 0;
	this->alpha = 0;
	int selected = menu->PageSelection(this->page + eROBOYPAGE_JETGRAFFITI);
	this->cell = selected;
	this->previous = selected;
	switch (this->page) {
	case eTESTRUN_GRAFFITI:
		this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 10);
		this->preview = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x15);
		break;
	case eTESTRUN_TECH:
		this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 10);
		this->preview = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x19);
		break;
	case eTESTRUN_DASH:
		this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 12);
		this->preview = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x17);
		break;
	case eTESTRUN_FLAG:
		this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 11);
		this->preview = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x13);
		break;
	}
	if (this->pageTitle != NULL) {
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_LIT, FALSE);
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_CULLED, FALSE);
	}
	if (this->preview != NULL) {
		SET_MODEL_FLAG(this->preview, eMODELFLAG_LIT, TRUE);
	}
	this->cellMarker = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 13);
	if (this->cellMarker != NULL) {
		SET_MODEL_FLAG(this->cellMarker, eMODELFLAG_LIT, FALSE);
		SET_MODEL_FLAG(this->cellMarker, eMODELFLAG_CULLED, FALSE);
	}
	this->background = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x42);
	if (this->background != NULL) {
		SET_MODEL_FLAG(this->background, eMODELFLAG_LIT, TRUE);
	}
	this->backgroundAnim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 0);
	this->frame = 0.0f;
	memset(this->children, 0, sizeof(this->children));
	for (i = 0; i < 5; i++) {
		this->children[i] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
		new CBestScoreRow(this, this->children[i], eACTFLAG_SORTED2, i + 1, menu->PageSelection(eROBOYPAGE_TESTRUNS),
			menu->ItemId(menu->PageSelection(eROBOYPAGE_TESTRUNS) + eROBOYPAGE_JETGRAFFITI, this->cell));
	}
	if (g_SaveData.GetReturnChapterNo() == 9 && this->IsStageComplete()) {
		int stage = menu->ItemId(this->page + eROBOYPAGE_JETGRAFFITI, this->cell);
		if (!g_SaveData.IsCharacterUnlocked(g_portraitCharIds[g_iStageToCharIdArrayIndex[stage]])) {
			g_SaveData.UnlockCharacter(g_portraitCharIds[g_iStageToCharIdArrayIndex[stage]]);
			showCharacterJoinMessage(g_portraitCharIds[g_iStageToCharIdArrayIndex[stage]], g_activeController);
			menu->SetState(5);
			switch (g_iStageToCharIdArrayIndex[stage]) {
			case ePLAYERCHARID_POISONJAM:
				for (int tag = 0; tag < 5; tag++) {
					g_SaveData.SetSoulCollected(tagIdsPoisonJam[tag]);
				}
				break;
			case ePLAYERCHARID_IMMORTALS:
				for (int tag = 0; tag < 5; tag++) {
					g_SaveData.SetSoulCollected(tagIdsImmortals[tag]);
				}
				break;
			case ePLAYERCHARID_ROBOY:
				for (int tag = 0; tag < 5; tag++) {
					g_SaveData.SetSoulCollected(tagIdsZeroBeat[tag]);
				}
				break;
			}
		}
	}
}

// Address: 0x0011A210
// Status: matching
CStageScores::~CStageScores() {
	for (int i = 0; i < 5; i++) {
		if (g_lpActMan->GetAction(this->children[i]) != NULL) {
			CActBase * child = g_lpActMan->GetAction(this->children[i]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
		}
	}
}

// Address: 0x0011A2C0
// Status: matching
// Follows the item under the cursor: a new one plays a sound and makes the score rows of its stage.
void CStageScores::Exec0Default() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (this->state) {
	case STATE_NEW:
	case STATE_START:
		this->state = STATE_RUNS;
		{
			int selected = menu->PageSelection(this->page + eROBOYPAGE_JETGRAFFITI);
			this->cell = selected;
			this->previous = selected;
		}
	case STATE_RUNS:
		this->cell = menu->PageSelection(this->page + eROBOYPAGE_JETGRAFFITI);
		if (this->cell != this->previous) {
			playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
			this->previous = this->cell;
			for (int i = 0; i < 5; i++) {
				if (g_lpActMan->GetAction(this->children[i]) != NULL) {
					CActBase * child = g_lpActMan->GetAction(this->children[i]);
					if (child != NULL) {
						child->SetDelete(child);
						child->SetDeleteChild(child->m_lpChild);
					}
				}
				this->children[i] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MENUCHILD_MIN, eACTID_MENUCHILD_MAX);
				new CBestScoreRow(this, this->children[i], eACTFLAG_SORTED2, i + 1, menu->PageSelection(eROBOYPAGE_TESTRUNS),
					menu->ItemId(menu->PageSelection(eROBOYPAGE_TESTRUNS) + eROBOYPAGE_JETGRAFFITI, this->cell));
			}
		}
		break;
	default:
		return;
	}
	this->alpha += 4;
	if (this->alpha > 255) {
		this->alpha = 0;
	}
	if (this->backgroundAnim != NULL) {
		this->frame = this->frame + 1.0f;
		if (this->frame >= (float)this->backgroundAnim->frames) {
			this->frame = 0.0f;
		}
	}
}

// Address: 0x0011A490
// Status: matching
// Draws the preview of the stage, its name, right-aligned, and the text below.
void CStageScores::DrawListDefault(unsigned phase) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		LightSettings light = *g_lightStack.currentPart;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0x644600;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		if (this->background != NULL) {
			this->background->Draw(this->backgroundAnim, this->frame);
		}
		PushMatrix();
		TranslateCoord(&g_stageCellPositions[this->cell].x);
		if (this->cellMarker != NULL) {
			this->cellMarker->Draw(NULL, 0.0f);
		}
		PopMatrix();
		PushMatrix();
		if (this->preview != NULL) {
			TranslateNegativeCoord(&this->preview->meshes->sphere.x);
			TranslateNegativeCoord(this->preview->meshes->nodeMatrix.m);
			Translate(8.655578f, -40.618755f, 2.0f);
			this->preview->Draw(NULL, 0.0f);
		}
		PopMatrix();
		if (this->pageTitle != NULL) {
			this->pageTitle->Draw(NULL, 0.0f);
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		UINT stage = menu->ItemId(this->page + eROBOYPAGE_JETGRAFFITI, this->cell);
		float width = TextStringWidth(0.75f, stageNames[g_Language.Get()][stage]);
		stage = menu->ItemId(this->page + eROBOYPAGE_JETGRAFFITI, this->cell);
		drawText(580.0f - width, 56.0f, 1.0f, 0xFFFFFFFF, 0.75f, 0.75f, stageNames[g_Language.Get()][stage]);
		drawText(300.0f, 404.0f, 1.0f, (this->alpha << 24) | 0xFFFFFF, 0.75f, 0.75f, *g_pressStart[g_Language.Get()]);
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011A6F0
// Status: matching
// Whether the test runs of the stage are done: Graffiti, Tech, and Dash or Flag, whichever the stage has,
// with a rank of 5 or better. Stages 5 and 7 are one course run in both directions and need each other's too.
BOOL CStageScores::IsStageComplete() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	if (menu == NULL) {
		return FALSE;
	}
	UINT stage = menu->ItemId(this->page + eROBOYPAGE_JETGRAFFITI, this->cell);
	STestRunScoreUnpacked score;
	g_SaveData.GetHighScore(g_iStageIndexToId[stage], eTESTRUN_GRAFFITI, 0, &score);
	if (score.m_dwTimeRank < 5) {
		return FALSE;
	}
	switch (stage) {
	case eSTAGE_SEWAGEBOTTOM:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEFACILITY], eTESTRUN_GRAFFITI, 0, &score);
		if (score.m_dwTimeRank < 5) {
			return FALSE;
		}
		break;
	case eSTAGE_SEWAGEFACILITY:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEBOTTOM], eTESTRUN_GRAFFITI, 0, &score);
		if (score.m_dwTimeRank < 5) {
			return FALSE;
		}
		break;
	}
	g_SaveData.GetHighScore(g_iStageIndexToId[stage], eTESTRUN_TECH, 0, &score);
	if (score.m_dwScoreRank < 5) {
		return FALSE;
	}
	switch (stage) {
	case eSTAGE_SEWAGEBOTTOM:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEFACILITY], eTESTRUN_TECH, 0, &score);
		if (score.m_dwScoreRank < 5) {
			return FALSE;
		}
		break;
	case eSTAGE_SEWAGEFACILITY:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEBOTTOM], eTESTRUN_TECH, 0, &score);
		if (score.m_dwScoreRank < 5) {
			return FALSE;
		}
		break;
	}
	switch (stage) {
	case eSTAGE_CHUOSTREET:
	case eSTAGE_DOGENZAKAHILL:
	case eSTAGE_KIBOGAOKAHILL:
	case eSTAGE_SEWAGEBOTTOM:
	case eSTAGE_DINOSAURIANSQUARE:
	case eSTAGE_HIGHWAYZERO:
		g_SaveData.GetHighScore(g_iStageIndexToId[stage], eTESTRUN_DASH, 0, &score);
		break;
	case eSTAGE_SHIBUYATERMINAL:
	case eSTAGE_HIKAGESTREET:
	case eSTAGE_ROKKAKUDAIHEIGHTS:
	case eSTAGE_SEWAGEFACILITY:
	case eSTAGE_RESIDENTIALZONE:
	case eSTAGE_99THSTREET:
	case eSTAGE_PHARAOHPARK:
		g_SaveData.GetHighScore(g_iStageIndexToId[stage], eTESTRUN_FLAG, 0, &score);
		break;
	}
	if (score.m_dwTimeRank < 5) {
		return FALSE;
	}
	switch (stage) {
	case eSTAGE_SEWAGEBOTTOM:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEFACILITY], eTESTRUN_FLAG, 0, &score);
		if (score.m_dwTimeRank < 5) {
			return FALSE;
		}
		break;
	case eSTAGE_SEWAGEFACILITY:
		g_SaveData.GetHighScore(g_iStageIndexToId[eSTAGE_SEWAGEBOTTOM], eTESTRUN_DASH, 0, &score);
		if (score.m_dwTimeRank < 5) {
			return FALSE;
		}
		break;
	}
	return TRUE;
}

// Address: 0x0011AC20
// Status: matching
// CStageScores::`scalar_deleting_destructor', generated with the vtable.


// Address: 0x00225028
D3DVECTOR g_stageCellPositions[14] = {
	{ 13.25659f, -9.508184f, 0.075508f },
	{ 20.411324f, -12.83978f, 0.075508f },
	{ 15.222775f, -14.259804f, 0.075508f },
	{ 19.15515f, -16.908693f, 0.075508f },
	{ 22.759825f, -18.41064f, 0.075508f },
	{ 23.879457f, -22.370321f, 0.075508f },
	{ 15.960093f, -22.889175f, 0.075508f },
	{ 18.008204f, -26.985395f, 0.075508f },
	{ 9.597288f, -28.24157f, 0.075508f },
	{ 13.365815f, -29.743517f, 0.075508f },
	{ 17.89897f, -30.781227f, 0.075508f },
	{ 15.714318f, -33.40281f, 0.075508f },
	{ 23.169449f, -34.65898f, 0.075508f },
	{ 25.272175f, -36.78902f, 0.075508f }
};


// Address: 0x002250D0
char * g_pressStartJa[2] = {
	"\202`\203{\203^\203\223\202\305\203Q\201[\203\200\203X\203^\201[\203g\201I",
	"\202a\202\305\203\202\203h\202\351"
};

// Address: 0x002250D8
char * g_pressStartEn[2] = {
	"Press the A button to start",
	"Press the B,Back"
};

// Address: 0x002250E0
char * g_pressStartFr[2] = {
	"Press the A button to start",
	"Press the B,Back"
};

// Address: 0x002250E8
char * g_pressStartDe[2] = {
	"Press the A button to start",
	"Press the B,Back"
};

// Address: 0x002250F0
char * g_pressStartEs[2] = {
	"Press the A button to start",
	"Press the B,Back"
};


extern char * g_pressStartJa[2];
extern char * g_pressStartEn[2];
extern char * g_pressStartFr[2];
extern char * g_pressStartDe[2];
extern char * g_pressStartEs[2];
// Address: 0x002250F8
char ** g_pressStart[5] = {
	g_pressStartJa,
	g_pressStartEn,
	g_pressStartFr,
	g_pressStartDe,
	g_pressStartEs
};

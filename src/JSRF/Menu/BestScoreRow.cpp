/* JSRF Decompilation: JSRF/Menu/BestScoreRow.cpp
CBestScoreRow, a row of the best-score list of a stage in the full garage menu.
*/

#include "BestScoreRow.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../SharedTables.hpp"

// Address: 0x0011F1C0
// Status: matching
// Reads the best score of the rank (from 1) of a test run on the stage, and makes the frame of the row and
// the portrait of the character who made it, grown to 0.45 around its centre.
CBestScoreRow::CBestScoreRow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int rank, int testRun, UINT stgIndex) :
	CActBase(lpParent, ActID, ActFlag) {
	g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	STestRunScoreUnpacked best;
	this->stage = stgIndex;
	this->kind = testRun;
	this->row = rank - 1;
	this->stageId = g_iStageIndexToId[stgIndex];
	g_SaveData.GetHighScore(this->stageId, (eTESTRUN)testRun, rank - 1, &best);
	this->character = best.m_Character;
	this->scoreRank = best.m_dwScoreRank;
	this->timeRank = best.m_dwTimeRank;
	int day = best.m_dwDay;
	this->score = best.m_dwScore;
	this->date = (best.m_dwMonth << 16) | (day & 0xFFFF);
	this->frames = best.m_dwScore;
	this->SplitTime();
	this->rowFrame = NULL;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = 0;
	this->unused_0xD4 = 0;
	this->rowFrame = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, this->row + 0xE);
	if (this->rowFrame != NULL) {
		SET_MODEL_FLAG(this->rowFrame, eMODELFLAG_LIT, FALSE);
		SET_MODEL_FLAG(this->rowFrame, eMODELFLAG_CULLED, FALSE);
	}
	this->portrait = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, g_charPortraitIds[this->character] + 0x1D);
	if (this->portrait != NULL) {
		SET_MODEL_FLAG(this->portrait, eMODELFLAG_LIT, FALSE);
		SET_MODEL_FLAG(this->portrait, eMODELFLAG_CULLED, FALSE);
		PushIdentityMatrix();
		TranslateNegativeCoord((float *)&this->portrait->meshes->nodeMatrix);
		TranslateCoord(&g_bestScorePlaces[this->row].x);
		TranslateCoord((float *)&this->portrait->meshes->nodeMatrix);
		Scale(0.45f, 0.45f, 0.45f);
		TranslateNegativeCoord((float *)&this->portrait->meshes->nodeMatrix);
		StoreMatrix(this->matrix);
		PopMatrix();
	}
}

// Address: 0x0011EDA0
// Status: matching
// Not declared in the original: the implicit destructor.
CBestScoreRow::~CBestScoreRow() {
}

// Address: 0x0011EDB0
// Status: matching
// Starts the row: the state goes from 0 or 1 to 3. (The menu is looked up and not used.)
void CBestScoreRow::Exec0Default() {
	g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	if (this->state <= 1) {
		this->state = 3;
	}
}

// Address: 0x0011EDE0
// Status: matching
// Draws the portrait on its frame, then the label of the rank, the character's name, the score (points for
// Jet Tech, a clock time for the other runs) and its grade.
void CBestScoreRow::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		char text[256];
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		PushMatrix();
		MultiMatrix(this->matrix);
		if (this->portrait) {
			this->portrait->Draw(0, 0);
		}
		PopMatrix();
		PushMatrix();
		if (this->rowFrame) {
			this->rowFrame->Draw(0, 0);
		}
		PopMatrix();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		float labelWidth = TextStringWidth(0.65f, g_bestScoreRankLabels[this->row]);
		drawText(320.0f - labelWidth, (float)this->row * 55.2f + 128.5f, 1.1f, 0xFFFFFFFF, 0.65f, 0.65f, g_bestScoreRankLabels[this->row]);
		drawText(340.0f, (float)this->row * 55.2f + 102.0f, 1.1f, 0xFF000000, 0.65f, 0.65f, charNames[g_Language.Get()][this->character]);
		if (this->kind != eTESTRUN_TECH) {
			wsprintf(text, "%02d:%02d:%02d", this->minutes, this->seconds, this->hundredths);
			float scoreWidth = TextStringWidth(0.65f, text);
			drawText(480.0f - scoreWidth, (float)this->row * 55.2f + 124.0f, 1.1f, 0xFF000000, 0.65f, 0.65f, text);
			float width = TextStringWidth(0.65f, g_lpszTestRunRankNames[g_Language.Get()][this->timeRank]);
			drawText(576.0f - width, (float)this->row * 55.2f + 124.0f, 1.1f, 0xFF000000, 0.65f, 0.65f, g_lpszTestRunRankNames[g_Language.Get()][this->timeRank]);
		} else {
			wsprintf(text, "%07dpts", this->score);
			float scoreWidth = TextStringWidth(0.65f, text);
			drawText(480.0f - scoreWidth, (float)this->row * 55.2f + 124.0f, 1.1f, 0xFF000000, 0.65f, 0.65f, text);
			float width = TextStringWidth(0.65f, g_lpszTestRunRankNames[g_Language.Get()][this->scoreRank]);
			drawText(576.0f - width, (float)this->row * 55.2f + 124.0f, 1.1f, 0xFF000000, 0.65f, 0.65f, g_lpszTestRunRankNames[g_Language.Get()][this->scoreRank]);
		}
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011F120
// Status: matching
// Splits the score of a time (frames at 60 per second, kept between 0 and an hour) into minutes,
// seconds and hundredths.
void CBestScoreRow::SplitTime() {
	float time = (float)this->frames * (1.0f / 60.0f);
	if (time < 0.0f) {
		time = 0.0f;
	} else if (time > 3600.0f) {
		time = 3600.0f;
	}
	UINT whole = tint(time);
	this->minutes = whole / 60;
	this->seconds = whole % 60;
	this->hundredths = tint((time - (float)whole) * 100.0f);
}

// Address: 0x0011F3A0
// Status: matching
// CBestScoreRow::`scalar_deleting_destructor', generated with the vtable.


// Address: 0x00225A8C
char * g_bestScoreRankLabels[5] = {
	"1st",
	"2nd",
	"3rd",
	"4th",
	"5th"
};

// Address: 0x00225AA0
D3DVECTOR g_bestScorePlaces[5] = { { 30.527334f, -11.30529f, -0.190021f }, { 30.527334f, -16.805288f, -0.190021f }, { 30.527334f, -22.305288f, -0.190021f }, { 30.527334f, -27.805288f, -0.190021f }, { 30.527334f, -33.30529f, -0.190021f } };

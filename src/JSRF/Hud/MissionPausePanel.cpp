/* JSRF Decompilation: JSRF/Hud/MissionPausePanel.cpp
CMissionPausePanel, the options of the pause screen in a mission.
*/

#include "../Mission/MissionMap.hpp"
#include "../Files/Files.hpp"

// Address: 0x00113040
// Status: matching
// Loads the sprites. Without the pause screen the panel deletes itself.
CMissionPausePanel::CMissionPausePanel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    if (owner == NULL) {
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    } else {
        this->noiseTop = NULL;
        this->noiseBottom = NULL;
        this->returnIcon = NULL;
        this->restartIcon = NULL;
        this->unused_0x54 = NULL;
        this->unusedSprite = NULL;
        this->corners = NULL;
        this->introSprite = NULL;
        this->introAnim = NULL;
        this->introFrame = 0.0f;
        this->position.x = g_spriteOrigins[1][0].x;
        this->position.y = g_spriteOrigins[1][0].y;
        this->position.z = g_spriteOrigins[1][0].z;
        this->unused_0x190 = 0;
        this->unused_0x194 = 0;
        this->selection = owner->GetPageSelection(ePAUSEPAGE_MAIN);
        this->timer = 0.0f;
        this->noiseTop = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 3);
        this->noiseBottom = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 4);
        this->returnIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 5);
        this->restartIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 7);
        this->corners = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x6B);
        this->cornersAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x12);
        this->cornersFrame = 0.0f;
        this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x80);
        if (owner->pauseOptions != NULL) {
            if (g_Language.Get() == eLANGUAGE_JA) {
                new CSpriteChild(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, 0, -1, owner->pauseOptions->missionKind + 15, -1, NULL, NULL, NULL, NULL, 0.0f, 0);
            } else {
                new CSpriteChild(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, 0, -1, owner->pauseOptions->missionKind + 15, -1, NULL, NULL, NULL, NULL, 0.0f, CSpriteChild::FLAG_LIT);
            }
            if (owner->pauseOptions->missionKind == eMISSIONTYPE_FLAGS || owner->pauseOptions->missionKind == eMISSIONTYPE_JETFLAG) {
                this->introSprite = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0x10);
                this->introAnim = (Motion *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, 7);
            }
        }
        this->stick = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x100);
        this->stickAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2F);
        this->stickFrame = 0.0f;
    }
}

// Address: 0x00113280
// Status: matching
CMissionPausePanel::~CMissionPausePanel() {
}

// Address: 0x00113290
// Status: matching
// Steps the animations, with a timer of half a second.
void CMissionPausePanel::Exec0CoveredPause() {
    this->timer = this->timer + (1.0f / 60.0f);
    if (this->timer >= 0.5f) this->timer = 0.0f;
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    if (owner != NULL) {
        if (this->selection != owner->GetPageSelection(ePAUSEPAGE_MAIN)) {
            this->selection = owner->GetPageSelection(ePAUSEPAGE_MAIN);
            this->timer = 0.0f;
        }
        this->cornersFrame = this->cornersFrame + 1.0f;
        if (this->cornersFrame >= (float)this->cornersAnim->frames - 1.0f) this->cornersFrame = 0.0f;
        this->stickFrame = this->stickFrame + 1.0f;
        if (this->stickFrame >= (float)this->stickAnim->frames - 1.0f) this->stickFrame = 0.0f;
        if (this->introAnim != NULL) {
            this->introFrame = this->introFrame + 1.0f;
            if (this->introFrame >= (float)this->introAnim->frames - 1.0f) this->introFrame = 0.0f;
        }
    }
}

// Address: 0x001133A0
// Status: matching
// Draws the two options, the selected one in a pulsing tint, and the texts.
void CMissionPausePanel::DrawListCoveredPause(unsigned pass) {
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    switch (pass) {
    case eDRAWPHASE_OPAQUE1:
    case eDRAWPHASE_SORTED2: {
        int alpha = rint(this->timer * 255.0f);
        PushIdentityMatrix();
        TranslateCoord(&this->position.x);
        if (this->background != NULL) this->background->Draw(NULL, 0.0f);
        g_pMGameGLInterface->SetDepthBias(-25.0f);
        if (this->noiseTop != NULL) this->noiseTop->Draw(NULL, 0.0f);
        if (this->noiseBottom != NULL) this->noiseBottom->Draw(NULL, 0.0f);
        if (this->corners != NULL) this->corners->Draw(this->cornersAnim, this->cornersFrame);
        if (this->returnIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RETURN)) this->returnIcon->SetPartColour(0xFF505050);
            else if (this->selection == 0) this->returnIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->returnIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RETURN) || this->selection == 0) this->returnIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->restartIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RESTART)) this->restartIcon->SetPartColour(0xFF505050);
            else if (this->selection == 1) this->restartIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->restartIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RESTART) || this->selection == 1) this->restartIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->unusedSprite != NULL) this->unusedSprite->Draw(NULL, 0.0f);
        if (this->introSprite != NULL) {
            PushMatrix();
            Translate(9.0f, -19.0f, 0.0f);
            Scale(0.5f, 0.5f, 1.0f);
            float saved = this->introSprite->alphaOverride;
            this->introSprite->alphaOverride = -1.0f;
            this->introSprite->Draw(this->introAnim, this->introFrame);
            this->introSprite->alphaOverride = saved;
            PopMatrix();
        }
        if (owner->shownMap == CPauseScreen::MAP_STAGE && StageIndex(owner->stageId) != eSTAGE_DOGENZAKAHILL && StageIndex(owner->stageId) != eSTAGE_SEWAGEBOTTOM) {
            if (this->stick != NULL) {
                PushMatrix();
                Translate(6.465473f, -31.199984f, 0.0f);
                this->stick->Draw(this->stickAnim, this->stickFrame);
                PopMatrix();
            }
            drawText(48.0f, 322.0f, 1.1f, -1, 0.6f, 0.6f, g_stagePanelTexts[g_Language.Get()][2]);
        }
        PopMatrix();
        g_pMGameGLInterface->SetDepthBias(0.0f);
        float width = TextStringWidth(0.8f, g_stagePanelTexts[g_Language.Get()][owner->GetPageSelection(ePAUSEPAGE_MAIN)]);
        drawText(580.0f - width, 410.0f, 1.1f, -1, 0.8f, 0.8f, g_stagePanelTexts[g_Language.Get()][owner->GetPageSelection(ePAUSEPAGE_MAIN)]);
        break;
    }
    case eDRAWPHASE_DEPTH2:
        this->m_fZ = 1.0f;
        break;
    }
}

// Address: 0x001136E0
// Status: matching
// Symbol: ??_GCMissionPausePanel@@UAEPAXI@Z

extern char * g_stagePanelTextsJa[3];

extern char * g_stagePanelTextsEn[3];

extern char * g_stagePanelTextsFr[3];

extern char * g_stagePanelTextsGer[3];

extern char * g_stagePanelTextsEsp[3];

extern char ** g_stagePanelTexts[5];

// Address: 0x002219F4
char * g_stagePanelTextsJa[3] = {
	"\203Q\201[\203\200\202\311\202\340\202\307\202\351",
	"\216n\202\337\202\251\202\347\202\342\202\350\202\310\202\250\202\267",
	"\203}\203b\203v\211\361\223]"
};

// Address: 0x00221A00
char * g_stagePanelTextsEn[3] = {
	"RETURN TO GAME",
	"START OVER",
	"ROTATE MAP"
};

// Address: 0x00221A0C
char * g_stagePanelTextsFr[3] = {
	"RETURN TO GAME(Fr)",
	"START OVER(Fr)",
	"ROTATE MAP(Fr)"
};

// Address: 0x00221A18
char * g_stagePanelTextsGer[3] = {
	"RETURN TO GAME(Ger)",
	"START OVER(Ger)",
	"ROTATE MAP(Ger)"
};

// Address: 0x00221A24
char * g_stagePanelTextsEsp[3] = {
	"RETURN TO GAME(Esp)",
	"START OVER(Esp)",
	"ROTATE MAP(Esp)"
};

extern char * g_stagePanelTextsJa[3];
extern char * g_stagePanelTextsEn[3];
extern char * g_stagePanelTextsFr[3];
extern char * g_stagePanelTextsGer[3];
extern char * g_stagePanelTextsEsp[3];
// Address: 0x00221A30
char ** g_stagePanelTexts[5] = {
	(char * *)g_stagePanelTextsJa,
	(char * *)g_stagePanelTextsEn,
	(char * *)g_stagePanelTextsFr,
	(char * *)g_stagePanelTextsGer,
	(char * *)g_stagePanelTextsEsp
};

/* JSRF Decompilation: JSRF/Hud/CityPausePanel.cpp
CMissionMap, the map of a mission, and CCityPausePanel, the options of the pause screen in the city.
*/

#include "../Mission/MissionMap.hpp"
#include "../Files/Files.hpp"

// Address: 0x00112110
// Status: matching
// Steps the route from the first frame on.
void CMissionMap::Exec0Default() {
    switch (this->state) {
    case STATE_NEW:
        this->state = STATE_OPEN;
    case STATE_OPEN:
        StepPath();
        break;
    case STATE_CLOSES:
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
        break;
    }
}

// Address: 0x00112150
// Status: matching
// Draws the pins and the lines of the mission.
void CMissionMap::DrawMapItems() {
    float screen[2];
    float origin[3];
    float v[3];
    D3DVECTOR projected;
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    if (this->settings != NULL) {
        UINT i = 0;
        if (this->settings->mapObjectCnt > 0) {
            do {
                PushMatrix();
                v[0] = this->settings->mapObjects[i].position.x * 0.01f;
                v[1] = this->settings->mapObjects[i].position.y * 0.01f;
                v[2] = this->settings->mapObjects[i].position.z * 0.01f;
                TranslateCoord(v);
                switch (this->settings->mapObjects[i].type) {
                case eMAPSPRITE_STAGENAME + eSTAGE_SHIBUYATERMINAL: case eMAPSPRITE_STAGENAME + eSTAGE_CHUOSTREET:
                case eMAPSPRITE_STAGENAME + eSTAGE_DOGENZAKAHILL: case eMAPSPRITE_STAGENAME + eSTAGE_HIKAGESTREET:
                case eMAPSPRITE_STAGENAME + eSTAGE_ROKKAKUDAIHEIGHTS: case eMAPSPRITE_STAGENAME + eSTAGE_SEWAGEFACILITY:
                case eMAPSPRITE_STAGENAME + eSTAGE_KIBOGAOKAHILL: case eMAPSPRITE_STAGENAME + eSTAGE_SEWAGEBOTTOM:
                case eMAPSPRITE_STAGENAME + eSTAGE_RESIDENTIALZONE: case eMAPSPRITE_STAGENAME + eSTAGE_99THSTREET:
                case eMAPSPRITE_STAGENAME + eSTAGE_DINOSAURIANSQUARE: case eMAPSPRITE_STAGENAME + eSTAGE_EXPOSTADIUM:
                case eMAPSPRITE_STAGENAME + eSTAGE_HIGHWAYZERO: case eMAPSPRITE_STAGENAME + eSTAGE_PHARAOHPARK:
                case eMAPSPRITE_STAGENAME + eSTAGE_LASTSTAGE: case eMAPSPRITE_STAGENAME + eSTAGE_TOKYOLINE:
                case eMAPSPRITE_STAGENAME + eSTAGE_TOWER: case eMAPSPRITE_STAGENAME + eSTAGE_SHOWAPARK:
                case eMAPSPRITE_STAGENAME + eSTAGE_RADENPARK: case eMAPSPRITE_STAGENAME + eSTAGE_TSUZURAPARK:
                case eMAPSPRITE_STAGENAME + eSTAGE_REGULATORYDISTRICT: case eMAPSPRITE_STAGENAME + eSTAGE_SECONDSTADIUM:
                case eMAPSPRITE_STAGENAME + eSTAGE_GARAGE: {
                    TransformVertex(&projected.x, origin);
                    g_pMGameGLInterface->ProjectToScreen(screen, &projected);
                    PushIdentityMatrix();
                    TranslateCoord(&this->offset.x);
                    TranslateX(screen[0] * 0.1f);
                    TranslateY(screen[1] * -0.1f);
                    TranslateZ(1.0f);
                    g_pMGameGLInterface->SetDepthBias(-25.0f);
                    Scale(1.4f, 1.4f, 0.0f);
                    CModel * sprite = this->sprites[this->settings->mapObjects[i].type];
                    if (sprite != NULL) sprite->Draw(NULL, 0.0f);
                    g_pMGameGLInterface->SetDepthBias(0.0f);
                    PopMatrix();
                    break;
                }
                case eMAPSPRITE_EXIT:
                case eMAPSPRITE_STARTGOAL: {
                    TransformVertex(&projected.x, origin);
                    g_pMGameGLInterface->ProjectToScreen(screen, &projected);
                    PushIdentityMatrix();
                    TranslateCoord(&this->offset.x);
                    TranslateX(screen[0] * 0.1f);
                    TranslateY(screen[1] * -0.1f);
                    g_pMGameGLInterface->SetDepthBias(-25.0f);
                    CModel * sprite = this->sprites[this->settings->mapObjects[i].type];
                    if (sprite != NULL) sprite->Draw(NULL, 0.0f);
                    g_pMGameGLInterface->SetDepthBias(0.0f);
                    PopMatrix();
                    break;
                }
                case eMAPSPRITE_LINE: {
                    g_pMGameGLInterface->SetDepthBias(0.0f);
                    MapObject * item = &this->settings->mapObjects[i];
                    if (item[1].type == eMAPSPRITE_LINE) {
                        int angle = this->HeadingBetween(&item->position.x, &item[1].position.x);
                        if (this->sprites[this->settings->mapObjects[i].type] != NULL) {
                            PushMatrix();
                            RotateY(angle);
                            this->sprites[this->settings->mapObjects[i].type]->Draw(NULL, 0.0f);
                            PopMatrix();
                        }
                        i++;
                    } else if (this->sprites[this->settings->mapObjects[i].type] != NULL) {
                        PushMatrix();
                        this->sprites[this->settings->mapObjects[i].type]->Draw(NULL, 0.0f);
                        PopMatrix();
                    }
                    break;
                }
                }
                PopMatrix();
                i++;
            } while (i < this->settings->mapObjectCnt);
        }
    }
}

// Address: 0x00112470
// Status: matching
// Draws the map with its own camera and light, and the markers on it.
void CMissionMap::DrawListDefault(unsigned pass) {
    if (this->state != STATE_CLOSES) {
        D3DVECTOR zero = {0.0f, 0.0f, 0.0f};
        D3DRECT rect = {0, 0, 640, 480};
        g_pMGameGLInterface->SetDepthBias(0.0f);
        g_pMGameGLInterface->setViewport(&rect);
        g_pMGameGLInterface->SetProjection(0x3555, 1.0f, 4000.0f);
        g_lpActMan->DrawChildren();
        switch (pass) {
        case eDRAWPHASE_OPAQUE1:
        case eDRAWPHASE_SORTED2:
        case eDRAWPHASE_CAMERA: {
            g_pMGameGLInterface->SetDepthBias(0.0f);
            PushIdentityMatrix();
            TranslateCoord(&this->position.x);
            RotateCoord(this->angles, 0);
            LookAt(&this->target.x, &zero.x, 0);
            LightSettings light = *g_lightStack.currentPart;
            light.lightDirection1.x = 0.0f;
            light.lightDirection1.y = 0.0f;
            light.lightDirection1.z = 1.0f;
            light.fogEnable = FALSE;
            light.lightColour = 0xFFFFFF;
            light.ambient = 0;
            g_lightStack.PushPart();
            g_lightStack.SetPart(&light);
            g_lightStack.ApplyPartLights(FALSE);
            PushMatrix();
            if (this->map != NULL) TranslateCoord(this->map->meshes[1].nodeMatrix.m);
            this->DrawMapItems();
            this->DrawTagMarkers();
            this->DrawTalkMarkers();
            this->DrawBallMarker();
            this->DrawFlagMarker();
            this->DrawPath();
            PopMatrix();
            g_pMGameGLInterface->SetDepthBias(0.0f);
            if (this->map != NULL) this->map->Draw(NULL, 0.0f);
            g_lightStack.PopPart();
            PopMatrix();
            g_pMGameGLInterface->SetDepthBias(0.0f);
            break;
        }
        case eDRAWPHASE_DEPTH2:
            this->m_fZ = 5.0f;
            break;
        }
    }
}

// Address: 0x00112680
// Status: matching
// Loads the sprites. Without the pause screen the panel deletes itself.
CCityPausePanel::CCityPausePanel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    if (owner == NULL) {
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    } else {
        this->noiseTop = NULL;
        this->noiseBottom = NULL;
        this->returnIcon = NULL;
        this->charactersIcon = NULL;
        this->unused_0x54 = NULL;
        this->notebookIcon = NULL;
        this->saveIcon = NULL;
        this->unused_0x60 = NULL;
        this->unusedSprite = NULL;
        this->corners = NULL;
        this->heldSoulsSprite = NULL;
        this->soulCountSprite = NULL;
        this->position.x = g_spriteOrigins[1][0].x;
        this->position.y = g_spriteOrigins[1][0].y;
        this->position.z = g_spriteOrigins[1][0].z;
        this->unused_0x1A8 = 0;
        this->unused_0x1AC = 0;
        this->selection = owner->GetPageSelection(ePAUSEPAGE_MAIN);
        this->timer = 0.0f;
        this->noiseTop = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 3);
        this->noiseBottom = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 4);
        this->corners = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x6B);
        this->cornersAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x12);
        this->cornersFrame = 0.0f;
        this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x80);
        this->returnIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 5);
        this->charactersIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 6);
        this->saveIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 8);
        this->notebookIcon = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 9);
        this->heldSoulsSprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x9C);
        if (this->heldSoulsSprite != NULL) {
            SET_MODEL_FLAG(this->heldSoulsSprite, eMODELFLAG_LIT, TRUE);
        }
        this->soulCountSprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x9D);
        this->rButton = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x101);
        this->lButton = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x102);
        this->buttonAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x11);
        this->buttonFrame = 0.0f;
        this->stick = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x100);
        this->stickAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2F);
        this->stickFrame = 0.0f;
    }
}

// Address: 0x001128B0
// Status: matching
CCityPausePanel::~CCityPausePanel() {
}

// Address: 0x001128C0
// Status: matching
// Steps the three animations.
void CCityPausePanel::Exec0CoveredPause() {
    this->timer = this->timer - (1.0f / 60.0f);
    if (this->timer <= 0.0f) this->timer = 1.0f;
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    if (owner != NULL) {
        if (this->selection != owner->GetPageSelection(ePAUSEPAGE_MAIN)) {
            this->selection = owner->GetPageSelection(ePAUSEPAGE_MAIN);
            this->timer = 0.0f;
        }
        this->cornersFrame = this->cornersFrame + 1.0f;
        if (this->cornersFrame >= (float)this->cornersAnim->frames - 1.0f) this->cornersFrame = 0.0f;
        this->buttonFrame = this->buttonFrame + 1.0f;
        if (this->buttonFrame >= (float)this->buttonAnim->frames - 1.0f) this->buttonFrame = 0.0f;
        this->stickFrame = this->stickFrame + 1.0f;
        if (this->stickFrame >= (float)this->stickAnim->frames - 1.0f) this->stickFrame = 0.0f;
    }
}

// Address: 0x001129E0
// Status: matching
// Draws the four options, the selected one in a pulsing tint, the soul and tag counts and the texts.
void CCityPausePanel::DrawListCoveredPause(unsigned pass) {
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    switch (pass) {
    case eDRAWPHASE_OPAQUE1:
    case eDRAWPHASE_SORTED2: {
        int alpha = rint(this->timer * 255.0f);
        PushIdentityMatrix();
        TranslateCoord(&this->position.x);
        LightSettings light = *g_lightStack.currentPart;
        light.lightDirection1.x = 0.0f;
        light.lightDirection1.y = 0.0f;
        light.lightDirection1.z = 1.0f;
        light.fogEnable = FALSE;
        light.lightColour = 0xFFFFFF;
        light.ambient = 0;
        g_lightStack.PushPart();
        g_lightStack.SetPart(&light);
        g_lightStack.ApplyPartLights(FALSE);
        if (this->background != NULL) {
            DWORD material[2];
            g_pMGameGLInterface->GetMaterialPart(this->background->meshes->parts->texture, eMATERIALPART_DIFFUSE, &material[1]);
            g_pMGameGLInterface->GetMaterialPart(this->background->meshes->parts->texture, eMATERIALPART_AMBIENT, &material[0]);
            this->background->Draw(NULL, 0.0f);
        }
        g_pMGameGLInterface->SetDepthBias(-25.0f);
        if (this->noiseTop != NULL) this->noiseTop->Draw(NULL, 0.0f);
        if (this->noiseBottom != NULL) this->noiseBottom->Draw(NULL, 0.0f);
        if (this->corners != NULL) this->corners->Draw(this->cornersAnim, this->cornersFrame);
        if (this->charactersIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_CHARACTERS)) this->charactersIcon->SetPartColour(0xFF505050);
            else if (this->selection == ePAUSEITEM_CHARACTERS) this->charactersIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->charactersIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_CHARACTERS) || this->selection == ePAUSEITEM_CHARACTERS) this->charactersIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->saveIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_SAVE)) this->saveIcon->SetPartColour(0xFF505050);
            else if (this->selection == ePAUSEITEM_SAVE) this->saveIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->saveIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_SAVE) || this->selection == ePAUSEITEM_SAVE) this->saveIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->notebookIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_NOTEBOOK)) this->notebookIcon->SetPartColour(0xFF505050);
            else if (this->selection == ePAUSEITEM_NOTEBOOK) this->notebookIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->notebookIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_NOTEBOOK) || this->selection == ePAUSEITEM_NOTEBOOK) this->notebookIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->returnIcon != NULL) {
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RETURN)) this->returnIcon->SetPartColour(0xFF505050);
            else if (this->selection == ePAUSEITEM_RETURN) this->returnIcon->SetPartColour(alpha | 0xFFFFFF00);
            this->returnIcon->Draw(NULL, 0.0f);
            if (!owner->IsItemEnabled(ePAUSEPAGE_MAIN, ePAUSEITEM_RETURN) || this->selection == ePAUSEITEM_RETURN) this->returnIcon->SetPartColour(0xFFFFFFFF);
        }
        if (this->unusedSprite != NULL) this->unusedSprite->Draw(NULL, 0.0f);
        if (this->soulCountSprite != NULL) this->soulCountSprite->Draw(NULL, 0.0f);
        char text[16];
        wsprintf(text, "%d", owner->soulCount);
        drawText(540.0f, 84.0f, 1.1f, -1, 0.8f, 0.8f, text);
        if (owner->shownMap == CPauseScreen::MAP_STAGE) {
            if (this->heldSoulsSprite != NULL) this->heldSoulsSprite->Draw(NULL, 0.0f);
            wsprintf(text, "%d", owner->heldSouls);
            drawText(116.0f, 352.0f, 1.1f, -1, 0.8f, 0.8f, text);
            wsprintf(text, "%d(%d%%)", owner->finishedTags, owner->tagPercent);
            drawText(116.0f, 376.0f, 1.1f, -1, 0.8f, 0.8f, text);
            if (StageIndex(owner->stageId) != eSTAGE_DOGENZAKAHILL && StageIndex(owner->stageId) != eSTAGE_SEWAGEBOTTOM) {
                if (this->stick != NULL) {
                    PushMatrix();
                    Translate(6.465473f, -31.199984f, 0.0f);
                    this->stick->Draw(this->stickAnim, this->stickFrame);
                    PopMatrix();
                }
                drawText(48.0f, 322.0f, 1.1f, -1, 0.6f, 0.6f, g_pausePanelTexts[g_Language.Get()][5]);
            }
        }
        if (owner->hasCityMap != 0) {
            if (this->rButton != NULL) {
                PushMatrix();
                Translate(7.732626f, -13.7f, 0.0f);
                this->rButton->Draw(this->buttonAnim, this->buttonFrame);
                PopMatrix();
            }
            if (this->lButton != NULL) {
                PushMatrix();
                Translate(5.759878f, -13.7f, 0.0f);
                this->lButton->Draw(this->buttonAnim, this->buttonFrame);
                PopMatrix();
            }
            drawText(48.0f, 150.0f, 1.1f, -1, 0.6f, 0.6f, g_pausePanelTexts[g_Language.Get()][4]);
        }
        g_lightStack.PopPart();
        PopMatrix();
        g_pMGameGLInterface->SetDepthBias(0.0f);
        float width = TextStringWidth(0.8f, g_pausePanelTexts[g_Language.Get()][owner->GetPageSelection(ePAUSEPAGE_MAIN)]);
        drawText(576.0f - width, 410.0f, 1.1f, -1, 0.8f, 0.8f, g_pausePanelTexts[g_Language.Get()][owner->GetPageSelection(ePAUSEPAGE_MAIN)]);
        break;
    }
    case eDRAWPHASE_DEPTH2:
        this->m_fZ = 1.0f;
        break;
    }
}

// Address: 0x00113020
// Status: matching
// Symbol: ??_GCCityPausePanel@@UAEPAXI@Z

// Address: 0x00221968
char * g_pausePanelTextsJa[6] = {
	"\203L\203\203\203\211\203N\203^\201[\203`\203F\203\223\203W",
	"\203Z\201[\203u",
	"\202f\202f\216\350\222\240\202\360\214\251\202\351",
	"\203Q\201[\203\200\202\311\202\340\202\307\202\351",
	"\203}\203b\203v\202\253\202\350\202\251\202\246",
	"\203}\203b\203v\211\361\223]"
};

// Address: 0x00221980
char * g_pausePanelTextsEn[6] = {
	"CHANGE CHARACTERS",
	"SAVE",
	"READ GG-notebook",
	"RETURN TO GAME",
	"CHANGE MAP",
	"ROTATE MAP"
};

// Address: 0x00221998
char * g_pausePanelTextsFr[6] = {
	"CHANGE CHARACTERS(Fr)",
	"SAVE(Fr)",
	"READ GG-notebook(Fr)",
	"RETURN TO GAME(Fr)",
	"CHANGE MAP(Fr)",
	"ROTATE MAP(Fr)"
};

// Address: 0x002219B0
char * g_pausePanelTextsGer[6] = {
	"CHANGE CHARACTERS(Ger)",
	"SAVE(Ger)",
	"READ GG-notebook(Ger)",
	"RETURN TO GAME(Ger)",
	"CHANGE MAP(Ger)",
	"ROTATE MAP(Ger)"
};

// Address: 0x002219C8
char * g_pausePanelTextsEsp[6] = {
	"CHANGE CHARACTERS(Esp)",
	"SAVE(Esp)",
	"READ GG-notebook(Esp)",
	"RETURN TO GAME(Esp)",
	"CHANGE MAP(Esp)",
	"ROTATE MAP(Esp)"
};


extern char * g_pausePanelTextsJa[6];
extern char * g_pausePanelTextsEn[6];
extern char * g_pausePanelTextsFr[6];
extern char * g_pausePanelTextsGer[6];
extern char * g_pausePanelTextsEsp[6];
// Address: 0x002219E0
char ** g_pausePanelTexts[5] = {
	g_pausePanelTextsJa,
	g_pausePanelTextsEn,
	g_pausePanelTextsFr,
	g_pausePanelTextsGer,
	g_pausePanelTextsEsp
};

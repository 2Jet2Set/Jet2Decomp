/* JSRF Decompilation: JSRF/Menu/MissionStartWindow.cpp
CMissionStartWindow, the window at the start of a mission: the map of the stage, the goal and the button to
press.
*/
#include <string.h>
#include "MissionStartWindow.hpp"
#include "../Mission/CMissionOverlay.hpp"
#include "../Mission/CMission.hpp"
#include "../Hud/CSpriteChild.hpp"
#include "CMarquee.hpp"
#include "CChoiceBox.hpp"
#include "../Hud/CLapCounter.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern char * g_pressAButtonTexts[5];
extern char * g_readyTexts[5];

// Address: 0x00110EE0
// Status: matching
// Builds the window with the map of the stage, its labels and its background.
CMissionStartWindow::CMissionStartWindow(CActBase * parent, eACTID id, eACTFLAG flags, int confirmFlags, int unusedArgument) :
    CActBase(parent, id, flags) {
    CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
    if (manager != NULL) manager->missionStartWindowClosed = 0;
    this->confirmFlags = confirmFlags;
    this->unusedArgument = unusedArgument;
    this->noiseTop = NULL;
    this->noiseBottom = NULL;
    this->unusedSprite = NULL;
    this->introSprite = NULL;
    this->introAnim = NULL;
    this->introFrame = 0.0f;
    MissionStats out;
    FillPauseSummary(&out);
    this->settings = out.pauseOptions;
    this->position.x = g_spriteOrigins[1][0].x;
    this->position.y = g_spriteOrigins[1][0].y;
    this->position.z = g_spriteOrigins[1][0].z;
    this->state = STATE_NEW;
    this->unused_0x84 = 0;
    CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
    DWORD stage;
    if (mission != NULL) {
        stage = ((CMission *)mission)->stageId;
        this->file = (((CMission *)mission)->stageId >> 16) & 0xFFFF;
        this->variant = ((CMission *)mission)->stageId & 0xFFFF;
    } else {
        stage = 0;
        this->file = 1;
        this->variant = 0;
    }
    this->noiseTop = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 3);
    this->noiseBottom = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 4);
    this->corners = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x6B);
    this->cornersAnim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x12);
    this->cornersFrame = 0.0f;
    this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x80);
    this->childId = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
    new CMissionMap(g_lpActMan->GetAction(eACTID_MISSION), this->childId, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST), stage);
    // a defect: tested only below; without a mission settings is not even set
    if (this->settings->pauseMarquee != NULL) {
        new CMarquee(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, 5.0f, 48.0f, 2.0f, this->settings->pauseMarquee);
    }
    if (this->settings != NULL) {
        if (g_Language.Get() == eLANGUAGE_JA) {
            new CSpriteChild(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, eSPRITEFILE_SPRNORM, -1, this->settings->missionKind + 15, -1, NULL, NULL, NULL, NULL, 0.0f, 0);
        } else {
            new CSpriteChild(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, eSPRITEFILE_SPRNORM, -1, this->settings->missionKind + 15, -1, NULL, NULL, NULL, NULL, 0.0f, CSpriteChild::FLAG_LIT);
        }
        if (this->settings->missionKind == eMISSIONTYPE_FLAG || this->settings->missionKind == eMISSIONTYPE_JETFLAG) {
            this->introSprite = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0x10);
            this->introAnim = (Motion *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, 7);
        }
    }
    DWORD number = StageIndex(stage);
    new CCaption(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, number + eCAPTION_STAGENAME, NULL, eCAPTIONFLAG_HIGHER, -1);
    g_lpActMan->SetFallbackBgColor(0x469696, TRUE);
    LightSettings light;
    memset(&light, 0, sizeof(light));
    light.lightDirection1.x = 0.0f;
    light.lightDirection1.y = 0.0f;
    light.lightDirection1.z = 1.0f;
    light.fogEnable = FALSE;
    light.lightColour = 0xFFFFFF;
    light.ambient = 0;
    g_lightStack.SetBasePart(&light);
    g_lightStack.SetPart(&light);
    g_lightStack.ApplyPartLights(FALSE);
    PauseAllSounds(1);
}

// Address: 0x00111790
// Status: matching
// CMissionStartWindow::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001117B0
// Status: matching
// Waits for input, confirmation and reconnect messages; closes its child on exit.
void CMissionStartWindow::Exec0Default() {
    switch (this->state) {
    case STATE_NEW: this->state = STATE_WAITS_FOR_A;
    case STATE_WAITS_FOR_A:
        if (!CheckReconnect()) WaitForAPress();
        break;
    case STATE_ASKS:
        if (this->closed != 0) this->state = this->choice != CChoiceBox::CHOICE_YES ? STATE_WAITS_FOR_A : STATE_LEAVES;
        break;
    case STATE_PAD_MISSING:
        if (IsMessageBoxAbsent()) this->state = this->previousState;
        break;
    case STATE_LEAVES: {
        CMissionMap * child = (CMissionMap *)g_lpActMan->GetAction(this->childId);
        if (child != NULL) child->SetState(CMissionMap::STATE_CLOSES);
        CMissionOverlay * manager = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
        if (manager != NULL) manager->missionStartWindowClosed = 1;
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
        break;
    }
    }
    this->cornersFrame = this->cornersFrame + 1.0f;
    if (this->cornersFrame >= (float)this->cornersAnim->frames - 1.0f) this->cornersFrame = 0.0f;
    if (this->introAnim != NULL) {
        this->introFrame = this->introFrame + 1.0f;
        if (this->introFrame >= (float)this->introAnim->frames - 1.0f) this->introFrame = 0.0f;
    }
}

// Address: 0x001112A0
// Status: matching
CMissionStartWindow::~CMissionStartWindow() {
    g_lpActMan->SetFallbackBgColor(0x72B1, FALSE);
    g_lpActMan->setCoveredPauseNextFrame(FALSE);
    PauseAllSounds(0);
}

// Address: 0x00111320
// Status: matching
// Draws the frame and the animated sprites in passes 0 and 8; pass 7 sets the order.
void CMissionStartWindow::DrawListDefault(unsigned pass) {
    switch (pass) {
    case eDRAWPHASE_OPAQUE1:
    case eDRAWPHASE_SORTED2: {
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
            DWORD material0;
            DWORD material1;
            g_pMGameGLInterface->GetMaterialPart(this->background->meshes->parts->texture, eMATERIALPART_DIFFUSE, &material0);
            g_pMGameGLInterface->GetMaterialPart(this->background->meshes->parts->texture, eMATERIALPART_AMBIENT, &material1);
            this->background->Draw(NULL, 0.0f);
        }
        g_pMGameGLInterface->SetDepthBias(-25.0f);
        if (this->noiseTop != NULL) this->noiseTop->Draw(NULL, 0.0f);
        if (this->noiseBottom != NULL) this->noiseBottom->Draw(NULL, 0.0f);
        if (this->corners != NULL) this->corners->Draw(this->cornersAnim, this->cornersFrame);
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
        g_lightStack.PopPart();
        PopMatrix();
        g_pMGameGLInterface->SetDepthBias(0.0f);
        if (this->state == STATE_WAITS_FOR_A) {
            if (g_Language.Get() == eLANGUAGE_JA) {
                float width = TextStringWidth(0.7f, g_pressAButtonTexts[g_Language.Get()]);
                drawText(580.0f - width, 412.0f, 1.1f, -1, 0.7f, 0.7f, g_pressAButtonTexts[g_Language.Get()]);
            } else {
                float width = TextStringWidth(1.0f, g_pressAButtonTexts[g_Language.Get()]);
                drawText(580.0f - width, 410.0f, 1.1f, -1, 1.0f, 1.0f, g_pressAButtonTexts[g_Language.Get()]);
            }
        }
        break;
    }
    case eDRAWPHASE_DEPTH2: this->m_fZ = 1.0f; break;
    }
}

// Address: 0x001115C0
// Status: matching
// Accepts the active controller, or any controller in a multi-pad mission.
void CMissionStartWindow::WaitForAPress() {
    if (this->state == STATE_WAITS_FOR_A) {
        CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
        if (mission != NULL) {
            BOOL pressed = FALSE;
            if (((CMission *)mission)->bin->multipleControllers == 0) {
                if (g_activeControllerInput.pressedButtonMask & ePAD_A) pressed = TRUE;
                else if (g_activeControllerInput.pressedButtonMask & ePAD_START) pressed = TRUE;
            } else if ((g_inputs[0].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[1].pressedButtonMask & (ePAD_A | ePAD_START)) ||
                       (g_inputs[2].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[3].pressedButtonMask & (ePAD_A | ePAD_START))) pressed = TRUE;
            if (pressed) {
                playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
                if ((this->confirmFlags & CONFIRM_ASKS) == 0) {
                    this->state = STATE_LEAVES;
                    return;
                }
                this->state = STATE_ASKS;
                this->closed = 0;
                new CChoiceBox(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, &this->closed, &this->choice, 0, g_readyTexts[g_Language.Get()], 0);
            }
        }
    }
}

// Address: 0x001116E0
// Status: matching
// Reuses the reconnect check of the yes/no box, saving this window's state.
BOOL CMissionStartWindow::CheckReconnect() {
    CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
    if (mission != NULL) {
        if (((CMission *)mission)->bin->multipleControllers == 0) {
            if (g_inputs[g_activeController].connected == 0) {
                showReconnectNMessage(g_activeController);
                this->previousState = this->state;
                this->state = STATE_PAD_MISSING;
                return TRUE;
            }
        } else {
            UINT n = 0;
            BOOL * connected = &g_inputs[0].connected;
            do {
                if ((int)g_lpActMan->GetGlobal((eGLOBAL)(n + eGLOBAL_VERSUSNUMBER_PAD1)) > 0 && *connected == 0) {
                    showReconnectNMessage(n);
                    this->previousState = this->state;
                    this->state = STATE_PAD_MISSING;
                    return TRUE;
                }
                connected += 0x10;
                n++;
            } while ((int)connected < (int)&g_activeControllerInput.connected);
        }
    }
    return FALSE;
}

// Address: 0x00221940
char * g_pressAButtonTexts[5] = {
	"\202`\203{\203^\203\223\202\305\203Q\201[\203\200\203X\203^\201[\203g\201I",
	"Press the A Button!",
	"Press the A Button!",
	"Press the A Button!",
	"Press the A Button!"
};

// Address: 0x00221954
char * g_readyTexts[5] = {
	"\203Q\201[\203\200\202\360\202\315\202\266\202\337\202\351\202\272",
	"Are you ready?",
	"Are you ready?(Fr)",
	"Are you ready?(Gr)",
	"Are you ready?(Esp)"
};

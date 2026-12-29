/* JSRF Decompilation: JSRF/Mission/Countdown.cpp
CCountdown, the "3, 2, 1, go" of a mission.
*/
#include "Countdown.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/Files.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"


// Address: 0x0010E120
// Status: matching
// MODE_321GO loads the four sprites of "3, 2, 1, go" and tells the mission that the countdown runs;
// the others load a single word.
CCountdown::CCountdown(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int mode, UINT flags) : CActBase(lpParent, ActID, Flags) {
    this->flags = flags;
    this->mode = mode;
    this->unused_0x48 = 0;
    if (mode == MODE_321GO) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 1);
    this->position.x = g_spriteOrigins[1][0].x;
    this->position.y = g_spriteOrigins[1][0].y;
    this->position.z = g_spriteOrigins[1][0].z;
    this->state = STATE_NEW;
    this->counter = 0;
    for (int i = 0; i < 4; i++) {
        this->alpha[i] = 0.0f;
        this->unused_0x7C[i] = 0;
        this->size[i] = 1.0f;
    }
    this->index = 0;
    switch (this->mode) {
    case MODE_OK:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x68);
        this->sprites[1] = NULL;
        this->sprites[2] = NULL;
        this->sprites[3] = NULL;
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xF);
        this->animations[1] = NULL;
        this->animations[2] = NULL;
        this->animations[3] = NULL;
        break;
    case MODE_GO:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x67);
        this->sprites[1] = NULL;
        this->sprites[2] = NULL;
        this->sprites[3] = NULL;
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xE);
        this->animations[1] = NULL;
        this->animations[2] = NULL;
        this->animations[3] = NULL;
        break;
    case MODE_321GO:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x63);
        this->sprites[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x64);
        this->sprites[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x65);
        this->sprites[3] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x66);
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xA);
        this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xB);
        this->animations[2] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xC);
        this->animations[3] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0xD);
        break;
    }
}

// Address: 0x0010E2C0
// Status: matching
CCountdown::~CCountdown() {}

// Address: 0x0010E2D0
// Status: matching
// Shows the four sprites for 60 frames each, or the single word for 30 with a pause of 60 behind it, fades
// out and tells the window when it is over.
void CCountdown::Exec0Default() {
    int i;
    switch ((UINT)this->state) {
    case STATE_NEW:
        this->counter = 0;
        for (i = 0; i < 4; i++) {
            this->alpha[i] = 0.0f;
            this->unused_0x7C[i] = 0;
            this->size[i] = 1.0f;
        }
        if (this->mode != MODE_321GO) this->state = STATE_SHOWS;
        else {
            this->state = STATE_WAITS_FOR_VOICE;
            playVoiceLine(1);
        }
    // falls through
    case STATE_WAITS_FOR_VOICE:
        if (GetVoiceLine1State() != eSTREAMSTATE_PLAYS) break;
        this->state = STATE_SHOWS;
        this->counter++;
        switch (this->mode) {
        case MODE_321GO:
            if (this->counter == 240) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 0);
            this->alpha[this->index] += (1.0f / 60.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 60.0f);
            if (this->size[this->index] <= 0.0f) {
                this->index++;
                if (this->index > 3) {
                    this->index = 3;
                    this->state = STATE_FADES_OUT;
                }
            }
            i = 0;
            if (this->index > 0) do {
                this->alpha[i] -= (1.0f / 30.0f);
                if (this->alpha[i] < 0.0f) this->alpha[i] = 0.0f;
                i++;
            } while (i < this->index);
            break;

        case MODE_GO:
        case MODE_OK:
            this->alpha[this->index] += (1.0f / 30.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 30.0f);
            if (this->size[this->index] <= 0.0f) {
                this->counter = 0;
                this->state = STATE_PAUSES;
            }
            break;
        }
        break;
    case STATE_SHOWS:
        this->counter++;
        switch (this->mode) {
        case MODE_321GO:
            if (this->counter == 240) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 0);
            this->alpha[this->index] += (1.0f / 60.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 60.0f);
            if (this->size[this->index] <= 0.0f) {
                this->index++;
                if (this->index > 3) {
                    this->index = 3;
                    this->state = STATE_FADES_OUT;
                }
            }
            i = 0;
            if (this->index > 0) do {
                this->alpha[i] -= (1.0f / 30.0f);
                if (this->alpha[i] < 0.0f) this->alpha[i] = 0.0f;
                i++;
            } while (i < this->index);
            break;

        case MODE_GO:
        case MODE_OK:
            this->alpha[this->index] += (1.0f / 30.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 30.0f);
            if (this->size[this->index] <= 0.0f) {
                this->counter = 0;
                this->state = STATE_PAUSES;
            }
            break;
        }
        break;
    case STATE_PAUSES:
        this->counter++;
        if (this->counter >= 60) this->state = STATE_FADES_OUT;
        break;
    case STATE_FADES_OUT:
        this->alpha[this->index] -= (1.0f / 30.0f);
        if (this->alpha[this->index] <= 0.0f) {
            this->alpha[this->index] = 0.0f;
            this->state = STATE_ENDS;
        }
        break;
    case STATE_ENDS:
        if (this->flags & FLAG_TELLS_WINDOW) {
            CActBase * parent = this->getParentAction();
            if (parent != NULL) ((CMissionWindow *)parent)->ForgetPart(CMissionWindow::PART_COUNTDOWN);
        }
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    }
}

// Address: 0x0010E750
// Status: matching
// Draws the sprites, each grown by its size while it fades in.
void CCountdown::DrawListDefault(unsigned phase) {
    switch (phase) {
    case eDRAWPHASE_OPAQUE1:
    case eDRAWPHASE_SORTED1:
    case eDRAWPHASE_OPAQUE2:
    case eDRAWPHASE_SORTED2:
        if (this->state != STATE_ENDS) {
            g_pMGameGLInterface->SetDepthBias(-24.9f);
            PushIdentityMatrix();
            TranslateCoord(&this->position.x);
            for (int i = 0; i < 4; i++) {
                PushMatrix();
                if (this->sprites[i] != NULL) {
                    if (0.0f < this->alpha[i]) {
                        if (this->alpha[i] < 1.0f) this->sprites[i]->SetPartColour(rint(this->alpha[i] * 255.0f) << 24 | 0xFFFFFF);
                        if (this->alpha[i] > 0.0f) {
                            TranslateCoord(&this->sprites[i]->meshes->placement.position.x);
                            Scale(this->size[i] * 3.0f + 1.5f, this->size[i] * 3.0f + 1.5f, this->size[i] * 3.0f + 1.5f);
                            TranslateNegativeCoord(&this->sprites[i]->meshes->placement.position.x);
                            this->sprites[i]->Draw(NULL, 0.0f);
                        }
                    }
                    if (0.0f < this->alpha[i] && this->alpha[i] < 1.0f) this->sprites[i]->SetPartColour(0xFFFFFFFF);
                }
                PopMatrix();
            }
            PopMatrix();
            g_pMGameGLInterface->SetDepthBias(0.0f);
        }
        break;
    case eDRAWPHASE_DEPTH2:
        this->m_fZ = 0.9f;
        break;
    }
}

inline void CCountdown::Exec0UncoveredPause() {
    Exec0Default();
}

// Address: 0x0010E8D0
// Status: matching
// Symbol: ??_GCCountdown@@UAEPAXI@Z
// CCountdown::`scalar_deleting_destructor', generated with the vtable.

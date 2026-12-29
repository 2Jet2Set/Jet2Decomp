/* JSRF Decompilation: CCountdown, object 0x0010E120-0x0010E8EF.
The constructor uses EH handler 0x00189C88; the following clock constructor
starts a new object at 0x0010E8F0. */
#include "Countdown.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/Files.hpp"


// Address: 0x0010E120
// Status: matching
// Mode 0 loads all four countdown sprites and blocks the mission timer.
// Modes 1 and 2 load a single word; other modes leave the resource slots untouched.
CCountdown::CCountdown(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int mode, UINT flags) : CActBase(lpParent, ActID, Flags) {
    this->flags = flags;
    this->mode = mode;
    this->unused_0x48 = 0;
    if (mode == 0) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 1);
    this->position.x = g_spriteOrigins[1][0].x;
    this->position.y = g_spriteOrigins[1][0].y;
    this->position.z = g_spriteOrigins[1][0].z;
    this->state = 0;
    this->counter = 0;
    for (int i = 0; i < 4; i++) {
        this->alpha[i] = 0.0f;
        this->unused_0x7C[i] = 0;
        this->size[i] = 1.0f;
    }
    this->index = 0;
    switch (this->mode) {
    case 2:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x68);
        this->sprites[1] = NULL;
        this->sprites[2] = NULL;
        this->sprites[3] = NULL;
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xF);
        this->animations[1] = NULL;
        this->animations[2] = NULL;
        this->animations[3] = NULL;
        break;
    case 1:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x67);
        this->sprites[1] = NULL;
        this->sprites[2] = NULL;
        this->sprites[3] = NULL;
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xE);
        this->animations[1] = NULL;
        this->animations[2] = NULL;
        this->animations[3] = NULL;
        break;
    case 0:
        this->sprites[0] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x63);
        this->sprites[1] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x64);
        this->sprites[2] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x65);
        this->sprites[3] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x66);
        this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xA);
        this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xB);
        this->animations[2] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xC);
        this->animations[3] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0xD);
        break;
    }
}

// Address: 0x0010E2C0
// Status: matching
CCountdown::~CCountdown() {}

// Address: 0x0010E2D0
// Status: matching
// Runs the countdown: state 0 sets it up, 1 waits until the voice speaks, 2 shows the numbers (mode 0: four,
// each 60 frames long; 1 and 2: a single word, 30 frames), 3 waits 60 frames, 4 fades the last one out and 5
// ends.
void CCountdown::Exec0Default() {
    int i;
    switch ((UINT)this->state) {
    case 0:
        this->counter = 0;
        for (i = 0; i < 4; i++) {
            this->alpha[i] = 0.0f;
            this->unused_0x7C[i] = 0;
            this->size[i] = 1.0f;
        }
        if (this->mode != 0) this->state = 2;
        else {
            this->state = 1;
            playVoiceLine(1);
        }
    // falls through
    case 1:
        if (GetVoiceLine1State() != 2) break;
        this->state = 2;
        this->counter++;
        switch (this->mode) {
        case 0:
            if (this->counter == 240) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 0);
            this->alpha[this->index] += (1.0f / 60.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 60.0f);
            if (this->size[this->index] <= 0.0f) {
                this->index++;
                if (this->index > 3) {
                    this->index = 3;
                    this->state = 4;
                }
            }
            i = 0;
            if (this->index > 0) do {
                this->alpha[i] -= (1.0f / 30.0f);
                if (this->alpha[i] < 0.0f) this->alpha[i] = 0.0f;
                i++;
            } while (i < this->index);
            break;

        case 1:
        case 2:
            this->alpha[this->index] += (1.0f / 30.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 30.0f);
            if (this->size[this->index] <= 0.0f) {
                this->counter = 0;
                this->state = 3;
            }
            break;
        }
        break;
    case 2:
        this->counter++;
        switch (this->mode) {
        case 0:
            if (this->counter == 240) g_lpActMan->SetGlobal(eGLOBAL_COUNTDOWN, 0);
            this->alpha[this->index] += (1.0f / 60.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 60.0f);
            if (this->size[this->index] <= 0.0f) {
                this->index++;
                if (this->index > 3) {
                    this->index = 3;
                    this->state = 4;
                }
            }
            i = 0;
            if (this->index > 0) do {
                this->alpha[i] -= (1.0f / 30.0f);
                if (this->alpha[i] < 0.0f) this->alpha[i] = 0.0f;
                i++;
            } while (i < this->index);
            break;

        case 1:
        case 2:
            this->alpha[this->index] += (1.0f / 30.0f);
            if (this->alpha[this->index] >= 1.0f) this->alpha[this->index] = 1.0f;
            this->size[this->index] -= (1.0f / 30.0f);
            if (this->size[this->index] <= 0.0f) {
                this->counter = 0;
                this->state = 3;
            }
            break;
        }
        break;
    case 3:
        this->counter++;
        if (this->counter >= 60) this->state = 4;
        break;
    case 4:
        this->alpha[this->index] -= (1.0f / 30.0f);
        if (this->alpha[this->index] <= 0.0f) {
            this->alpha[this->index] = 0.0f;
            this->state = 5;
        }
        break;
    case 5:
        if (this->flags & 0x80000000) {
            CActBase * parent = this->getParentAction();
            if (parent != NULL) ((CMissionWindow *)parent)->ForgetPart(0x11);
        }
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    }
}

// Address: 0x0010E750
// Status: matching
// Passes 0, 3, 5 and 8 draw the sprites, each grown by its size while it
// fades in.
void CCountdown::DrawListDefault(unsigned phase) {
    switch (phase) {
    case eDRAWPHASE_OPAQUE1:
    case eDRAWPHASE_SORTED1:
    case eDRAWPHASE_OPAQUE2:
    case eDRAWPHASE_SORTED2:
        if (this->state != 5) {
            g_pMGameGLInterface->SetDepthBias(-24.9f);
            PushIdentityMatrix();
            TranslateCoord(&this->position.x);
            for (int i = 0; i < 4; i++) {
                PushMatrix();
                if (this->sprites[i] != NULL) {
                    if (0.0f < this->alpha[i]) {
                        if (this->alpha[i] < 1.0f) this->sprites[i]->SetPartColour(rint(this->alpha[i] * 255.0f) << 24 | 0xFFFFFF);
                        if (this->alpha[i] > 0.0f) {
                            TranslateCoord(this->sprites[i]->meshes->nodeMatrix.m);
                            Scale(this->size[i] * 3.0f + 1.5f, this->size[i] * 3.0f + 1.5f, this->size[i] * 3.0f + 1.5f);
                            TranslateNegativeCoord(this->sprites[i]->meshes->nodeMatrix.m);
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

// The uncovered pause runs the default state (a body the linker folded).
inline void CCountdown::Exec0UncoveredPause() {
    Exec0Default();
}

// Address: 0x0010E8D0
// Status: matching
// Symbol: ??_GCCountdown@@UAEPAXI@Z
// Compiler-generated scalar deleting destructor.

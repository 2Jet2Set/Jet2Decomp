/* JSRF Decompilation: JSRF/Menu/CCityMap.cpp
CCityMap, 0x00113700-0x00113C20.
*/

#include "../Mission/MissionMap.hpp"
#include "../Files/Files.hpp"

// Address: 0x00113A30
// Status: matching
// Loads the panel and mark sprites that the owner flagged. Both loops are indexed: written
// as pointer walks, VC7 merges the flag pointer with the mark pointer.
CCityMap::CCityMap(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CDrawBase(lpParent, ActID, ActFlag) {
    CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
    if (owner == NULL) {
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    } else {
        for (int i = 0; i < 23; i++) {
            this->stagePieces[i] = NULL;
            this->stageNames[i] = NULL;
        }
        this->eye.x = g_cityMapEye.x;
        this->eye.y = g_cityMapEye.y;
        this->eye.z = g_cityMapEye.z;
        this->target.x = g_cityMapTarget.x;
        this->target.y = g_cityMapTarget.y;
        this->target.z = g_cityMapTarget.z;
        this->angles[0] = (int)(g_cityMapAngles.x * (65536.0f / 360.0f));
        this->angles[1] = (int)(g_cityMapAngles.y * (65536.0f / 360.0f));
        this->angles[2] = (int)(g_cityMapAngles.z * (65536.0f / 360.0f));
        this->unused_0x208 = 0;
        this->unused_0x20C = 0;
        this->progress = 0.0f;
        this->offset.x = -32.0f;
        this->offset.y = 24.0f;
        this->offset.z = 42.0f;
        this->speed = 1.0f;
        for (int i = 0; i < 23; i++) {
            if (owner->specialEnabled[i] == 1) {
                this->stagePieces[i] = (Progress *)FileGet(eFILETYPE_SPRNORM, 0, 1, i + 0xA7);
                if (this->stagePieces[i] != NULL) {
                    this->stagePieces[i]->flags &= ~1;
                    this->stagePieces[i]->flags |= 1;
                }
                this->stageNames[i] = (Progress *)FileGet(eFILETYPE_SPRNORM, 0, 1, i + 0xBE);
                if (this->stageNames[i] != NULL) {
                    this->stageNames[i]->flags &= ~1;
                    this->stageNames[i]->flags |= 1;
                }
            }
        }
        this->m_dwZSort = 0x15;
    }
}

// Address: 0x00113700
// Status: matching
CCityMap::~CCityMap() {
}

// Address: 0x00113710
// Status: matching
// Runs the fade (0 to 1.5 and back) and closes itself when the 0x1167 object is gone.
void CCityMap::Exec0CoveredPause() {
    if (g_lpActMan->GetAction(eACTID_PAUSESCREEN) == NULL && this != NULL) {
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    }
    this->progress = this->speed * (1.0f / 30.0f) + this->progress;
    if (this->speed > 0.0f) {
        if (this->progress >= 1.5f) {
            this->progress = 1.5f;
            this->speed = -1.0f;
        }
    } else if (this->progress <= 0.0f) {
        this->progress = 0.0f;
        this->speed = 1.0f;
    }
}

// Address: 0x001137B0
// Status: matching
// Draws the stage pieces that the owner flagged, each with its name projected on top.
void CCityMap::DrawListCoveredPause(unsigned pass) {
    float origin[3];
    float screen[2];
    D3DVECTOR projected;
    D3DRECT rect;
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    float a = this->progress;
    if (a > 1.0f) a = 1.0f;
    rint(a * 255.0f);
    rect.x1 = 0;
    rect.y1 = 0;
    rect.x2 = 640;
    rect.y2 = 480;
    g_pMGameGLInterface->SetDepthBias(0.0f);
    g_pMGameGLInterface->setViewport(&rect);
    g_pMGameGLInterface->SetProjection(0x3555, 1.0f, 4000.0f);
    g_lpActMan->DrawChildren();
    if (g_lpActMan->GetAction(eACTID_PAUSESCREEN) != NULL) {
        switch (pass) {
        case 0:
        case 8:
        case 0x13: {
            PushIdentityMatrix();
            SetTranslateTransformedCoord(&this->eye.x);
            RotateCoord(this->angles, 0);
            LookAt(&this->target.x, origin, 0);
            LightSettings light = *g_lightStack.currentPart;
            light.lightDirection1.x = 0.0f;
            light.lightDirection1.y = 0.0f;
            light.lightDirection1.z = 1.0f;
            light.fogEnable = FALSE;
            light.lightColour = 0xFFFFFF;
            light.ambient = 0xFFFFFF;
            g_lightStack.PushPart();
            g_lightStack.SetPart(&light);
            g_lightStack.ApplyPartLights(FALSE);
            for (UINT i = 0; i < 23; i++) {
                if (this->stagePieces[i] != NULL) this->stagePieces[i]->Draw(NULL, 0.0f);
                if (this->stageNames[i] != NULL) {
                    PushMatrix();
                    TransformVertex(&projected.x, (float *)&this->stagePieces[i]->meshes->nodeMatrix);
                    g_pMGameGLInterface->projectHomogeneous(screen, &projected);
                    PopMatrix();
                    PushIdentityMatrix();
                    SetTranslateTransformedCoord(&this->offset.x);
                    TranslateX(screen[0] * 0.1f);
                    TranslateY(screen[1] * -0.1f);
                    this->stageNames[i]->Draw(NULL, 0.0f);
                    PopMatrix();
                }
            }
            g_lightStack.PopPart();
            PopMatrix();
            g_pMGameGLInterface->SetDepthBias(0.0f);
            break;
        }
        case 7:
            this->m_fZ = 5.0f;
            break;
        }
    }
}

// Address: 0x00113C20
// Status: matching
// Symbol: ??_GCCityMap@@UAEPAXI@Z
// Compiler-generated scalar deleting destructor.

// Not in the original bytes of this object: the linker folded it into
// CPauseMap::Exec0Default (0x00113CD0) and the vtable points there.
void CCityMap::Exec0Default() {
    if (g_lpActMan->GetAction(eACTID_PAUSESCREEN) == NULL && this != NULL) {
        this->SetDelete(this);
        this->SetDeleteChild(this->m_lpChild);
    }
}

extern D3DVECTOR g_cityMapTarget;

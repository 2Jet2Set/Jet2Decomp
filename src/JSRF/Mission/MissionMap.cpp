/* JSRF Decompilation: JSRF/Mission/MissionMap.cpp
CMissionMap, the map of a running mission.
*/
#include "MissionMap.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/Files.hpp"
#include "../SharedTables.hpp"

// Address: 0x00111DF0
// Status: matching
// Loads the map of the stage, its pins and (when the map has an object of type 4) the route.
CMissionMap::CMissionMap(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD stageId) : CDrawBase(lpParent, ActID, ActFlag) {
    this->stageId = stageId;
    this->file = (this->stageId >> 16) & 0xFFFF;
    UINT stage16 = this->stageId & 0xFFFF;
    this->stageNumber = StageIndex(stageId);
    this->map = NULL;
    MissionStats out;
    FillPauseSummary(&out);
    this->settings = out.pauseOptions;
    int n = StageIndex(this->stageId);
    this->position.x = g_stageCameraPositions[n].x;
    this->position.y = g_stageCameraPositions[n].y;
    this->position.z = g_stageCameraPositions[n].z;
    this->target.x = g_stageCameraTargets[n].x;
    this->target.y = g_stageCameraTargets[n].y;
    this->target.z = g_stageCameraTargets[n].z;
    // each angle is read into a local of its own; without them the code further down is ordered differently
    float x = g_stageCameraAngles[n].x;
    this->angles[0] = (int)(x * (65536.0f / 360.0f));
    float y = g_stageCameraAngles[n].y;
    this->angles[1] = (int)(y * (65536.0f / 360.0f));
    float z = g_stageCameraAngles[n].z;
    this->angles[2] = (int)(z * (65536.0f / 360.0f));
    this->offset.x = -32.0f;
    this->offset.y = 24.0f;
    this->offset.z = 42.0f;
    this->state = STATE_NEW;
    this->unused_0x160 = 0;
    this->map = (CModel *)FileGet(eFILETYPE_MAP, this->file, eMAPDATA_MODEL, stage16 + 2);
    if (this->map != NULL) {
        SET_MODEL_FLAG(this->map, eMODELFLAG_LIT, TRUE);
    }
    for (int i = 0; i < 12; i++) {
        this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, i + 0x6C);
        SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
    }
    for (int i = 12; i < 35; i++) {
        this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, i + 0xB2);
        if (this->sprites[i] != NULL) {
            SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
        }
    }
    UINT number = this->stageNumber;
    PauseOptions * settings = this->settings;
    this->m_dwZSort = 0x16;
    this->scale = (1.0f - ((g_stageCameraPositions[eSTAGE_DOGENZAKAHILL].z - g_stageCameraTargets[eSTAGE_DOGENZAKAHILL].z) - (g_stageCameraPositions[number].z - g_stageCameraTargets[number].z)) * 0.014f) * 0.7f;
    this->hasPath = 0;
    this->frame = 0;
    this->pathCount = 0;
    this->pathIndex = 0;
    this->path = NULL;
    if (settings != NULL) {
        for (UINT i = 0; i < this->settings->mapObjectCnt; i++) {
            if (settings->mapObjects[i].type == eMAPSPRITE_ARROW) {
                this->hasPath = 1;
                this->pathCount = g_stagePathCounts[number];
                this->path = (D3DVECTOR *)FileGet(eFILETYPE_MAP, this->file, eMAPDATA_TABLE, stage16 + 1);
                break;
            }
        }
    }
}

// Address: 0x001118F0
// Status: matching
CMissionMap::~CMissionMap() {
}

// Address: 0x00111900
// Status: matching
// Draws a marker on the map for every active tag that has an unpainted mark left.
void CMissionMap::DrawTagMarkers() {
    D3DVECTOR v;
    if (this->settings->missionKind != eMISSIONTYPE_TAGGERSTAG) {
        CSysTagManagerChild * tag = g_lpTagManager.getTagList();
        if (tag != NULL) do {
            if (tag->active != 0) {
                UINT total = tag->GMarkCnt;
                UINT painted;
                for (painted = 0; painted < total; painted++) {
                    if ((tag->frontTagState & (7 << (painted * 3))) == (7 << (painted * 3))) break;
                }
                if (painted < tag->GMarkCnt) {
                    PushMatrix();
                    v.x = tag->data->position.x * 0.01f;
                    v.y = tag->data->position.y * 0.01f;
                    v.z = tag->data->position.z * 0.01f;
                    TranslateCoord(&v);
                    Scale(this->scale, this->scale, this->scale);
                    if (this->sprites[eMAPSPRITE_TAG] != NULL) this->sprites[eMAPSPRITE_TAG]->Draw(NULL, 0.0f);
                    PopMatrix();
                }
            }
            tag = tag->next;
        } while (tag != NULL);
    }
}

// Address: 0x00111A00
// Status: matching
// Draws the sprite of every entry of every talk character at its matrix.
void CMissionMap::DrawTalkMarkers() {
    for (TalkCharacterNode * character = g_talkRegistry.GetCharacters();
         character != NULL; character = character->next) {
        UINT i = 0;
        if (character->entryCount > 0) {
            do {
                PushMatrix();
                Scale(0.01f, 0.01f, 0.01f);
                MultiMatrix(&character->entries[i].matrix);
                Scale(this->scale, this->scale, this->scale);
                if (this->sprites[eMAPSPRITE_PERSON] != NULL) this->sprites[eMAPSPRITE_PERSON]->Draw(NULL, 0.0f);
                PopMatrix();
                i++;
            } while (i < character->entryCount);
        }
    }
}

// Address: 0x00111A90
// Status: matching
// Draws the ball marker at the position of the ball spawner.
void CMissionMap::DrawBallMarker() {
    if (this->settings->missionKind == eMISSIONTYPE_BALLHOG) {
        D3DVECTOR v;
        if (g_CarriedBall.GetPosition(&v)) {
            PushMatrix();
            v.x = v.x * 0.01f;
            v.y = v.y * 0.01f;
            v.z = v.z * 0.01f;
            TranslateCoord(&v);
            Scale(this->scale, this->scale, this->scale);
            if (this->sprites[eMAPSPRITE_BALL] != NULL) this->sprites[eMAPSPRITE_BALL]->Draw(NULL, 0.0f);
            PopMatrix();
        }
    }
}

// Address: 0x00111B30
// Status: matching
// Draws the marker of the current flag.
void CMissionMap::DrawFlagMarker() {
    if (this->settings->missionKind == eMISSIONTYPE_FLAG || this->settings->missionKind == eMISSIONTYPE_JETFLAG) {
        D3DVECTOR v;
        if (CurrentFlagPosition(&v)) {
            PushMatrix();
            v.x = v.x * 0.01f;
            v.y = v.y * 0.01f;
            v.z = v.z * 0.01f;
            TranslateCoord(&v);
            Scale(this->scale, this->scale, this->scale);
            if (this->sprites[eMAPSPRITE_FLAG] != NULL) this->sprites[eMAPSPRITE_FLAG]->Draw(NULL, 0.0f);
            PopMatrix();
        }
    }
}

// Address: 0x00111BD0
// Status: matching
// Symbol: ?HeadingBetween@CMissionMap@@QAEHPAU_D3DVECTOR@@0@Z
// The heading from one point to another, in 16-bit angles.
int CMissionMap::HeadingBetween(D3DVECTOR * from, D3DVECTOR * to) {
    D3DVECTOR d;
    d.x = to->x - from->x;
    d.z = to->z - from->z;
    return ATan(d.x, d.z);
}

// Address: 0x00111C10
// Status: matching
// Steps the animation of the route: a new point every six frames.
void CMissionMap::StepPath() {
    if (this->hasPath != 0 && this->path != NULL) {
        if (++this->frame >= 6) {
            this->frame = 0;
            this->pathIndex++;
            if (this->pathIndex >= this->pathCount) this->pathIndex = 0;
        }
    }
}

// Address: 0x00111C60
// Status: matching
// Draws the route up to the current point, and an arrow towards the next one.
void CMissionMap::DrawPath() {
    if (this->hasPath != 0 && this->path != NULL) {
        PushMatrix();
        if (this->map != NULL) TranslateNegativeCoord(&this->map->meshes[1].placement.position);
        g_pMGameGLInterface->SetDepthBias(0.0f);
        for (int i = 0; i < this->pathIndex - 1; i++) {
            PushMatrix();
            TranslateCoord(&this->path[i]);
            float s = this->scale * 1.5f;
            Scale(s, s, s);
            if (this->sprites[eMAPSPRITE_PATHPOINT] != NULL) this->sprites[eMAPSPRITE_PATHPOINT]->Draw(NULL, 0.0f);
            PopMatrix();
        }
        int next = this->pathIndex + 1;
        if (next >= this->pathCount) next = 0;
        D3DVECTOR d;
        d.x = this->path[next].x - this->path[this->pathIndex].x;
        d.z = this->path[next].z - this->path[this->pathIndex].z;
        int angle = ATan(d.x, d.z);
        if (this->sprites[eMAPSPRITE_ARROW] != NULL) {
            PushMatrix();
            TranslateCoord(&this->path[this->pathIndex]);
            RotateY(angle + 0x8000);
            float s = this->scale * 0.7f;
            Scale(s, s, s);
            this->sprites[eMAPSPRITE_ARROW]->Draw(NULL, 0.0f);
            PopMatrix();
        }
        PopMatrix();
    }
}

inline void CMissionMap::DrawListEvent(unsigned pass) {
    DrawListDefault(pass);
}

// Address: 0x00111DE0
// Status: matching
void CMissionMap::SetState(int state) {
    this->state = state;
}

// Address: 0x001120F0
// Status: matching
// Symbol: ??_GCMissionMap@@UAEPAXI@Z
// CMissionMap::`scalar_deleting_destructor', generated with the vtable.

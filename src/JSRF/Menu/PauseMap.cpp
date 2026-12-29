/* JSRF Decompilation: JSRF/Menu/PauseMap.cpp
CPauseMap, the map of the pause screen: its set-up and its markers. What is drawn of the mission is in
PauseMapItems.cpp.
*/

#include "PauseMap.hpp"
#include "../Files/Files.hpp"

// Address: 0x00114250
// Status: matching
// Loads the map of the stage and its markers, which are scaled by how high the camera of the stage sits
// compared with the first stage's. A mission with a pin of kind 4 has a path. Without the pause screen the
// map deletes itself.
CPauseMap::CPauseMap(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	this->map = NULL;
	this->stageNumber = StageIndex(owner->stageId);
	UINT variant;
	if (owner->stageId != 0x40003) {
		variant = owner->variant;
	} else {
		variant = 2;
	}
	this->position.x = g_stageCameraPositions[this->stageNumber].x;
	this->position.y = g_stageCameraPositions[this->stageNumber].y;
	this->position.z = g_stageCameraPositions[this->stageNumber].z;
	this->target.x = g_stageCameraTargets[this->stageNumber].x;
	this->target.y = g_stageCameraTargets[this->stageNumber].y;
	this->target.z = g_stageCameraTargets[this->stageNumber].z;
	this->angles[0] = (int)(g_stageCameraAngles[this->stageNumber].x * (65536.0f / 360.0f));
	this->angles[1] = (int)(g_stageCameraAngles[this->stageNumber].y * (65536.0f / 360.0f));
	this->angles[2] = (int)(g_stageCameraAngles[this->stageNumber].z * (65536.0f / 360.0f));
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 42.0f;
	this->unused_0x178 = 0;
	this->unused_0x17C = 0;
	this->fade = 0.0f;
	this->fadeStep = 1.0f;
	this->tiltX = 0.0f;
	this->tiltY = 0.0f;
	this->unused_0x174 = 0.0f;
	this->map = (CModel *)FileGet(eFILETYPE_MAP, owner->file, eMAPDATA_MODEL, variant + 2);
	if (this->map != NULL) {
		SET_MODEL_FLAG(this->map, eMODELFLAG_LIT, TRUE);
	}
	for (int i = 0; i < 12; i++) {
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x6C + i);
		SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
	}
	for (int i = 12; i < 35; i++) {
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xB2 + i);
		if (this->sprites[i] != NULL) {
			SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
		}
	}
	this->childId = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
	new CCaption(owner, this->childId, eACTFLAG_SORTED2, this->stageNumber + eCAPTION_STAGENAME, NULL, eCAPTIONFLAG_HIGHER, -1);
	this->m_dwZSort = 0x15;
	this->scale = (1.0f - ((g_stageCameraPositions[eSTAGE_DOGENZAKAHILL].z - g_stageCameraTargets[eSTAGE_DOGENZAKAHILL].z) - (g_stageCameraPositions[this->stageNumber].z - g_stageCameraTargets[this->stageNumber].z)) * 0.014f) * 0.7f;
	this->hasPath = FALSE;
	PauseOptions * settings = owner->pauseOptions;
	this->pathTick = 0;
	this->pathCount = 0;
	this->pathIndex = 0;
	this->path = NULL;
	if (settings != NULL) {
		for (UINT i = 0; i < settings->mapObjectCnt; i++) {
			if (settings->mapObjects[i].type == eMAPSPRITE_ARROW) {
				this->hasPath = TRUE;
				this->pathCount = g_stagePathCounts[this->stageNumber];
				this->path = (D3DVECTOR *)FileGet(eFILETYPE_MAP, owner->file, eMAPDATA_TABLE, variant + 1);
				break;
			}
		}
	}
}

// Address: 0x00113C40
// Status: matching
// Deletes the effect of the map with it.
CPauseMap::~CPauseMap() {
	if (g_lpActMan->GetAction(this->childId) != NULL) {
		CActBase * child = g_lpActMan->GetAction(this->childId);
		if (child != NULL) {
			child->SetDelete(child);
			child->SetDeleteChild(child->m_lpChild);
		}
	}
}

// Address: 0x00113CD0
// Status: matching
// Deletes the map (and its children) when the pause screen is gone.
void CPauseMap::Exec0Default() {
	if (g_lpActMan->GetAction(eACTID_PAUSESCREEN) == NULL && this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x00113D00
// Status: matching
// Draws the marker of every tag that still has an unpainted mark. Unlike the map of a running mission it
// leaves out the tags that do not count (excludeFromTagProgress).
void CPauseMap::DrawTagMarkers() {
	D3DVECTOR v;
	CSysTagManagerChild * tag = g_lpTagManager.getTagList();
	if (tag != NULL) do {
		if (tag->active != 0 && tag->excludeFromTagProgress == 0) {
			UINT total = tag->GMarkCnt;
			UINT painted;
			for (painted = 0; painted < total; painted++) {
				if ((tag->frontTagState & (7 << (painted * 3))) == (7 << (painted * 3))) break;
			}
			if (painted < tag->GMarkCnt) {   // not total: the test would be left out
				PushMatrix();
				v.x = tag->data->position.x * 0.01f;
				v.y = tag->data->position.y * 0.01f;
				v.z = tag->data->position.z * 0.01f;
				TranslateCoord(&v.x);
				Scale(this->scale, this->scale, this->scale);
				if (this->sprites[eMAPSPRITE_TAG] != NULL) this->sprites[eMAPSPRITE_TAG]->Draw(NULL, 0.0f);
				PopMatrix();
			}
		}
		tag = tag->next;
	} while (tag != NULL);
}

// Address: 0x00113E00
// Status: matching
// Draws a person at every placement of every talk character.
void CPauseMap::DrawTalkMarkers() {
	for (TalkCharacterNode * character = g_talkRegistry.GetCharacters(); character != NULL; character = character->next) {
		for (UINT i = 0; i < character->entryCount; i++) {
			PushMatrix();
			Scale(0.01f, 0.01f, 0.01f);
			MultiMatrix(character->entries[i].matrix);
			Scale(this->scale, this->scale, this->scale);
			if (this->sprites[eMAPSPRITE_PERSON] != NULL) this->sprites[eMAPSPRITE_PERSON]->Draw(NULL, 0.0f);
			PopMatrix();
		}
	}
}

// The heading from one point to another, in 16-bit angles.
int CPauseMap::HeadingBetween(float * from, float * to) {
	float d[3];
	d[0] = to[0] - from[0];
	d[2] = to[2] - from[2];
	return ATan(d[0], d[2]);
}

// Address: 0x00113E90
// Status: matching
// Draws a mark at every soul that has spawned and not been collected.
void CPauseMap::DrawSoulMarkers() {
	for (GraffitiSoulNode * soul = g_graffitiSoulList.GetHead(); soul != NULL; soul = soul->next) {
		if (g_SaveData.IsSoulSpawnedUncollected(soul->soul.soulId)) {
			PushMatrix();
			Translate(soul->soul.position.x * 0.01f, soul->soul.position.y * 0.01f, soul->soul.position.z * 0.01f);
			Scale(this->scale, this->scale, this->scale);
			if (this->sprites[eMAPSPRITE_FLAG] != NULL) this->sprites[eMAPSPRITE_FLAG]->Draw(NULL, 0.0f);
			PopMatrix();
		}
	}
}

// Address: 0x00113F20
// Status: matching
// Draws the ball in a mission with one.
void CPauseMap::DrawBallMarker() {
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner->pauseOptions->missionKind == eMISSIONTYPE_BALL) {
		D3DVECTOR p;
		if (g_CarriedBall.GetPosition(&p)) {
			PushMatrix();
			p.x = p.x * 0.01f;
			p.y = p.y * 0.01f;
			p.z = p.z * 0.01f;
			TranslateCoord(&p.x);
			Scale(this->scale, this->scale, this->scale);
			if (this->sprites[eMAPSPRITE_BALL] != NULL) this->sprites[eMAPSPRITE_BALL]->Draw(NULL, 0.0f);
			PopMatrix();
		}
	}
}

inline void CPauseMap::Exec0Event() {
	Exec0Default();
}

// Address: 0x00113FD0
// Status: matching
// Draws the current flag in a mission with flags.
void CPauseMap::DrawFlagMarker() {
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner->pauseOptions->missionKind == eMISSIONTYPE_FLAGS || owner->pauseOptions->missionKind == eMISSIONTYPE_JETFLAG) {
		D3DVECTOR p;
		if (CurrentFlagPosition(&p)) {
			PushMatrix();
			p.x = p.x * 0.01f;
			p.y = p.y * 0.01f;
			p.z = p.z * 0.01f;
			TranslateCoord(&p.x);
			Scale(this->scale, this->scale, this->scale);
			if (this->sprites[eMAPSPRITE_FLAG] != NULL) this->sprites[eMAPSPRITE_FLAG]->Draw(NULL, 0.0f);
			PopMatrix();
		}
	}
}

// Address: 0x00114080
// Status: matching
// Steps the animation of the path: every sixth frame the marker moves to the next point.
void CPauseMap::StepPath() {
	if (this->hasPath != 0 && this->path != NULL) {
		this->pathTick++;
		if (this->pathTick >= 6) {
			this->pathTick = 0;
			this->pathIndex++;
			if (this->pathIndex >= this->pathCount) {
				this->pathIndex = 0;
			}
		}
	}
}

// Address: 0x001140D0
// Status: matching
// Draws the points of the path up to the marker, and the marker turned to the next point.
void CPauseMap::DrawPath() {
	if (this->hasPath != 0 && this->path != NULL) {
		PushMatrix();
		if (this->map != NULL) {
			TranslateNegativeCoord(&this->map->meshes[1].placement.position.x);
		}
		g_pMGameGLInterface->SetDepthBias(0.0f);
		for (int i = 0; i < this->pathIndex - 1; i++) {
			PushMatrix();
			TranslateCoord(&this->path[i].x);
			float s = this->scale * 1.5f;
			Scale(s, s, s);
			if (this->sprites[eMAPSPRITE_PATHPOINT] != NULL) this->sprites[eMAPSPRITE_PATHPOINT]->Draw(NULL, 0.0f);
			PopMatrix();
		}
		int next = this->pathIndex + 1;
		if (next >= this->pathCount) {
			next = 0;
		}
		D3DVECTOR d;
		d.x = this->path[next].x - this->path[this->pathIndex].x;
		d.y = this->path[next].y - this->path[this->pathIndex].y;
		d.z = this->path[next].z - this->path[this->pathIndex].z;
		int angle = ATan(d.x, d.z);
		if (this->sprites[eMAPSPRITE_ARROW] != NULL) {
			PushMatrix();
			TranslateCoord(&this->path[this->pathIndex].x);
			RotateY(angle + 0x8000);
			float s = this->scale * 0.7f;
			Scale(s, s, s);
			this->sprites[eMAPSPRITE_ARROW]->Draw(NULL, 0.0f);
			PopMatrix();
		}
		PopMatrix();
	}
}

// The frozen camera draws nothing.
inline void CPauseMap::DrawListFreezeCam(unsigned) {
}

// Address: 0x001145D0
// Status: matching
// CPauseMap::`scalar_deleting_destructor', generated with the vtable.

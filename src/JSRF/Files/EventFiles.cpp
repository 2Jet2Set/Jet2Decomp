/* JSRF Decompilation: JSRF/Files/EventFiles.cpp
FileManager's enemy free function and the event file readers.
*/

#include <string.h>
#include "FileTypeReaders.hpp"
#include "EffectAndStageObjFiles.hpp"
#include "../Event/ActSequence.hpp"
#include "../Player/PlayerItems.hpp"   // PlayerPart
#include "../Core/CTextureSlots.hpp"
#include "../Core/KeyframeAnimation.hpp" // CameraAnimFile

// The first section of an event's .bin: only the settings of the cloths are read
struct EventBinData {
	BYTE       unused_0x00[0x1648];
	PlayerPart cloths[1];           // 0x1648
};

void freeCurrentFile();
void RelocateSection(FileSection * file);

// Address: 0x00028860
// Status: matching
// Frees the files and the tables of an enemy (the models are deleted through their
// destructors, the textures released).
void FileManager::freeEnemy(UINT id) {
	EnemyFile * record = &this->enemyRecords[id];
	UINT i;
	record->present = FALSE;
	if (record->collisions != NULL) {
		operator delete(record->collisions);
		record->collisions = NULL;
	}
	if (record->animations != NULL) {
		operator delete(record->animations);
		record->animations = NULL;
	}
	if (record->partTextures != NULL) {
		operator delete(record->partTextures);
		record->partTextures = NULL;
	}
	if (record->models != NULL) {
		for (i = 0; i < record->modelCount; i++) {
			if (record->models[i] != NULL) {
				delete record->models[i];
			}
		}
		operator delete(record->models);
		record->models = NULL;
	}
	if (record->textureKeys != NULL) {
		for (i = 0; i < record->textureCount; i++) {
			g_textureSlots.ReleaseTexture(record->textureKeys[i]);
		}
		operator delete(record->textureKeys);
		record->textureKeys = NULL;
	}
	if (record->file != NULL) {
		VirtualFree(record->file, 0, MEM_RELEASE);
		record->file = NULL;
	}
	ReleaseEffects(g_enemyEffectFiles[id]);
	ReleaseWavInfo(g_EnemySoundFileMap[id]);
}

// The flags of the models of each enemy (see ParseEnemyDat). The enemy's function in initializers points
// modelFlags at its table.
extern UINT g_akumuModelFlags[16];
extern UINT g_armModelFlags[10];
extern UINT g_armedModelFlags[3];
extern UINT g_barricadModelFlags[4];
extern UINT g_benzModelFlags[4];
extern UINT g_effectModelFlags[4];
extern UINT g_fireModelFlags[5];
extern UINT g_harrierModelFlags[7];
extern UINT g_hayashiModelFlags[13];
extern UINT g_heliModelFlags[5];
extern UINT g_keikanModelFlags[2];
extern UINT g_kigurumiModelFlags[5];
extern UINT g_lastStageModelFlags[4];
extern UINT g_lightModelFlags[5];
extern UINT g_manikinModelFlags[1];
extern UINT g_noiseModelFlags[2];
extern UINT g_patcarModelFlags[5];
extern UINT g_roboModelFlags[8];
extern UINT g_switchModelFlags[6];
extern UINT g_tankModelFlags[4];
extern UINT g_towerModelFlags[6];
extern UINT g_trainModelFlags[6];
extern UINT g_zakoModelFlags[3];

// Address: 0x00028960
// Status: matching
void FileManager::SetAkumuModelFlags() {
	this->enemyReader.modelFlags = g_akumuModelFlags;
}

// Address: 0x00028970
// Status: matching
void FileManager::SetArmModelFlags() {
	this->enemyReader.modelFlags = g_armModelFlags;
}

// Address: 0x00028980
// Status: matching
void FileManager::SetArmedModelFlags() {
	this->enemyReader.modelFlags = g_armedModelFlags;
}

// Address: 0x00028990
// Status: matching
void FileManager::SetBarricadModelFlags() {
	this->enemyReader.modelFlags = g_barricadModelFlags;
}

// Address: 0x000289a0
// Status: matching
void FileManager::SetBenzModelFlags() {
	this->enemyReader.modelFlags = g_benzModelFlags;
}

// Address: 0x000289b0
// Status: matching
void FileManager::SetEffectModelFlags() {
	this->enemyReader.modelFlags = g_effectModelFlags;
}

// Address: 0x000289c0
// Status: matching
void FileManager::SetFireModelFlags() {
	this->enemyReader.modelFlags = g_fireModelFlags;
}

// Address: 0x000289d0
// Status: matching
void FileManager::SetHarrierModelFlags() {
	this->enemyReader.modelFlags = g_harrierModelFlags;
}

// Address: 0x000289e0
// Status: matching
void FileManager::SetHayashiModelFlags() {
	this->enemyReader.modelFlags = g_hayashiModelFlags;
}

// Address: 0x000289f0
// Status: matching
void FileManager::SetHeliModelFlags() {
	this->enemyReader.modelFlags = g_heliModelFlags;
}

// Address: 0x00028a00
// Status: matching
void FileManager::SetKeikanModelFlags() {
	this->enemyReader.modelFlags = g_keikanModelFlags;
}

// Address: 0x00028a10
// Status: matching
void FileManager::SetKigurumiModelFlags() {
	this->enemyReader.modelFlags = g_kigurumiModelFlags;
}

// Address: 0x00028a20
// Status: matching
void FileManager::SetLastStageModelFlags() {
	this->enemyReader.modelFlags = g_lastStageModelFlags;
}

// Address: 0x00028a30
// Status: matching
void FileManager::SetLightModelFlags() {
	this->enemyReader.modelFlags = g_lightModelFlags;
}

// Address: 0x00028a40
// Status: matching
void FileManager::SetManikinModelFlags() {
	this->enemyReader.modelFlags = g_manikinModelFlags;
}

// Address: 0x00028a50
// Status: matching
void FileManager::SetNoiseModelFlags() {
	this->enemyReader.modelFlags = g_noiseModelFlags;
}

// Address: 0x00028a60
// Status: matching
void FileManager::SetPatcarModelFlags() {
	this->enemyReader.modelFlags = g_patcarModelFlags;
}

// Address: 0x00028a70
// Status: matching
void FileManager::SetRoboModelFlags() {
	this->enemyReader.modelFlags = g_roboModelFlags;
}

// A vertex of the model of the enemy 12 whose normals SetHorizontalNormals writes (0x20 bytes)
struct EnemyVertex {
	D3DVECTOR position;
	D3DVECTOR normal;
	float     u;
	float     v;
};

// Address: 0x00028A80
// Status: matching
// Replaces the normal of every vertex of the sixth model of the enemy 12 by the
// normalized horizontal direction of its position.
void FileManager::SetHorizontalNormals() {
	CModel * model = this->enemyRecords[12].models[5];
	EnemyVertex * vertices;
	UINT count;
	model->entryList->LockVertices(model->meshes->entry, (BYTE * *)&vertices, &count, 0);
	for (UINT i = 0; i < count; ) {
		D3DVECTOR direction;
		direction.x = vertices->position.x;
		direction.y = 0.0f;
		direction.z = vertices->position.z;
		vNormalized(&direction, &direction);
		vCopy(&vertices->normal, &direction);
		i++;
		vertices++;
	}
	model->entryList->UnlockVertices(model->meshes->entry);
}

// Address: 0x00028b30
// Status: matching
void FileManager::SetSwitchModelFlags() {
	this->enemyReader.modelFlags = g_switchModelFlags;
}

// Address: 0x00028b40
// Status: matching
void FileManager::SetTankModelFlags() {
	this->enemyReader.modelFlags = g_tankModelFlags;
}

// Address: 0x00028b50
// Status: matching
void FileManager::SetTowerModelFlags() {
	this->enemyReader.modelFlags = g_towerModelFlags;
}

// Address: 0x00028b60
// Status: matching
void FileManager::SetTrainModelFlags() {
	this->enemyReader.modelFlags = g_trainModelFlags;
}

// Address: 0x00028b70
// Status: matching
void FileManager::SetZakoModelFlags() {
	this->enemyReader.modelFlags = g_zakoModelFlags;
}

// Address: 0x00028B80
// Status: matching
// Starts the read of an event: makes its scene (EventData), unless it is loaded.
BOOL FileManager::initEvent(UINT id) {
	this->eventReader.eventId = id;
	if (this->events[id] != NULL) {
		this->eventState.progress = 4;
		return TRUE;
	}
	EventData * info = (EventData *)operator new(sizeof(EventData));
	BOOL ok = FALSE;
	this->events[id] = info;
	if (info != NULL) {
		memset(info, 0, sizeof(EventData));
		this->events[id]->eventId = id;
		this->eventReader.reading = TRUE;
		this->eventState.language = g_Language.Get();
		this->eventState.progress = 0;
		ok = TRUE;
	}
	return ok;
}

// Address: 0x00028C10
// Status: matching
BOOL FileManager::checkEvent(UINT id) {
	return this->eventLoaded[id];
}

// Address: 0x00028C20
// Status: matching
// y selects what is returned: 0 the scene, 1 the model z of a part, 2 the motion z.
void * FileManager::getEvent(UINT id, UINT y, UINT z) {
	EventData * info = this->events[id];
	switch (y) {
	case eEVENTDATA_FILE:
		return info;
	case eEVENTDATA_PART:
		return &info->parts[id][z];   // the part has the number of the event, as nothing else is passed
	case eEVENTDATA_MOTION:
		return info->motions[z];
	}
	return NULL;
}

// Address: 0x00028C60
// Status: matching
// Builds the scene of an event from its .dat file: the header, the tracks of each entity (paths, motions,
// scenes, follows, ...), the tracks of the scene itself and the names of the files it uses, without the part
// up to "jet2\". Every track is a count followed by that many entries. lang is not used.
static void parseEventDatScene(FileSectionEntry * part, EventData * eventInfo, eLANGUAGE lang) {
	UINT i;
	char name[260];
	UINT length;
	UINT * filePos = (UINT *)(part + 3);
	eventInfo->frameCount = *filePos++;
	eventInfo->regionsFollowEye = *filePos++;
	eventInfo->unused_0x10 = *filePos++;
	eventInfo->drawStageObjects = *filePos++;
	eventInfo->entityCount = *filePos++;
	eventInfo->records = (EventEntityRecord *)operator new(eventInfo->entityCount * sizeof(EventEntityRecord));
	memset(eventInfo->records, 0, eventInfo->entityCount * sizeof(EventEntityRecord));
	for (i = 0; i < eventInfo->entityCount; i++) {
		EventEntityRecord * actor = &eventInfo->records[i];
		actor->unused_0x00 = *filePos++;
		actor->kind = *filePos++;
		actor->hasPlayerModel = *filePos++;
		actor->unused_0x0C = *filePos++;
		actor->unused_0x10 = *filePos++;
		actor->pathCount = *filePos++;
		if (actor->pathCount != 0) {
			actor->pathIds = (int *)operator new(actor->pathCount * 4);
			actor->pathStart = (UINT *)operator new(actor->pathCount * 4);
			actor->pathEnd = (UINT *)operator new(actor->pathCount * 4);
		}
		for (UINT j = 0; j < actor->pathCount; j++) {
			actor->pathIds[j] = *filePos++;
			actor->pathStart[j] = *filePos++;
			actor->pathEnd[j] = *filePos++;
		}
		actor->spanCount = *filePos++;
		if (actor->spanCount != 0) {
			actor->spanValueIndices = (UINT *)operator new(actor->spanCount * 4);
			actor->spanStart = (UINT *)operator new(actor->spanCount * 4);
			actor->spanEnd = (UINT *)operator new(actor->spanCount * 4);
		}
		for (UINT j = 0; j < actor->spanCount; j++) {
			actor->spanValueIndices[j] = *filePos++;
			actor->spanStart[j] = *filePos++;
			actor->spanEnd[j] = *filePos++;
		}
		actor->motionCount = *filePos++;
		if (actor->motionCount != 0) {
			actor->motions = (int *)operator new(actor->motionCount * 4);
			actor->motionStart = (UINT *)operator new(actor->motionCount * 4);
			actor->motionEnd = (UINT *)operator new(actor->motionCount * 4);
			actor->motionLoop = (int *)operator new(actor->motionCount * 4);
			actor->motionOffset = (UINT *)operator new(actor->motionCount * 4);
			actor->motionRandom = (int *)operator new(actor->motionCount * 4);
			actor->unused_0x50 = (UINT *)operator new(actor->motionCount * 4);
			actor->motionSpeed = (float *)operator new(actor->motionCount * 4);
		}
		for (UINT j = 0; j < actor->motionCount; j++) {
			actor->motions[j] = *filePos++;
			actor->motionStart[j] = *filePos++;
			actor->motionEnd[j] = *filePos++;
			actor->motionLoop[j] = *filePos++;
			actor->motionOffset[j] = *filePos++;
			actor->motionRandom[j] = *filePos++;
			actor->unused_0x50[j] = *filePos++;
			actor->motionSpeed[j] = *(float *)filePos++;
		}
		actor->sceneCount = *filePos++;
		if (actor->sceneCount != 0) {
			actor->sceneAnimationIds = (UINT *)operator new(actor->sceneCount * 4);
			actor->sceneStart = (UINT *)operator new(actor->sceneCount * 4);
			actor->sceneEnd = (UINT *)operator new(actor->sceneCount * 4);
			actor->sceneFlags = (int *)operator new(actor->sceneCount * 4);
			actor->sceneFrame = (UINT *)operator new(actor->sceneCount * 4);
			actor->sceneParent = (UINT *)operator new(actor->sceneCount * 4);
			actor->scenePosition = (D3DVECTOR *)operator new(actor->sceneCount * 12);
			actor->sceneAngle = (D3DVECTOR *)operator new(actor->sceneCount * 12);
			actor->sceneSpeed = (float *)operator new(actor->sceneCount * 4);
		}
		for (UINT j = 0; j < actor->sceneCount; j++) {
			actor->sceneAnimationIds[j] = *filePos++;
			actor->sceneStart[j] = *filePos++;
			actor->sceneEnd[j] = *filePos++;
			actor->sceneSpeed[j] = *(float *)filePos++;
			actor->sceneFlags[j] = *filePos++;
			actor->sceneFrame[j] = *filePos++;
			actor->sceneParent[j] = *filePos++;
			actor->scenePosition[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
			actor->sceneAngle[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
		}
		actor->followCount = *filePos++;
		if (actor->followCount != 0) {
			actor->followStart = (UINT *)operator new(actor->followCount * 4);
			actor->followEnd = (UINT *)operator new(actor->followCount * 4);
			actor->followActor = (int *)operator new(actor->followCount * 4);
			actor->followOffset = (D3DVECTOR *)operator new(actor->followCount * 12);
		}
		for (UINT j = 0; j < actor->followCount; j++) {
			actor->followStart[j] = *filePos++;
			actor->followEnd[j] = *filePos++;
			actor->followActor[j] = *filePos++;
			actor->followOffset[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
		}
		actor->turnCount = *filePos++;
		if (actor->turnCount != 0) {
			actor->turnValues = (int *)operator new(actor->turnCount * 4);
			actor->turnKeys = (UINT *)operator new(actor->turnCount * 4);
			actor->turnEased = (int *)operator new(actor->turnCount * 4);
		}
		for (UINT j = 0; j < actor->turnCount; j++) {
			actor->turnValues[j] = *filePos++;
			actor->turnKeys[j] = *filePos++;
			actor->turnEased[j] = *filePos++;
		}
		actor->angleCount = *filePos++;
		if (actor->angleCount != 0) {
			actor->angleValues = (int *)operator new(actor->angleCount * 4);
			actor->angleKeys = (UINT *)operator new(actor->angleCount * 4);
			actor->angleEased = (int *)operator new(actor->angleCount * 4);
		}
		for (UINT j = 0; j < actor->angleCount; j++) {
			actor->angleValues[j] = *filePos++;
			actor->angleKeys[j] = *filePos++;
			actor->angleEased[j] = *filePos++;
		}
		actor->fovCount = *filePos++;
		if (actor->fovCount != 0) {
			actor->fovValues = (int *)operator new(actor->fovCount * 4);
			actor->fovKeys = (UINT *)operator new(actor->fovCount * 4);
			actor->fovEased = (int *)operator new(actor->fovCount * 4);
		}
		for (UINT j = 0; j < actor->fovCount; j++) {
			actor->fovValues[j] = *filePos++;
			actor->fovKeys[j] = *filePos++;
			actor->fovEased[j] = *filePos++;
		}
		actor->cues.count = *filePos++;
		if (actor->cues.count != 0) {
			actor->cues.start = (UINT *)operator new(actor->cues.count * 4);
			actor->cues.stop = (UINT *)operator new(actor->cues.count * 4);
			actor->cues.sound = (UINT *)operator new(actor->cues.count * 4);
			actor->cues.volume = (UINT *)operator new(actor->cues.count * 4);
			actor->cues.unused_0x14 = (UINT *)operator new(actor->cues.count * 4);
			actor->cues.position = (D3DVECTOR *)operator new(actor->cues.count * 12);
			actor->cues.model = (int *)operator new(actor->cues.count * 4);
			actor->cues.part = (int *)operator new(actor->cues.count * 4);
		}
		for (UINT j = 0; j < actor->cues.count; j++) {
			actor->cues.start[j] = *filePos++;
			actor->cues.stop[j] = *filePos++;
			actor->cues.sound[j] = *filePos++;
			actor->cues.volume[j] = *filePos++;
			actor->cues.unused_0x14[j] = *filePos++;
			actor->cues.position[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
			actor->cues.model[j] = *filePos++;
			actor->cues.part[j] = *filePos++;
		}
		actor->lookCount = *filePos++;
		if (actor->lookCount != 0) {
			actor->lookFrame = (UINT *)operator new(actor->lookCount * 4);
			actor->lookSlot = (UINT *)operator new(actor->lookCount * 4);
			actor->lookValue = (int *)operator new(actor->lookCount * 4);
		}
		for (UINT j = 0; j < actor->lookCount; j++) {
			actor->lookFrame[j] = *filePos++;
			actor->lookSlot[j] = *filePos++;
			actor->lookValue[j] = *filePos++;
		}
		actor->effects.count = *filePos++;
		if (actor->effects.count != 0) {
			actor->effects.start = (UINT *)operator new(actor->effects.count * 4);
			actor->effects.stop = (UINT *)operator new(actor->effects.count * 4);
			actor->effects.kind = (UINT *)operator new(actor->effects.count * 4);
			actor->effects.model = (UINT *)operator new(actor->effects.count * 4);
			actor->effects.part = (UINT *)operator new(actor->effects.count * 4);
			actor->effects.position = (D3DVECTOR *)operator new(actor->effects.count * 12);
			actor->effects.direction = (D3DVECTOR *)operator new(actor->effects.count * 12);
			actor->effects.unused_0x20 = (UINT *)operator new(actor->effects.count * 4);
		}
		for (UINT j = 0; j < actor->effects.count; j++) {
			actor->effects.start[j] = *filePos++;
			actor->effects.stop[j] = *filePos++;
			actor->effects.kind[j] = *filePos++;
			actor->effects.model[j] = *filePos++;
			actor->effects.part[j] = *filePos++;
			actor->effects.position[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
			actor->effects.direction[j] = *(D3DVECTOR *)filePos;
			filePos += 3;
		}
		actor->voiceCount = *filePos++;
		if (actor->voiceCount != 0) {
			actor->voiceStart = (UINT *)operator new(actor->voiceCount * 4);
			actor->voiceStop = (UINT *)operator new(actor->voiceCount * 4);
			actor->voiceAnimation = (int *)operator new(actor->voiceCount * 4);
		}
		for (UINT j = 0; j < actor->voiceCount; j++) {
			actor->voiceStart[j] = *filePos++;
			actor->voiceStop[j] = *filePos++;
			actor->voiceAnimation[j] = *filePos++;
			filePos += 2;
		}
	}
	// the lists of the scene
	eventInfo->fades.count = *filePos++;
	if (eventInfo->fades.count != 0) {
		eventInfo->fades.frames = (int *)operator new(eventInfo->fades.count * 4);
		eventInfo->fades.durations = (UINT *)operator new(eventInfo->fades.count * 4);
		eventInfo->fades.toBlack = (int *)operator new(eventInfo->fades.count * 4);
		eventInfo->fades.white = (int *)operator new(eventInfo->fades.count * 4);
	}
	for (i = 0; i < eventInfo->fades.count; i++) {
		eventInfo->fades.frames[i] = *filePos++;
		eventInfo->fades.durations[i] = *filePos++;
		eventInfo->fades.toBlack[i] = *filePos++;
		eventInfo->fades.white[i] = *filePos++;
	}
	eventInfo->soundList.count = *filePos++;
	if (eventInfo->soundList.count != 0) {
		eventInfo->soundList.frames = (int *)operator new(eventInfo->soundList.count * 4);
		eventInfo->soundList.list = (int *)operator new(eventInfo->soundList.count * 4);
	}
	for (i = 0; i < eventInfo->soundList.count; i++) {
		eventInfo->soundList.frames[i] = *filePos++;
		eventInfo->soundList.list[i] = *filePos++;
	}
	eventInfo->pathCount = *filePos++;
	if (eventInfo->pathCount != 0) {
		eventInfo->pathPointCount = (int *)operator new(eventInfo->pathCount * 4);
		eventInfo->pathEased = (int *)operator new(eventInfo->pathCount * 4);
		eventInfo->pathTilts = (int *)operator new(eventInfo->pathCount * 4);
		eventInfo->pathPoints = (D3DVECTOR **)operator new(eventInfo->pathCount * 4);
		eventInfo->pathValues = (DWORD **)operator new(eventInfo->pathCount * 4);
	}
	for (i = 0; i < eventInfo->pathCount; i++) {
		eventInfo->pathEased[i] = *filePos++;
		eventInfo->pathTilts[i] = *filePos++;
		eventInfo->pathPointCount[i] = *filePos++;
		eventInfo->pathPoints[i] = (D3DVECTOR *)operator new(eventInfo->pathPointCount[i] * 12);
		memcpy(eventInfo->pathPoints[i], filePos, eventInfo->pathPointCount[i] * 12);
		filePos += eventInfo->pathPointCount[i] * 3;
		eventInfo->pathValues[i] = (DWORD *)operator new(eventInfo->pathPointCount[i] * 4);
		memcpy(eventInfo->pathValues[i], filePos, eventInfo->pathPointCount[i] * 4);
		filePos += eventInfo->pathPointCount[i];
	}
	if (eventInfo->pathCount != 0) {
		eventInfo->curves = (EaseKey **)operator new(eventInfo->pathCount * 4);
		memset(eventInfo->curves, 0, eventInfo->pathCount * 4);
	}
	for (i = 0; i < eventInfo->pathCount; i++) {
		if (eventInfo->pathEased[i] != 0) {
			eventInfo->curves[i] = (EaseKey *)operator new(0x4B0);
			memcpy(eventInfo->curves[i], filePos, 0x4B0);
			filePos += 300;
		}
	}
	eventInfo->spanValueCount = *filePos++;
	if (eventInfo->spanValueCount != 0) {
		eventInfo->spanValues = (UINT *)operator new(eventInfo->spanValueCount * 4);
		memcpy(eventInfo->spanValues, filePos, eventInfo->spanValueCount * 4);
		filePos += eventInfo->spanValueCount;
	}
	eventInfo->motionFileCount = *filePos++;
	eventInfo->extraMotionCount = *filePos++;
	if (eventInfo->motionFileCount != 0) {
		eventInfo->motionNames = (char **)operator new(eventInfo->motionFileCount * 4);
		eventInfo->motionFromEnemy = (int *)operator new(eventInfo->motionFileCount * 4);
		eventInfo->unused_0x54 = (UINT *)operator new(eventInfo->motionFileCount * 4);
		eventInfo->motionEnemyIndex = (int *)operator new(eventInfo->motionFileCount * 4);
		eventInfo->motionHeaders = (void **)operator new(eventInfo->motionFileCount * 4);
	}
	for (i = 0; i < eventInfo->motionFileCount; i++) {
		eventInfo->motionFromEnemy[i] = *filePos++;
		eventInfo->unused_0x54[i] = *filePos++;
		eventInfo->motionEnemyIndex[i] = *filePos++;
		eventInfo->motionHeaders[i] = operator new(0x18);
		memcpy(eventInfo->motionHeaders[i], filePos, 0x18);
		strcpy(name, (char *)(filePos + 6));
		filePos += 6;
		length = strlen(name) + 1;
		char * found = strstr(name, "jet2\\");
		if (found != NULL) {
			*found = '\0';
			strcat(name, found + 5);
		}
		eventInfo->motionNames[i] = (char *)operator new(length);
		strcpy(eventInfo->motionNames[i], name);
		filePos = (UINT *)((BYTE *)filePos + length);
		UINT rest = (UINT)filePos & 3;
		UINT padding;
		if (rest != 0) {
			padding = 4 - rest;
		} else {
			padding = 0;
		}
		filePos = (UINT *)((BYTE *)filePos + padding);
	}
	eventInfo->kindCount = *filePos++;
	if (eventInfo->kindCount != 0) {
		eventInfo->kindNames = (char **)operator new(eventInfo->kindCount * 4);
		eventInfo->hasOutline = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->drawMode = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->textureKeyKind = (UINT *)operator new(eventInfo->kindCount * 4);
		eventInfo->isLayered = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->playerSlot = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->hasShadowModel = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->unused_0x84 = (UINT *)operator new(eventInfo->kindCount * 4);
		eventInfo->partSource = (UINT *)operator new(eventInfo->kindCount * 4);
		eventInfo->characterIds = (int *)operator new(eventInfo->kindCount * 4);
		eventInfo->unused_0x90 = (UINT *)operator new(eventInfo->kindCount * 4);
		eventInfo->isLoaded = (int *)operator new(eventInfo->kindCount * 4);
	}
	for (i = 0; i < eventInfo->kindCount; i++) {
		eventInfo->hasOutline[i] = *filePos++;
		eventInfo->drawMode[i] = *filePos++;
		eventInfo->textureKeyKind[i] = *filePos++;
		eventInfo->isLayered[i] = *filePos++;
		eventInfo->playerSlot[i] = *filePos++;
		eventInfo->hasShadowModel[i] = *filePos++;
		eventInfo->unused_0x84[i] = *filePos++;
		eventInfo->partSource[i] = *filePos++;
		eventInfo->characterIds[i] = *filePos++;
		eventInfo->unused_0x90[i] = *filePos++;
		strcpy(name, (char *)filePos);
		length = strlen(name) + 1;
		char * found = strstr(name, "jet2\\");
		if (found != NULL) {
			*found = '\0';
			strcat(name, found + 5);
		} else {
			found = strstr(name, "Jet2\\");
			if (found != NULL) {
				*found = '\0';
				strcat(name, found + 5);
			}
		}
		eventInfo->kindNames[i] = (char *)operator new(length);
		strcpy(eventInfo->kindNames[i], name);
		filePos = (UINT *)((BYTE *)filePos + length);
		UINT rest = (UINT)filePos & 3;
		UINT padding;
		if (rest != 0) {
			padding = 4 - rest;
		} else {
			padding = 0;
		}
		filePos = (UINT *)((BYTE *)filePos + padding);
	}
	eventInfo->sceneAnimationCount = *filePos++;
	if (eventInfo->sceneAnimationCount != 0) {
		eventInfo->sceneAnimationNames = (char **)operator new(eventInfo->sceneAnimationCount * 4);
	}
	for (i = 0; i < eventInfo->sceneAnimationCount; i++) {
		strcpy(name, (char *)filePos);
		length = strlen(name) + 1;
		char * found = strstr(name, "jet2\\");
		if (found != NULL) {
			*found = '\0';
			strcat(name, found + 5);
		}
		eventInfo->sceneAnimationNames[i] = (char *)operator new(length);
		strcpy(eventInfo->sceneAnimationNames[i], name);
		filePos = (UINT *)((BYTE *)filePos + length);
	}
}

// Address: 0x00029F50
// Status: matching
// The text of the event. Each of the five languages has six parallel tables of its lines; the texts, whose
// pages end in "$r", are copied for the current language only.
static void parseEventDatDialogue(EventData * info, UINT * file, eLANGUAGE lang) {
	UINT i;
	UINT j;
	UINT k;
	info->language = lang;
	info->unused_0x17C = *file++;
	info->unused_0x180 = *file++;
	info->charDelay = *file++;
	if (lang == eLANGUAGE_JA) {
		info->charDelay = 3;
	} else {
		info->charDelay = 1;
	}
	info->showBars = *file++;
	for (i = 0; i < 5; i++) {
		info->lineCounts[i] = *file++;
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->pageCounts[i] = (UINT *)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->pageCounts[i][j] = *file++;
			}
		}
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->lineCharacters[i] = (int *)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->lineCharacters[i][j] = *file++;
			}
		}
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->lineStyles[i] = (int *)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->lineStyles[i][j] = *file++;
			}
		}
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->secondBoxFlags[i] = (int *)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->secondBoxFlags[i][j] = *file++;
			}
		}
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->lineWaits[i] = (int *)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->lineWaits[i][j] = *file++;
			}
		}
	}
	for (i = 0; i < 5; i++) {
		if (info->lineCounts[i] > 0) {
			info->pageFrames[i] = (int **)operator new(info->lineCounts[i] * 4);
			for (j = 0; j < info->lineCounts[i]; j++) {
				info->pageFrames[i][j] = (int *)operator new(info->pageCounts[i][j] * 4);
				for (k = 0; k < info->pageCounts[i][j]; k++) {
					info->pageFrames[i][j][k] = *file++;
				}
			}
		}
	}
	char * text = (char *)file;
	for (i = 0; i < (UINT)lang; i++) {
		for (j = 0; j < info->lineCounts[i]; j++) {
			for (k = 0; k < info->pageCounts[i][j]; k++) {
				while (!(text[0] == '$' && text[1] == 'r')) text++;
				text += 2;
			}
		}
	}
	char * end = text;
	info->texts = (char **)operator new(info->lineCounts[lang] * 4);
	for (i = 0; i < info->lineCounts[lang]; i++) {
		k = 0;
		for (;;) {
			if (end[0] == '$' && end[1] == 'r') {
				end += 2;
				k++;
				if (k >= info->pageCounts[lang][i]) break;
			}
			end++;
		}
		UINT size = end - text + 1;
		info->texts[i] = (char *)operator new(size);
		memcpy(info->texts[i], text, size);
		info->texts[i][size - 1] = '\0';
		text = end;
	}
}

// Address: 0x0002A2B0
// Status: matching
// Makes the models of the parts that are the event's own (partSource 1). Each part has room for 30
// models; the file fills the first.
static void parseEventDatModels(EventData * info, FileSectionEntry * part) {
	if (info->kindCount != 0) {
		info->partCount = (int *)operator new(info->kindCount * 4);
		memset(info->partCount, 0, info->kindCount * 4);
		info->parts = (CModel ***)operator new(info->kindCount * 4);
		memset(info->parts, 0, info->kindCount * 4);
		for (int i = 0; i < (int)info->kindCount; i++) {
			info->parts[i] = (CModel **)operator new(30 * sizeof(CModel *));
			memset(info->parts[i], 0, 30 * sizeof(CModel *));
		}
		part++;
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (int i = 0; i < (int)info->kindCount; i++) {
			info->isLoaded[i] = 1;
			if (info->partSource[i] == 1) {
				FileSectionEntry * cur = entry;
				entry += 2;
				RelocateModel((FileSection *)(entry - 1), (ModelNode *)entry);
				info->partCount[i]++;
				if (info->isLayered[i] == 0) {
					info->parts[i][0] = new CModel;
				} else {
					info->parts[i][0] = new CLayeredModel;
					((CLayeredModel *)info->parts[i][0])->stage23Key = eTEXTUREKEY_MARK1;
				}
				CModel * model = info->parts[i][0];
				SET_MODEL_FLAG(model, eMODELFLAG_SKINNED, TRUE);
				SET_MODEL_FLAG(model, eMODELFLAG_CULLED, FALSE);
				SET_MODEL_FLAG(model, eMODELFLAG_WHOLEONLY, FALSE);
				if (info->hasOutline[i] != 0) {
					model->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
				} else {
					model->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
				}
				if (info->textureKeyKind[i] == 0) model->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
				else model->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
				if (model->wholeMesh != 0) model->drawMode = g_eventDrawModesWithSecondMesh[info->drawMode[i]];
				else model->drawMode = g_eventDrawModesWithoutSecondMesh[info->drawMode[i]];
				model->shaderIndex = 1;
				entry = NEXT_ENTRY(part, cur);
			}
		}
	}
}

// Address: 0x0002A500
// Status: matching

static void parseEventDatShadows(EventData * info, FileSectionEntry * part) {
	if (info->kindCount != 0) {
		info->shadowModels = (CShadowModel **)operator new(info->kindCount * 4);
		memset(info->shadowModels, 0, info->kindCount * 4);
		part++;
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (int i = 0; i < (int)info->kindCount; i++) {
			if (info->hasShadowModel[i] != 0 && info->partSource[i] == 1) {
				FileSectionEntry * cur = entry;
				entry += 2;
				RelocateModel((FileSection *)(entry - 1), (ModelNode *)entry);
				info->shadowModels[i] = new CShadowModel;
				SET_MODEL_FLAG(info->shadowModels[i], eMODELFLAG_SKINNED, TRUE);
				info->shadowModels[i]->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
				entry = NEXT_ENTRY(part, cur);
			}
		}
	}
}

// Address: 0x0002A640
// Status: matching
// Makes the models of one of the three kinds of looks, a section each.
static void parseEventDatLookModels(EventData * info, FileSectionEntry * part, int kind) {
	part++;
	info->lookModelCounts[kind] = ((FileSection *)part)->count;
	if (info->lookModelCounts[kind] > 0) {
		CModel ** models;
		switch (kind) {   // another kind would leave models unset; readEvent passes 0 to 2
		// a defect without effect: this clears clothModels, not the new table, and clothCount is still 0
		case 2: models = info->lookModels[2] = (CModel **)operator new(info->lookModelCounts[kind] * 4); memset(info->clothModels, 0, info->clothCount * 4); break;
		case 1: models = info->lookModels[1] = (CModel **)operator new(info->lookModelCounts[kind] * 4); memset(info->clothModels, 0, info->clothCount * 4); break;
		case 0: models = info->lookModels[0] = (CModel **)operator new(info->lookModelCounts[kind] * 4); memset(info->clothModels, 0, info->clothCount * 4); break;
		}
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (UINT i = 0; i < info->lookModelCounts[kind]; i++) {
			FileSectionEntry * cur = entry;
			entry += 2;
			RelocateModel((FileSection *)(entry - 1), (ModelNode *)entry);
			models[i] = new CModel;
			SET_MODEL_FLAG(models[i], eMODELFLAG_SKINNED, TRUE);
			SET_MODEL_FLAG(models[i], eMODELFLAG_CULLED, FALSE);
			SET_MODEL_FLAG(models[i], eMODELFLAG_WHOLEONLY, FALSE);
			models[i]->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
			models[i]->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
			models[i]->drawMode = models[i]->wholeMesh != 0 ? eMODELDRAW_WHOLEBYMATERIAL : eMODELDRAW_BYMATERIAL;
			entry = NEXT_ENTRY(part, cur);
		}
	}
}

// Address: 0x0002A7D0
// Status: matching
static void parseEventDatClothModels(EventData * info, FileSectionEntry * part) {
	part++;
	info->clothCount = ((FileSection *)part)->count;
	if (info->clothCount > 0) {
		info->clothModels = (CModel **)operator new(info->clothCount * 4);
		memset(info->clothModels, 0, info->clothCount * 4);
		info->clothGrids = (CClothGrid **)operator new(info->clothCount * 4);
		// a defect: this clears clothModels again, not clothGrids; CreateClothGrids
		// fills every one of those later
		memset(info->clothModels, 0, info->clothCount * 4);
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (UINT i = 0; i < info->clothCount; i++) {
			FileSectionEntry * cur = entry;
			entry += 2;
			RelocateModel((FileSection *)(entry - 1), (ModelNode *)entry);
			info->clothModels[i] = new CModel;
			CModel * model = info->clothModels[i];
			SET_MODEL_FLAG(model, eMODELFLAG_SKINNED, TRUE);
			SET_MODEL_FLAG(model, eMODELFLAG_CULLED, FALSE);
			SET_MODEL_FLAG(model, eMODELFLAG_WHOLEONLY, FALSE);
			model->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
			model->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
			model->drawMode = model->wholeMesh != 0 ? eMODELDRAW_WHOLEBYMATERIAL : eMODELDRAW_BYMATERIAL;
			entry = NEXT_ENTRY(part, cur);
		}
	}
}

// Address: 0x0002A940
// Status: matching
static void parseEventDatTextures(EventData * info, FileSectionEntry * part) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	info->textureCount = ((FileSection *)part)->count;
	if (info->textureCount > 0) {
		info->textures = (DWORD *)operator new(info->textureCount * 4);
		for (UINT i = 0; i < info->textureCount; i++) {
			info->textures[i] = g_textureSlots.ParseTexture(entry + 1);
			entry = NEXT_ENTRY(part, entry);
		}
	}
}

// Address: 0x0002A9B0
// Status: matching
static void BindPartModelTextures(EventData * info, FileSectionEntry * part) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < info->kindCount; i++) {
		if (info->partSource[i] == 1) {
			info->partTextures[i] = (UINT *)(entry + 1);
			info->parts[i][0]->partTextures = info->partTextures[i];
			entry = NEXT_ENTRY(part, entry);
		}
	}
}

// Address: 0x0002AA10
// Status: matching
static void BindClothModelTextures(FileSectionEntry * part, EventData * info) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < ((FileSection *)part)->count; i++) {
		info->clothModels[i]->partTextures = (UINT *)(entry + 1);
		entry = NEXT_ENTRY(part, entry);
	}
}

// Address: 0x0002AA40
// Status: matching
static void BindEventMotions(EventData * info, FileSectionEntry * part) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < info->motionFileCount + info->extraMotionCount; i++) {
		if (info->motionFromEnemy[i] == 0) {
			info->motions[i] = (Motion *)(entry + 1);
			RelocateMotion(info->motions[i]);
			entry = NEXT_ENTRY(part, entry);
		}
	}
}

// Address: 0x0002AAA0
// Status: matching
// Makes the cloth grids, set up by the records behind the scene of the .bin.
static void CreateClothGrids(EventData * info) {
	if (info->clothCount > 0) {
		for (UINT i = 0; i < info->clothCount; i++) {
			CClothGrid * owned = new CClothGrid((CModel *)info->clothModels[i]);
			info->clothGrids[i] = owned;
			owned->MakeGrid();
			PlayerPart * record = &info->binData->cloths[i];
			if (record->shown != 0) {
				owned->gravity = record->gravity;
				owned->velocityScale = record->velocityScale;
				owned->anchorPull = record->anchorPull;
				owned->windStrength = record->windStrength;
				// The two wind vectors, w cleared.
				for (int j = 0; j < 3; j++) {
					owned->winds[0][j] = record->firstWind[j];
					owned->winds[1][j] = record->lastWind[j];
				}
				owned->winds[0][3] = 0.0f;
				owned->winds[1][3] = 0.0f;
				owned->wobbleStrength = record->wobbleStrength;
				info->clothModels[i]->outlineDepth = record->modelOutlineDepth;
				owned->PlaceNodesOnMeshes();
			}
		}
	}
}

// Address: 0x0002ABC0
// Status: matching
UINT findInEventMappingArray(UINT targetId) {
	UINT index = 0;
	while (g_eventMappings[index].id != -1) {
		if (targetId == (UINT)g_eventMappings[index].id) return index;
		index++;
	}
	return 0;
}

// Address: 0x0002ABF0
// Status: matching
static void parseEventDatEffects(EventData * info, FileSectionEntry * part) {
	part++;
	info->effectFileCount = ((FileSection *)part)->count;
	if (info->effectFileCount > 0) {
		info->effectFiles = (EffectRecordList *)operator new(info->effectFileCount * 8);
		memset(info->effectFiles, 0, info->effectFileCount * 8);
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (UINT i = 0; i < info->effectFileCount; i++) {
			FileSectionEntry * cur = entry;
			entry++;
			info->effectFiles[i].records = (ParticleParams *)operator new(sizeof(ParticleParams));
			ParticleParams * effect = info->effectFiles[i].records;
			memset(effect, 0, sizeof(ParticleParams));
			CopyEffectRecords((UINT *)(entry + 4), effect);
			FileSectionEntry * sub = NEXT_ENTRY(entry, entry + 1);
			AssignEffectTextures(effect, sub);
			CreateEffectModels(effect, NEXT_ENTRY(entry, sub));
			entry = NEXT_ENTRY(part, cur);
		}
	}
}

// Address: 0x0002ACE0
// Status: matching
static void BindEventEffects(EventData * info, FileSectionEntry * part) {
	part++;
	info->effectFileCount = ((FileSection *)part)->count;
	if (info->effectFileCount > 0) {
		FileSectionEntry * entry = &((FileSection *)part)->first;
		for (UINT i = 0; i < info->effectFileCount; i++) {
			FileSectionEntry * cur = entry;
			entry++;
			ParticleParams * effect = info->effectFiles[i].records;
			FileSectionEntry * sub = entry + 1;
			BindEffectModels(effect, sub);
			BindEffectAnimations(effect, NEXT_ENTRY(entry, sub));
			entry = NEXT_ENTRY(part, cur);
		}
	}
}

// The part textures of one of the three kinds of look models (the same three as
// parseEventDatLookModels, in the .bin): each model takes those of its entry.
static inline void BindLookModelTextures(EventData * info, FileSectionEntry * part, int kind) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < info->lookModelCounts[kind]; i++) {
		FileSectionEntry * cur = entry;
		entry++;
		CModel ** models;
		switch (kind) {
		case 2: models = info->lookModels[2]; break;
		case 1: models = info->lookModels[1]; break;
		case 0: models = info->lookModels[0]; break;
		}
		models[i]->partTextures = (UINT *)entry;
		entry = NEXT_ENTRY(part, cur);
	}
}

// Address: 0x0002AD60
// Status: matching
// Reads an event: the .dat has two scenes (Japanese and the other languages), the text, the models of the
// parts, the look models, the cloths, the shadows, the textures, the effects and the sounds. The .bin stays
// loaded: the tables and the models point into it.
BOOL FileManager::readEvent() {
	char path[260] = { 0 };
	UINT id = this->eventReader.eventId;
	EventData * info = this->events[id];
	FileSectionEntry * part;
	switch (this->eventState.progress) {
	case 0:
		if (this->eventLoaded[id] != 0) {
			this->eventState.progress = 4;
			return FALSE;
		}
		strcpy(path, "D:\\Media\\Event\\Event\\");
		strcat(path, g_eventMappings[findInEventMappingArray(id)].filename);
		strcat(path, ".dat");
		if (this->BeginReadFromPath(path, (void **)&this->eventFileBuf)) this->eventState.progress = 1;
		break;
	case 1:
		if (this->FinishRead()) {
			part = &this->eventFileBuf->first;
			if (this->eventState.language != eLANGUAGE_JA) parseEventDatScene(part, info, this->eventState.language);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			if (this->eventState.language == eLANGUAGE_JA) parseEventDatScene(part, info, eLANGUAGE_JA);
			{
				FileSectionEntry * entry = NEXT_ENTRY(this->eventFileBuf, part);
				part = entry;
				entry += 2;
				if (entry->size != 0) parseEventDatDialogue(info, (UINT *)(entry + 1), this->eventState.language);
			}
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatModels(info, part);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatLookModels(info, part, 0);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatLookModels(info, part, 1);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatLookModels(info, part, 2);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatClothModels(info, part);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatShadows(info, part);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatTextures(info, part);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			parseEventDatEffects(info, part);
			part = NEXT_ENTRY(this->eventFileBuf, part);
			part++;
			if (((FileSection *)part)->count > 0) AddWavInfo(info->eventId + 100, part);
			VirtualFree(this->eventFileBuf, 0, MEM_RELEASE);
			this->eventFileBuf = 0;
			this->eventState.progress = 2;
			return FALSE;
		}
		break;
	case 2:
		if (info->kindCount != 0) info->partTextures = (UINT **)operator new(info->kindCount * 4);
		if (info->motionFileCount != 0) info->motions = (Motion **)operator new((info->motionFileCount + info->extraMotionCount) * 4);
		if (info->sceneAnimationCount != 0) info->sceneAnimations = (CameraAnim **)operator new(info->sceneAnimationCount * 4);
		memset(info->partTextures, 0, info->kindCount * 4);
		memset(info->motions, 0, info->motionFileCount * 4);
		memset(info->sceneAnimations, 0, info->sceneAnimationCount * 4);
		id = this->eventReader.eventId;
		strcpy(path, "D:\\Media\\Event\\Event\\");
		strcat(path, g_eventMappings[findInEventMappingArray(id)].filename);
		strcat(path, ".bin");
		// a defect: a .bin that cannot be opened counts as read
		this->eventState.progress = this->BeginReadFromPath(path, (void **)&this->eventFiles[id]) ? 3 : 4;
		return FALSE;
	case 3:
		if (this->FinishRead()) {
			part = &this->eventFiles[this->eventReader.eventId]->first;
			info->binData = (EventBinData *)(part + 3);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindPartModelTextures(info, part);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindLookModelTextures(info, part, 0);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindLookModelTextures(info, part, 1);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindLookModelTextures(info, part, 2);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindClothModelTextures(part, info);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			BindEventMotions(info, part);
			part = NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], part);
			FileSectionEntry * section = part;
			part++;
			FileSectionEntry * entry = part + 1;
			for (int i = 0; i < (int)info->sceneAnimationCount; i++) {
				info->sceneAnimations[i] = (CameraAnim *)(entry + 1);
				info->sceneAnimations[i] = &((CameraAnimFile *)info->sceneAnimations[i])->anim;
				RelocateCameraMotion(info->sceneAnimations[i]);
				entry = NEXT_ENTRY(part, entry);
			}
			BindEventEffects(info, NEXT_ENTRY(this->eventFiles[this->eventReader.eventId], section));
			CreateClothGrids(info);
			this->eventState.progress = 4;
			return FALSE;
		}
		break;
	case 4:
		this->eventReader.reading = FALSE;
		this->eventLoaded[id] = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0002B340
// Status: matching
// Frees an event with its scene, models, motions, textures, effects and sounds.
void FileManager::freeEvent(UINT id) {
	EventData * info = this->events[id];
	UINT i;
	if (info != NULL) {
		if (info->clothGrids != NULL) {
			for (i = 0; i < info->clothCount; i++) {
				if (info->clothGrids[i] != NULL) delete info->clothGrids[i];
			}
			operator delete(info->clothGrids);
		}
		if (info->sceneAnimations != NULL) operator delete(info->sceneAnimations);
		if (info->motions != NULL) operator delete(info->motions);
		if (info->partTextures != NULL) operator delete(info->partTextures);
		VirtualFree(this->eventFiles[id], 0, MEM_RELEASE);
		this->eventFiles[id] = 0;
		ReleaseWavInfo(info->eventId + 100);
		if (info->effectFileCount > 0) {
			for (i = 0; i < info->effectFileCount; i++) {
				ParticleParams * effect = info->effectFiles[i].records;
				while (effect != NULL) {
					if (effect->mesh != NULL) delete effect->mesh;
					g_textureSlots.ReleaseTexture(effect->textureKey);
					ParticleParams * next = effect->next;
					operator delete(effect);
					effect = next;
				}
			}
			operator delete(info->effectFiles);
		}
		for (i = 0; i < info->textureCount; i++) g_textureSlots.ReleaseTexture(info->textures[i]);
		if (info->textures != NULL) operator delete(info->textures);
		if (info->shadowModels != NULL) {
			for (i = 0; i < info->kindCount; i++) {
				if (info->shadowModels[i] != NULL && info->partSource[i] == 1) delete info->shadowModels[i];
			}
			operator delete(info->shadowModels);
		}
		if (info->clothModels != NULL) {
			for (i = 0; i < info->clothCount; i++) {
				if (info->clothModels[i] != NULL) delete info->clothModels[i];
			}
			operator delete(info->clothModels);
		}
		if (info->lookModels[2] != NULL) {
			for (i = 0; i < info->lookModelCounts[2]; i++) {
				if (info->lookModels[2][i] != NULL) delete info->lookModels[2][i];
			}
			operator delete(info->lookModels[2]);
		}
		if (info->lookModels[1] != NULL) {
			for (i = 0; i < info->lookModelCounts[1]; i++) {
				if (info->lookModels[1][i] != NULL) delete info->lookModels[1][i];
			}
			operator delete(info->lookModels[1]);
		}
		if (info->lookModels[0] != NULL) {
			for (i = 0; i < info->lookModelCounts[0]; i++) {
				if (info->lookModels[0][i] != NULL) delete info->lookModels[0][i];
			}
			operator delete(info->lookModels[0]);
		}
		if (info->parts != NULL) {
			for (i = 0; i < info->kindCount; i++) {
				if (info->parts[i] != NULL) {
					if (info->partSource[i] == 1) {
						for (UINT j = 0; j < (UINT)info->partCount[i]; j++) {
							if (info->parts[i][j] != NULL) delete info->parts[i][j];
						}
					}
					operator delete(info->parts[i]);
				}
			}
			operator delete(info->parts);
		}
		if (info->partCount != NULL) operator delete(info->partCount);
		if (info->texts != NULL) {
			for (i = 0; i < info->lineCounts[info->language]; i++) {
				if (info->texts[i] != NULL) operator delete(info->texts[i]);
			}
			operator delete(info->texts);
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->pageFrames[language] != NULL) {
				for (i = 0; i < info->lineCounts[language]; i++) {
					if (info->pageFrames[language][i] != NULL) operator delete(info->pageFrames[language][i]);
				}
				operator delete(info->pageFrames[language]);
			}
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->lineWaits[language] != NULL) operator delete(info->lineWaits[language]);
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->secondBoxFlags[language] != NULL) operator delete(info->secondBoxFlags[language]);
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->lineStyles[language] != NULL) operator delete(info->lineStyles[language]);
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->lineCharacters[language] != NULL) operator delete(info->lineCharacters[language]);
		}
		for (UINT language = 0; language < 5; language++) {
			if (info->pageCounts[language] != NULL) operator delete(info->pageCounts[language]);
		}
		if (info->sceneAnimationNames != NULL) {
			for (i = 0; i < info->sceneAnimationCount; i++) {
				if (info->sceneAnimationNames[i] != NULL) operator delete(info->sceneAnimationNames[i]);
			}
		}
		if (info->sceneAnimationNames != NULL) operator delete(info->sceneAnimationNames);
		if (info->kindNames != NULL) {
			for (i = 0; i < info->kindCount; i++) {
				if (info->kindNames[i] != NULL) operator delete(info->kindNames[i]);
			}
		}
		if (info->isLoaded != NULL) operator delete(info->isLoaded);
		if (info->unused_0x90 != NULL) operator delete(info->unused_0x90);
		if (info->characterIds != NULL) operator delete(info->characterIds);
		if (info->partSource != NULL) operator delete(info->partSource);
		if (info->unused_0x84 != NULL) operator delete(info->unused_0x84);
		if (info->hasShadowModel != NULL) operator delete(info->hasShadowModel);
		if (info->playerSlot != NULL) operator delete(info->playerSlot);
		if (info->isLayered != NULL) operator delete(info->isLayered);
		if (info->textureKeyKind != NULL) operator delete(info->textureKeyKind);
		if (info->drawMode != NULL) operator delete(info->drawMode);
		if (info->hasOutline != NULL) operator delete(info->hasOutline);
		if (info->kindNames != NULL) operator delete(info->kindNames);
		if (info->motionNames != NULL) {
			for (i = 0; i < info->motionFileCount; i++) {
				if (info->motionNames[i] != NULL) operator delete(info->motionNames[i]);
			}
			operator delete(info->motionNames);
		}
		for (i = 0; i < info->motionFileCount; i++) {
			if (info->motionHeaders[i] != NULL) operator delete(info->motionHeaders[i]);
		}
		if (info->motionHeaders != NULL) operator delete(info->motionHeaders);
		if (info->motionEnemyIndex != NULL) operator delete(info->motionEnemyIndex);
		if (info->unused_0x54 != NULL) operator delete(info->unused_0x54);
		if (info->motionFromEnemy != NULL) operator delete(info->motionFromEnemy);
		if (info->spanValues != NULL) operator delete(info->spanValues);
		for (i = 0; i < info->pathCount; i++) {
			if (info->curves[i] != NULL) operator delete(info->curves[i]);
		}
		if (info->curves != NULL) operator delete(info->curves);
		if (info->pathValues != NULL) {
			for (i = 0; i < info->pathCount; i++) {
				if (info->pathValues[i] != NULL) operator delete(info->pathValues[i]);
			}
			operator delete(info->pathValues);
		}
		if (info->pathPoints != NULL) {
			for (i = 0; i < info->pathCount; i++) {
				if (info->pathPoints[i] != NULL) operator delete(info->pathPoints[i]);
			}
			operator delete(info->pathPoints);
		}
		if (info->pathTilts != NULL) operator delete(info->pathTilts);
		if (info->pathEased != NULL) operator delete(info->pathEased);
		if (info->pathPointCount != NULL) operator delete(info->pathPointCount);
		if (info->soundList.list != NULL) operator delete(info->soundList.list);
		if (info->soundList.frames != NULL) operator delete(info->soundList.frames);
		if (info->fades.white != NULL) operator delete(info->fades.white);
		if (info->fades.toBlack != NULL) operator delete(info->fades.toBlack);
		if (info->fades.durations != NULL) operator delete(info->fades.durations);
		if (info->fades.frames != NULL) operator delete(info->fades.frames);
		for (i = 0; i < info->entityCount; i++) {
			EventEntityRecord * actor = &info->records[i];
			if (actor != NULL) {
				if (actor->voiceAnimation != NULL) operator delete(actor->voiceAnimation);
				if (actor->voiceStop != NULL) operator delete(actor->voiceStop);
				if (actor->voiceStart != NULL) operator delete(actor->voiceStart);
				if (actor->effects.unused_0x20 != NULL) operator delete(actor->effects.unused_0x20);
				if (actor->effects.direction != NULL) operator delete(actor->effects.direction);
				if (actor->effects.position != NULL) operator delete(actor->effects.position);
				if (actor->effects.part != NULL) operator delete(actor->effects.part);
				if (actor->effects.model != NULL) operator delete(actor->effects.model);
				if (actor->effects.kind != NULL) operator delete(actor->effects.kind);
				if (actor->effects.stop != NULL) operator delete(actor->effects.stop);
				if (actor->effects.start != NULL) operator delete(actor->effects.start);
				if (actor->lookValue != NULL) operator delete(actor->lookValue);
				if (actor->lookSlot != NULL) operator delete(actor->lookSlot);
				if (actor->lookFrame != NULL) operator delete(actor->lookFrame);
				if (actor->cues.part != NULL) operator delete(actor->cues.part);
				if (actor->cues.model != NULL) operator delete(actor->cues.model);
				if (actor->cues.position != NULL) operator delete(actor->cues.position);
				if (actor->cues.unused_0x14 != NULL) operator delete(actor->cues.unused_0x14);
				if (actor->cues.volume != NULL) operator delete(actor->cues.volume);
				if (actor->cues.sound != NULL) operator delete(actor->cues.sound);
				if (actor->cues.stop != NULL) operator delete(actor->cues.stop);
				if (actor->cues.start != NULL) operator delete(actor->cues.start);
				if (actor->fovEased != NULL) operator delete(actor->fovEased);
				if (actor->fovKeys != NULL) operator delete(actor->fovKeys);
				if (actor->fovValues != NULL) operator delete(actor->fovValues);
				if (actor->angleEased != NULL) operator delete(actor->angleEased);
				if (actor->angleKeys != NULL) operator delete(actor->angleKeys);
				if (actor->angleValues != NULL) operator delete(actor->angleValues);
				if (actor->turnEased != NULL) operator delete(actor->turnEased);
				if (actor->turnKeys != NULL) operator delete(actor->turnKeys);
				if (actor->turnValues != NULL) operator delete(actor->turnValues);
				if (actor->followStart != NULL) operator delete(actor->followStart);
				if (actor->followEnd != NULL) operator delete(actor->followEnd);
				if (actor->followActor != NULL) operator delete(actor->followActor);
				if (actor->followOffset != NULL) operator delete(actor->followOffset);
				if (actor->sceneSpeed != NULL) operator delete(actor->sceneSpeed);
				if (actor->sceneAngle != NULL) operator delete(actor->sceneAngle);
				if (actor->scenePosition != NULL) operator delete(actor->scenePosition);
				if (actor->sceneParent != NULL) operator delete(actor->sceneParent);
				if (actor->sceneStart != NULL) operator delete(actor->sceneStart);
				if (actor->sceneFlags != NULL) operator delete(actor->sceneFlags);
				if (actor->sceneEnd != NULL) operator delete(actor->sceneEnd);
				if (actor->sceneFrame != NULL) operator delete(actor->sceneFrame);
				if (actor->sceneAnimationIds != NULL) operator delete(actor->sceneAnimationIds);
				if (actor->motionSpeed != NULL) operator delete(actor->motionSpeed);
				if (actor->unused_0x50 != NULL) operator delete(actor->unused_0x50);
				if (actor->motionRandom != NULL) operator delete(actor->motionRandom);
				if (actor->motionOffset != NULL) operator delete(actor->motionOffset);
				if (actor->motionLoop != NULL) operator delete(actor->motionLoop);
				if (actor->motionEnd != NULL) operator delete(actor->motionEnd);
				if (actor->motionStart != NULL) operator delete(actor->motionStart);
				if (actor->motions != NULL) operator delete(actor->motions);
				if (actor->spanEnd != NULL) operator delete(actor->spanEnd);
				if (actor->spanStart != NULL) operator delete(actor->spanStart);
				if (actor->spanValueIndices != NULL) operator delete(actor->spanValueIndices);
				if (actor->pathEnd != NULL) operator delete(actor->pathEnd);
				if (actor->pathStart != NULL) operator delete(actor->pathStart);
				if (actor->pathIds != NULL) operator delete(actor->pathIds);
			}
		}
		operator delete(info->records);
		operator delete(this->events[id]);
		this->events[id] = NULL;
		this->eventLoaded[id] = FALSE;
	}
}

// Address: 0x001EC490
UINT g_akumuModelFlags[16] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_SHADOW | eENEMYMODEL_SCALED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_SCALED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED
};

// Address: 0x001EC4D0
UINT g_armModelFlags[10] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL
};

// Address: 0x001EC4F8
UINT g_armedModelFlags[3] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_TOON,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS
};

// Address: 0x001EC504
UINT g_barricadModelFlags[4] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED
};

// Address: 0x001EC514
UINT g_benzModelFlags[4] = {
	eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS
};

// Address: 0x001EC524
UINT g_effectModelFlags[4] = {
	eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED
};

// Address: 0x001EC534
UINT g_fireModelFlags[5] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL
};

// Address: 0x001EC548
UINT g_harrierModelFlags[7] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_SHADOW,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON | eENEMYMODEL_CULLED,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS,
	eENEMYMODEL_SKINNED | eENEMYMODEL_TOON | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_TOON | eENEMYMODEL_CULLED
};

// Address: 0x001EC564
UINT g_hayashiModelFlags[13] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_PLAIN
};

// Address: 0x001EC598
UINT g_heliModelFlags[5] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_SHADOW,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS
};

// Address: 0x001EC5AC
UINT g_keikanModelFlags[2] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_BYMATERIAL
};

// Address: 0x001EC5B4
UINT g_kigurumiModelFlags[5] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_TOON,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_TOON,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON
};

// Address: 0x001EC5C8
UINT g_lastStageModelFlags[4] = {
	eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED
};

// Address: 0x001EC5D8
UINT g_lightModelFlags[5] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_BYMATERIAL
};

// Address: 0x001EC5EC
UINT g_manikinModelFlags[1] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED
};

// Address: 0x001EC5F0
UINT g_noiseModelFlags[2] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS
};

// Address: 0x001EC5F8
UINT g_patcarModelFlags[5] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_TOON | eENEMYMODEL_CULLED | eENEMYMODEL_PLAINSHADERS
};

// Address: 0x001EC60C
UINT g_roboModelFlags[8] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_PAINT,
	eENEMYMODEL_SKINNED | eENEMYMODEL_SHADOW,
	eENEMYMODEL_SKINNED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_PAINT,
	eENEMYMODEL_SKINNED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED
};

// Address: 0x001EC62C
UINT g_switchModelFlags[6] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT,
	eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT,
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT,
	eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT,
	eENEMYMODEL_SKINNED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT,
	eENEMYMODEL_LAYERED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED | eENEMYMODEL_STAGELIGHT
};

// Address: 0x001EC644
UINT g_tankModelFlags[4] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_TOON | eENEMYMODEL_PAINT,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_PLAIN,
	eENEMYMODEL_PLAIN
};

// Address: 0x001EC654
UINT g_towerModelFlags[6] = {
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_SHADOW,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_WHOLEONLY | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_CULLED
};

// Address: 0x001EC66C
UINT g_trainModelFlags[6] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_BYMATERIAL,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_PAINT,
	eENEMYMODEL_SKINNED | eENEMYMODEL_PLAIN | eENEMYMODEL_CULLED,
	eENEMYMODEL_SKINNED | eENEMYMODEL_OUTLINED | eENEMYMODEL_TOON | eENEMYMODEL_CULLED,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_ONEMATRIX | eENEMYMODEL_BYMATERIAL | eENEMYMODEL_PAINT,
	0
};

// Address: 0x001EC684
UINT g_zakoModelFlags[3] = {
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	eENEMYMODEL_OUTLINED | eENEMYMODEL_LAYERED | eENEMYMODEL_TOON,
	0
};

// Address: 0x001EC690
EventMapping g_eventMappings[301] = {
	{ 0, "e000", { 0xffffffff, 0, 0 } },
	{ 1, "e001", { 0xffffffff, 0, 0 } },
	{ 2, "e002", { 0xffffffff, 0, 0 } },
	{ 3, "e003", { 0xffffffff, 0, 0 } },
	{ 4, "e004", { 0xffffffff, 0, 0 } },
	{ 5, "e005", { 0xffffffff, 0, 0 } },
	{ 6, "e006", { 0xffffffff, 0, 0 } },
	{ 7, "e007", { 0xffffffff, 0, 0 } },
	{ 8, "e008", { 0xffffffff, 0, 0 } },
	{ 9, "e009", { 0xffffffff, 0, 0 } },
	{ 0xa, "e010", { 0xffffffff, 0, 0 } },
	{ 0xb, "e011", { 0xffffffff, 0, 0 } },
	{ 0xc, "e012", { 0xffffffff, 0, 0 } },
	{ 0xd, "e013", { 0xffffffff, 0, 0 } },
	{ 0xe, "e014", { 0xffffffff, 0, 0 } },
	{ 0xf, "e015", { 0xffffffff, 0, 0 } },
	{ 0x10, "e016", { 0xffffffff, 0, 0 } },
	{ 0x11, "e017", { 0xffffffff, 0, 0 } },
	{ 0x12, "e018", { 0xffffffff, 0, 0 } },
	{ 0x13, "e019", { 0xffffffff, 0, 0 } },
	{ 0x14, "e020", { 0xffffffff, 0, 0 } },
	{ 0x15, "e021", { 0xffffffff, 0, 0 } },
	{ 0x16, "e022", { 0xffffffff, 0, 0 } },
	{ 0x17, "e023", { 0xffffffff, 0, 0 } },
	{ 0x18, "e024", { 0xffffffff, 0, 0 } },
	{ 0x19, "e025", { 0xffffffff, 0, 0 } },
	{ 0x1a, "e026", { 0xffffffff, 0, 0 } },
	{ 0x1b, "e027", { 0xffffffff, 0, 0 } },
	{ 0x1c, "e028", { 0xffffffff, 0, 0 } },
	{ 0x1d, "e029", { 0xffffffff, 0, 0 } },
	{ 0x1e, "e030", { 0xffffffff, 0, 0 } },
	{ 0x1f, "e031", { 0xffffffff, 0, 0 } },
	{ 0x20, "e032", { 0xffffffff, 0, 0 } },
	{ 0x21, "e033", { 0xffffffff, 0, 0 } },
	{ 0x22, "e034", { 0xffffffff, 0, 0 } },
	{ 0x23, "e035", { 0xffffffff, 0, 0 } },
	{ 0x24, "e036", { 0xffffffff, 0, 0 } },
	{ 0x25, "e037", { 0xffffffff, 0, 0 } },
	{ 0x26, "e038", { 0xffffffff, 0, 0 } },
	{ 0x27, "e039", { 0xffffffff, 0, 0 } },
	{ 0x28, "e040", { 0xffffffff, 0, 0 } },
	{ 0x29, "e041", { 0xffffffff, 0, 0 } },
	{ 0x2a, "e042", { 0xffffffff, 0, 0 } },
	{ 0x2b, "e043", { 0xffffffff, 0, 0 } },
	{ 0x2c, "e044", { 0xffffffff, 0, 0 } },
	{ 0x2d, "e045", { 0xffffffff, 0, 0 } },
	{ 0x2e, "e046", { 0xffffffff, 0, 0 } },
	{ 0x2f, "e047", { 0xffffffff, 0, 0 } },
	{ 0x30, "e048", { 0xffffffff, 0, 0 } },
	{ 0x31, "e049", { 0xffffffff, 0, 0 } },
	{ 0x32, "e050", { 0xffffffff, 0, 0 } },
	{ 0x33, "e051", { 0xffffffff, 0, 0 } },
	{ 0x34, "e052", { 0xffffffff, 0, 0 } },
	{ 0x35, "e053", { 0xffffffff, 0, 0 } },
	{ 0x36, "e054", { 0xffffffff, 0, 0 } },
	{ 0x37, "e055", { 0xffffffff, 0, 0 } },
	{ 0x38, "e056", { 0xffffffff, 0, 0 } },
	{ 0x39, "e057", { 0xffffffff, 0, 0 } },
	{ 0x3a, "e058", { 0xffffffff, 0, 0 } },
	{ 0x3b, "e059", { 0xffffffff, 0, 0 } },
	{ 0x3c, "e060", { 0xffffffff, 0, 0 } },
	{ 0x3d, "e061", { 0xffffffff, 0, 0 } },
	{ 0x3e, "e062", { 0xffffffff, 0, 0 } },
	{ 0x3f, "e063", { 0xffffffff, 0, 0 } },
	{ 0x40, "e064", { 0xffffffff, 0, 0 } },
	{ 0x41, "e065", { 0xffffffff, 0, 0 } },
	{ 0x42, "e066", { 0xffffffff, 0, 0 } },
	{ 0x43, "e067", { 0xffffffff, 0, 0 } },
	{ 0x44, "e068", { 0xffffffff, 0, 0 } },
	{ 0x45, "e069", { 0xffffffff, 0, 0 } },
	{ 0x46, "e070", { 0xffffffff, 0, 0 } },
	{ 0x47, "e071", { 0xffffffff, 0, 0 } },
	{ 0x48, "e072", { 0xffffffff, 0, 0 } },
	{ 0x49, "e073", { 0xffffffff, 0, 0 } },
	{ 0x4a, "e074", { 0xffffffff, 0, 0 } },
	{ 0x4b, "e075", { 0xffffffff, 0, 0 } },
	{ 0x4c, "e076", { 0xffffffff, 0, 0 } },
	{ 0x4d, "e077", { 0xffffffff, 0, 0 } },
	{ 0x4e, "e078", { 0xffffffff, 0, 0 } },
	{ 0x4f, "e079", { 0xffffffff, 0, 0 } },
	{ 0x50, "e080", { 0xffffffff, 0, 0 } },
	{ 0x51, "e081", { 0xffffffff, 0, 0 } },
	{ 0x52, "e082", { 0xffffffff, 0, 0 } },
	{ 0x53, "e083", { 0xffffffff, 0, 0 } },
	{ 0x54, "e084", { 0xffffffff, 0, 0 } },
	{ 0x55, "e085", { 0xffffffff, 0, 0 } },
	{ 0x56, "e086", { 0xffffffff, 0, 0 } },
	{ 0x57, "e087", { 0xffffffff, 0, 0 } },
	{ 0x58, "e088", { 0xffffffff, 0, 0 } },
	{ 0x59, "e089", { 0xffffffff, 0, 0 } },
	{ 0x5a, "e090", { 0xffffffff, 0, 0 } },
	{ 0x5b, "e091", { 0xffffffff, 0, 0 } },
	{ 0x5c, "e092", { 0xffffffff, 0, 0 } },
	{ 0x5d, "e093", { 0xffffffff, 0, 0 } },
	{ 0x5e, "e094", { 0xffffffff, 0, 0 } },
	{ 0x5f, "e095", { 0xffffffff, 0, 0 } },
	{ 0x60, "e096", { 0xffffffff, 0, 0 } },
	{ 0x61, "e097", { 0xffffffff, 0, 0 } },
	{ 0x62, "e098", { 0xffffffff, 0, 0 } },
	{ 0x63, "e099", { 0xffffffff, 0, 0 } },
	{ 0x64, "e100", { 0xffffffff, 0, 0 } },
	{ 0x65, "e101", { 0xffffffff, 0, 0 } },
	{ 0x66, "e102", { 0xffffffff, 0, 0 } },
	{ 0x67, "e103", { 0xffffffff, 0, 0 } },
	{ 0x68, "e104", { 0xffffffff, 0, 0 } },
	{ 0x69, "e105", { 0xffffffff, 0, 0 } },
	{ 0x6a, "e106", { 0xffffffff, 0, 0 } },
	{ 0x6b, "e107", { 0xffffffff, 0, 0 } },
	{ 0x6c, "e108", { 0xffffffff, 0, 0 } },
	{ 0x6d, "e109", { 0xffffffff, 0, 0 } },
	{ 0x6e, "e110", { 0xffffffff, 0, 0 } },
	{ 0x6f, "e111", { 0xffffffff, 0, 0 } },
	{ 0x70, "e112", { 0xffffffff, 0, 0 } },
	{ 0x71, "e113", { 0xffffffff, 0, 0 } },
	{ 0x72, "e114", { 0xffffffff, 0, 0 } },
	{ 0x73, "e115", { 0xffffffff, 0, 0 } },
	{ 0x74, "e116", { 0xffffffff, 0, 0 } },
	{ 0x75, "e117", { 0xffffffff, 0, 0 } },
	{ 0x76, "e118", { 0xffffffff, 0, 0 } },
	{ 0x77, "e119", { 0xffffffff, 0, 0 } },
	{ 0x78, "e120", { 0xffffffff, 0, 0 } },
	{ 0x79, "e121", { 0xffffffff, 0, 0 } },
	{ 0x7a, "e122", { 0xffffffff, 0, 0 } },
	{ 0x7b, "e123", { 0xffffffff, 0, 0 } },
	{ 0x7c, "e124", { 0xffffffff, 0, 0 } },
	{ 0x7d, "e125", { 0xffffffff, 0, 0 } },
	{ 0x7e, "e126", { 0xffffffff, 0, 0 } },
	{ 0x7f, "e127", { 0xffffffff, 0, 0 } },
	{ 0x80, "e128", { 0xffffffff, 0, 0 } },
	{ 0x81, "e129", { 0xffffffff, 0, 0 } },
	{ 0x82, "e130", { 0xffffffff, 0, 0 } },
	{ 0x83, "e131", { 0xffffffff, 0, 0 } },
	{ 0x84, "e132", { 0xffffffff, 0, 0 } },
	{ 0x85, "e133", { 0xffffffff, 0, 0 } },
	{ 0x86, "e134", { 0xffffffff, 0, 0 } },
	{ 0x87, "e135", { 0xffffffff, 0, 0 } },
	{ 0x88, "e136", { 0xffffffff, 0, 0 } },
	{ 0x89, "e137", { 0xffffffff, 0, 0 } },
	{ 0x8a, "e138", { 0xffffffff, 0, 0 } },
	{ 0x8b, "e139", { 0xffffffff, 0, 0 } },
	{ 0x8c, "e140", { 0xffffffff, 0, 0 } },
	{ 0x8d, "e141", { 0xffffffff, 0, 0 } },
	{ 0x8e, "e142", { 0xffffffff, 0, 0 } },
	{ 0x8f, "e143", { 0xffffffff, 0, 0 } },
	{ 0x90, "e144", { 0xffffffff, 0, 0 } },
	{ 0x91, "e145", { 0xffffffff, 0, 0 } },
	{ 0x92, "e146", { 0xffffffff, 0, 0 } },
	{ 0x93, "e147", { 0xffffffff, 0, 0 } },
	{ 0x94, "e148", { 0xffffffff, 0, 0 } },
	{ 0x95, "e149", { 0xffffffff, 0, 0 } },
	{ 0x96, "e150", { 0xffffffff, 0, 0 } },
	{ 0x97, "e151", { 0xffffffff, 0, 0 } },
	{ 0x98, "e152", { 0xffffffff, 0, 0 } },
	{ 0x99, "e153", { 0xffffffff, 0, 0 } },
	{ 0x9a, "e154", { 0xffffffff, 0, 0 } },
	{ 0x9b, "e155", { 0xffffffff, 0, 0 } },
	{ 0x9c, "e156", { 0xffffffff, 0, 0 } },
	{ 0x9d, "e157", { 0xffffffff, 0, 0 } },
	{ 0x9e, "e158", { 0xffffffff, 0, 0 } },
	{ 0x9f, "e159", { 0xffffffff, 0, 0 } },
	{ 0xa0, "e160", { 0xffffffff, 0, 0 } },
	{ 0xa1, "e161", { 0xffffffff, 0, 0 } },
	{ 0xa2, "e162", { 0xffffffff, 0, 0 } },
	{ 0xa3, "e163", { 0xffffffff, 0, 0 } },
	{ 0xa4, "e164", { 0xffffffff, 0, 0 } },
	{ 0xa5, "e165", { 0xffffffff, 0, 0 } },
	{ 0xa6, "e166", { 0xffffffff, 0, 0 } },
	{ 0xa7, "e167", { 0xffffffff, 0, 0 } },
	{ 0xa8, "e168", { 0xffffffff, 0, 0 } },
	{ 0xa9, "e169", { 0xffffffff, 0, 0 } },
	{ 0xaa, "e170", { 0xffffffff, 0, 0 } },
	{ 0xab, "e171", { 0xffffffff, 0, 0 } },
	{ 0xac, "e172", { 0xffffffff, 0, 0 } },
	{ 0xad, "e173", { 0xffffffff, 0, 0 } },
	{ 0xae, "e174", { 0xffffffff, 0, 0 } },
	{ 0xaf, "e175", { 0xffffffff, 0, 0 } },
	{ 0xb0, "e176", { 0xffffffff, 0, 0 } },
	{ 0xb1, "e177", { 0xffffffff, 0, 0 } },
	{ 0xb2, "e178", { 0xffffffff, 0, 0 } },
	{ 0xb3, "e179", { 0xffffffff, 0, 0 } },
	{ 0xb4, "e180", { 0xffffffff, 0, 0 } },
	{ 0xb5, "e181", { 0xffffffff, 0, 0 } },
	{ 0xb6, "e182", { 0xffffffff, 0, 0 } },
	{ 0xb7, "e183", { 0xffffffff, 0, 0 } },
	{ 0xb8, "e184", { 0xffffffff, 0, 0 } },
	{ 0xb9, "e185", { 0xffffffff, 0, 0 } },
	{ 0xba, "e186", { 0xffffffff, 0, 0 } },
	{ 0xbb, "e187", { 0xffffffff, 0, 0 } },
	{ 0xbc, "e188", { 0xffffffff, 0, 0 } },
	{ 0xbd, "e189", { 0xffffffff, 0, 0 } },
	{ 0xbe, "e190", { 0xffffffff, 0, 0 } },
	{ 0xbf, "e191", { 0xffffffff, 0, 0 } },
	{ 0xc0, "e192", { 0xffffffff, 0, 0 } },
	{ 0xc1, "e193", { 0xffffffff, 0, 0 } },
	{ 0xc2, "e194", { 0xffffffff, 0, 0 } },
	{ 0xc3, "e195", { 0xffffffff, 0, 0 } },
	{ 0xc4, "e196", { 0xffffffff, 0, 0 } },
	{ 0xc5, "e197", { 0xffffffff, 0, 0 } },
	{ 0xc6, "e198", { 0xffffffff, 0, 0 } },
	{ 0xc7, "e199", { 0xffffffff, 0, 0 } },
	{ 0xc8, "e200", { 0xffffffff, 0, 0 } },
	{ 0xc9, "e201", { 0xffffffff, 0, 0 } },
	{ 0xca, "e202", { 0xffffffff, 0, 0 } },
	{ 0xcb, "e203", { 0xffffffff, 0, 0 } },
	{ 0xcc, "e204", { 0xffffffff, 0, 0 } },
	{ 0xcd, "e205", { 0xffffffff, 0, 0 } },
	{ 0xce, "e206", { 0xffffffff, 0, 0 } },
	{ 0xcf, "e207", { 0xffffffff, 0, 0 } },
	{ 0xd0, "e208", { 0xffffffff, 0, 0 } },
	{ 0xd1, "e209", { 0xffffffff, 0, 0 } },
	{ 0xd2, "e210", { 0xffffffff, 0, 0 } },
	{ 0xd3, "e211", { 0xffffffff, 0, 0 } },
	{ 0xd4, "e212", { 0xffffffff, 0, 0 } },
	{ 0xd5, "e213", { 0xffffffff, 0, 0 } },
	{ 0xd6, "e214", { 0xffffffff, 0, 0 } },
	{ 0xd7, "e215", { 0xffffffff, 0, 0 } },
	{ 0xd8, "e216", { 0xffffffff, 0, 0 } },
	{ 0xd9, "e217", { 0xffffffff, 0, 0 } },
	{ 0xda, "e218", { 0xffffffff, 0, 0 } },
	{ 0xdb, "e219", { 0xffffffff, 0, 0 } },
	{ 0xdc, "e220", { 0xffffffff, 0, 0 } },
	{ 0xdd, "e221", { 0xffffffff, 0, 0 } },
	{ 0xde, "e222", { 0xffffffff, 0, 0 } },
	{ 0xdf, "e223", { 0xffffffff, 0, 0 } },
	{ 0xe0, "e224", { 0xffffffff, 0, 0 } },
	{ 0xe1, "e225", { 0xffffffff, 0, 0 } },
	{ 0xe2, "e226", { 0xffffffff, 0, 0 } },
	{ 0xe3, "e227", { 0xffffffff, 0, 0 } },
	{ 0xe4, "e228", { 0xffffffff, 0, 0 } },
	{ 0xe5, "e229", { 0xffffffff, 0, 0 } },
	{ 0xe6, "e230", { 0xffffffff, 0, 0 } },
	{ 0xe7, "e231", { 0xffffffff, 0, 0 } },
	{ 0xe8, "e232", { 0xffffffff, 0, 0 } },
	{ 0xe9, "e233", { 0xffffffff, 0, 0 } },
	{ 0xea, "e234", { 0xffffffff, 0, 0 } },
	{ 0xeb, "e235", { 0xffffffff, 0, 0 } },
	{ 0xec, "e236", { 0xffffffff, 0, 0 } },
	{ 0xed, "e237", { 0xffffffff, 0, 0 } },
	{ 0xee, "e238", { 0xffffffff, 0, 0 } },
	{ 0xef, "e239", { 0xffffffff, 0, 0 } },
	{ 0xf0, "e240", { 0xffffffff, 0, 0 } },
	{ 0xf1, "e241", { 0xffffffff, 0, 0 } },
	{ 0xf2, "e242", { 0xffffffff, 0, 0 } },
	{ 0xf3, "e243", { 0xffffffff, 0, 0 } },
	{ 0xf4, "e244", { 0xffffffff, 0, 0 } },
	{ 0xf5, "e245", { 0xffffffff, 0, 0 } },
	{ 0xf6, "e246", { 0xffffffff, 0, 0 } },
	{ 0xf7, "e247", { 0xffffffff, 0, 0 } },
	{ 0xf8, "e248", { 0xffffffff, 0, 0 } },
	{ 0xf9, "e249", { 0xffffffff, 0, 0 } },
	{ 0xfa, "e250", { 0xffffffff, 0, 0 } },
	{ 0xfb, "e251", { 0xffffffff, 0, 0 } },
	{ 0xfc, "e252", { 0xffffffff, 0, 0 } },
	{ 0xfd, "e253", { 0xffffffff, 0, 0 } },
	{ 0xfe, "e254", { 0xffffffff, 0, 0 } },
	{ 0xff, "e255", { 0xffffffff, 0, 0 } },
	{ 0x100, "e256", { 0xffffffff, 0, 0 } },
	{ 0x101, "e257", { 0xffffffff, 0, 0 } },
	{ 0x102, "e258", { 0xffffffff, 0, 0 } },
	{ 0x103, "e259", { 0xffffffff, 0, 0 } },
	{ 0x104, "e260", { 0xffffffff, 0, 0 } },
	{ 0x105, "e261", { 0xffffffff, 0, 0 } },
	{ 0x106, "e262", { 0xffffffff, 0, 0 } },
	{ 0x107, "e263", { 0xffffffff, 0, 0 } },
	{ 0x108, "e264", { 0xffffffff, 0, 0 } },
	{ 0x109, "e265", { 0xffffffff, 0, 0 } },
	{ 0x10a, "e266", { 0xffffffff, 0, 0 } },
	{ 0x10b, "e267", { 0xffffffff, 0, 0 } },
	{ 0x10c, "e268", { 0xffffffff, 0, 0 } },
	{ 0x10d, "e269", { 0xffffffff, 0, 0 } },
	{ 0x10e, "e270", { 0xffffffff, 0, 0 } },
	{ 0x10f, "e271", { 0xffffffff, 0, 0 } },
	{ 0x110, "e272", { 0xffffffff, 0, 0 } },
	{ 0x111, "e273", { 0xffffffff, 0, 0 } },
	{ 0x112, "e274", { 0xffffffff, 0, 0 } },
	{ 0x113, "e275", { 0xffffffff, 0, 0 } },
	{ 0x114, "e276", { 0xffffffff, 0, 0 } },
	{ 0x115, "e277", { 0xffffffff, 0, 0 } },
	{ 0x116, "e278", { 0xffffffff, 0, 0 } },
	{ 0x117, "e279", { 0xffffffff, 0, 0 } },
	{ 0x118, "e280", { 0xffffffff, 0, 0 } },
	{ 0x119, "e281", { 0xffffffff, 0, 0 } },
	{ 0x11a, "e282", { 0xffffffff, 0, 0 } },
	{ 0x11b, "e283", { 0xffffffff, 0, 0 } },
	{ 0x11c, "e284", { 0xffffffff, 0, 0 } },
	{ 0x11d, "e285", { 0xffffffff, 0, 0 } },
	{ 0x11e, "e286", { 0xffffffff, 0, 0 } },
	{ 0x11f, "e287", { 0xffffffff, 0, 0 } },
	{ 0x120, "e288", { 0xffffffff, 0, 0 } },
	{ 0x121, "e289", { 0xffffffff, 0, 0 } },
	{ 0x122, "e290", { 0xffffffff, 0, 0 } },
	{ 0x123, "e291", { 0xffffffff, 0, 0 } },
	{ 0x124, "e292", { 0xffffffff, 0, 0 } },
	{ 0x125, "e293", { 0xffffffff, 0, 0 } },
	{ 0x126, "e294", { 0xffffffff, 0, 0 } },
	{ 0x127, "e295", { 0xffffffff, 0, 0 } },
	{ 0x128, "e296", { 0xffffffff, 0, 0 } },
	{ 0x129, "e297", { 0xffffffff, 0, 0 } },
	{ 0x12a, "e298", { 0xffffffff, 0, 0 } },
	{ 0x12b, "e299", { 0xffffffff, 0, 0 } },
	{ -1, 0, { 0xffffffff, 0, 0 } }
};

// Address: 0x001EDE14
int g_eventDrawModesWithSecondMesh[5] = {
	eMODELDRAW_WHOLEBYMATERIAL, eMODELDRAW_WHOLE, eMODELDRAW_WHOLETOON, eMODELDRAW_WHOLEBYMATERIAL, eMODELDRAW_WHOLEBYMATERIAL
};

// Address: 0x001EDE28
int g_eventDrawModesWithoutSecondMesh[5] = {
	eMODELDRAW_BYMATERIAL, eMODELDRAW_PLAIN, eMODELDRAW_TOON, eMODELDRAW_BYMATERIAL, eMODELDRAW_BYMATERIAL
};

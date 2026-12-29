/* JSRF Decompilation: JSRF/Event/CEventPlayer.cpp
CEventPlayer, which plays an event: the loading of its data, the course of its actors frame by frame, their
sounds, effects and looks, the camera, the subtitles, and the drawing of each kind of actor.
*/

#include "EventPlayerTypes.hpp"
#include "CEventCamera.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Hud/CMessageWindowManager.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../Files/EnemyFile.hpp"
#include "../Files/EffectAndStageObjFiles.hpp"
#include "../Mission/CPaintModel.hpp"
#include "../Mission/RacePathManager.hpp"

// Address: 0x0001E4D0
// Status: matching
EventEntity::EventEntity(EventEntityRecord * record) {
	memset(this, 0, sizeof(EventEntity));
	this->record = record;
	this->unused_0x04 = -1;
	for (int i = 0; i < 3; i++) {
		this->look.value[i] = 0;
	}
	this->voiceHold = -1;
	this->voiceLine = -1;
	this->modelState = -1;
	this->drawPhase = eDRAWPHASE_SORTED2;
	this->effectFrame = g_fRng.get() * 15.0f;
}

// Address: 0x0001E540
// Status: matching
CEventPlayer::CEventPlayer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CEventPlayer) - sizeof(CActBase));
	this->eventId = eventId;
	this->line = -1;
	EndWindow(eMESSAGEWINDOW_BALLOON);
	EndWindow(eMESSAGEWINDOW_BOARD);
	EndWindow(eMESSAGEWINDOW_CENTRE);
	EndWindow(eMESSAGEWINDOW_TOP);
	EndWindow(eMESSAGEWINDOW_BOTTOM);
	EndWindow(eMESSAGEWINDOW_BOTTOMCENTRED);
	this->frame = g_eventMappings[findInEventMappingArray(eventId)].values[1];
}

// Address: 0x00023380
// Status: matching
// CEventPlayer::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000233A0
// Status: matching
// Loads the event, makes the buffers of the depth sort, readies the first voice and the subtitles, and gives
// every actor what its part source needs.
void CEventPlayer::LoadEvent() {
	D3DVECTOR from = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR to = { 0.0f, 0.0f, -1.0f };
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	this->LoadEventData(FileGet(eFILETYPE_EVENT, this->eventId, eEVENTDATA_FILE, 0));
	if (this->data->entityCount > 0) {
		this->depths = new float[this->data->entityCount];
		this->order = new int[this->data->entityCount];
	}
	this->index = 0;
	while (g_eventMappings[this->index].id != this->eventId) {   // does not end for an id that is not in the table
		this->index++;
	}
	EventSounds * sounds = &this->data->soundList;
	StopVoiceLines();
	if (sounds->count > 0) {
		PrepareVoiceStream(0, *sounds->list);
	}
	CActBase * display = g_lpActMan->GetAction(eACTID_SCREENBARS);
	if (this->data->lineCounts[this->data->language] != NULL) {
		if (this->data->showBars != 0 && display == NULL) {
			new CScreenBars(g_lpActMan->GetAction(eACTID_MISSION), eACTID_SCREENBARS, eACTFLAG_OPAQUE1, CScreenBars::PLACE_OFF, 1.5f, 0);
			SetBarsFrames(30.0f);
			SetBarsTarget(CScreenBars::PLACE_BARS);
		}
		this->lineWait = *this->data->lineWaits[this->data->language] - 1;
		if (this->lineWait < 0) {
			this->lineWait = 0;
		}
	} else if (display == NULL) {
		new CScreenBars(g_lpActMan->GetAction(eACTID_MISSION), eACTID_SCREENBARS, eACTFLAG_OPAQUE1, CScreenBars::PLACE_OFF, 1.5f, 0);
		SetBarsFrames(30.0f);
		SetBarsTarget(CScreenBars::PLACE_BARS);
	}
	camera->SetFrom(&from);
	camera->SetTo(&to);
	camera->SetDrawChildren(0);
	for (UINT i = 0; i < this->data->entityCount; i++) {
		if (this->entities[i]->record->effects.count != 0) {
			this->entities[i]->effectHandles = new int[this->entities[i]->record->effects.count];
		}
		if (this->entities[i]->record->cues.count != 0) {
			this->entities[i]->soundHandles = new int[this->entities[i]->record->cues.count];
		}
	}
	camera->SetRegionsFollowEye(this->data->regionsFollowEye);
	if (this->data->drawStageObjects == 0) {
		CStageObjectManager * manager = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
		if (manager != NULL) {
			manager->SetDrawInEvents(FALSE);
		}
	}
	this->PatchActors();
	for (UINT i = 0; i < this->data->entityCount; i++) {
		if (this->data->kindCount > 0 && this->data->isLoaded[this->entities[i]->record->kind] != 0 &&
		    this->entities[i]->record->motionCount > 0) {
			this->entities[i]->blendedPose = NewAnimation(this->data->motions[*this->entities[i]->record->motions], 1);
		}
	}
	for (UINT i = 0; i < this->data->entityCount; i++) {
		if (i >= 2 && this->data->isLoaded[this->entities[i]->record->kind] != 0) {
			(this->*g_loadMovers[this->entities[i]->mover])(i);
		}
	}
}

// Address: 0x00023790
// Status: matching
// Loads the event when its file is there, waits for the first voice, and then plays a frame of it. The event
// ends when its last frame is over and no subtitle or voice runs, or by A or start if it was seen before.
void CEventPlayer::Exec0Event() {
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	D3DVECTOR from = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR to = { 0.0f, 0.0f, -1.0f };
	switch (this->state) {
	case STATE_PLAYS:
		this->StepActors();
		for (UINT i = 0; i < this->data->entityCount; i++) {
			this->StepPlayerActor(i);
			this->UpdateLooks(i);
			this->RunEffectCues(i);
			this->RunSoundCues(i);
			if (i >= 2 && this->data->partSource[this->entities[i]->record->kind] > eEVENTACTOR_NONE) {
				(this->*g_updateMovers[this->entities[i]->mover])(i);
			}
		}
		{
			int playing = this->StepSubtitles();
			this->PlaceEventCamera();
			this->StartScreenFades();
			this->PlayVoiceStreams();
			if (this->frame < this->data->frameCount - 1) {
				if (this->frameHold == 0) {
					this->frame++;
				}
			} else {
				int finished = GetWindowState(this->textBox);
				if (playing != 0 && finished == eWINDOWSTATE_NONE && GetVoiceLineState(0) == eSTREAMSTATE_STOPPED && GetVoiceLineState(1) == eSTREAMSTATE_STOPPED) {
					this->EndEvent();
					return;
				}
			}
		}
		if (g_SaveData.GetEventSeen(this->eventId) && (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
			this->EndEvent();
		}
		break;
	case STATE_WAITS_FOR_VOICE:
		if (GetVoiceLineState(0) == eSTREAMSTATE_PLAYS) {
			this->state = STATE_PLAYS;
		}
		camera->SetFrom(&from);
		camera->SetTo(&to);
		camera->SetDrawChildren(0);
		break;
	case STATE_WAITS_FOR_FILE:
		if (FileCheck(eFILETYPE_EVENT, this->eventId)) {
			this->LoadEvent();
			if (this->data->soundList.count != 0) {
				if (this->eventId < 200 || this->eventId >= 0x118) {
					FadeStream(0, eSTREAMFADEEND_PLAYSON, 0.95f, 0x3C);
				}
				this->state = STATE_WAITS_FOR_VOICE;
			} else {
				this->state = STATE_PLAYS;
			}
		}
		break;
	}
}

// Address: 0x0001E600
// Status: matching
// What the event's file does not say, by the name of the model: the second texture of the escort car and the
// yakuza's car, the later draw phase of lights and wind, and the movers of the escort car and the searchlight.
void CEventPlayer::PatchActors() {
	EventData * data = this->data;
	for (UINT i = 0; i < data->kindCount; i++) {
		if (data->partSource[i] == eEVENTACTOR_OWN && strstr(data->kindNames[i], "gosousha_run.mdb") != NULL) {
			data->parts[i][0]->stage1Key = (DWORD)FileGet(eFILETYPE_STAGEOBJ, 0, eSTAGEOBJDATA_TEXTURE1, 4);
		}
	}
	for (UINT i = 0; i < data->kindCount; i++) {
		if (data->partSource[i] == eEVENTACTOR_OWN && strstr(data->kindNames[i], "dl_01_yakuza_.mdb") != NULL) {
			data->textureKeyKind[i] = 2;
			data->parts[i][0]->stage1Key = 2;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->kindNames[entity->record->kind], "_sl_03_ori_.mdb") != NULL) {
			entity->drawPhase = eDRAWPHASE_SORTED3;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->kindNames[entity->record->kind], "e_searchlight_light.mdb") != NULL) {
			entity->drawPhase = eDRAWPHASE_SORTED3;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->kindNames[entity->record->kind], "e_tower_wind.mdb") != NULL) {
			entity->drawPhase = eDRAWPHASE_SORTED3;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->kindNames[entity->record->kind], "ntank_break_eye.mdb") != NULL) {
			entity->drawPhase = eDRAWPHASE_SORTED3;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		if (strstr(data->kindNames[this->entities[i]->record->kind], "gosousha_run.mdb") != NULL) {
			this->entities[i]->mover = eEVENTACTOR_ESCORTCAR;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		if (strstr(data->kindNames[this->entities[i]->record->kind], "slight.mdb") != NULL) {
			this->entities[i]->mover = eEVENTACTOR_SEARCHLIGHT;
		}
	}
}

// Address: 0x0001E8C0
// Status: matching
// Ends the event: marks it as seen, ends its effects, takes the bars away and deletes the event's actions.
void CEventPlayer::EndEvent() {
	g_SaveData.SetEventSeen(this->data->eventId);
	FadeStream(0, eSTREAMFADEEND_PLAYSON, 1.0f, 0x3C);
	for (UINT i = 0; i < this->data->entityCount; i++) {
		for (UINT j = 0; j < this->entities[i]->record->effects.count; j++) {
			// a defect: a handle is only set when its effect starts, which it may not have done yet
			int handle = this->entities[i]->effectHandles[j];
			if (handle > 0) {
				EndEffect(handle);
			}
		}
	}
	for (UINT i = 0; i < this->data->entityCount; i++) {
		if (this->entities[i]->soundHandles != NULL) {
			delete[] this->entities[i]->soundHandles;
		}
		if (this->entities[i]->effectHandles != NULL) {
			delete[] this->entities[i]->effectHandles;
		}
	}
	g_lpActMan->setEventNextFrame(FALSE);
	EndWindow(eMESSAGEWINDOW_BOTTOMCENTRED);
	if (this->order != NULL) {
		delete[] this->order;
	}
	if (this->depths != NULL) {
		delete[] this->depths;
	}
	CActBase * display;
	if (this->data->lineCounts[this->data->language] != NULL) {
		if (this->data->showBars != 0) {
			display = g_lpActMan->GetAction(eACTID_SCREENBARS);
			if (display != NULL) {
				display->SetDelete(display);
				display->SetDeleteChild(display->m_lpChild);
			}
		}
	} else {
		display = g_lpActMan->GetAction(eACTID_SCREENBARS);
		if (display != NULL) {
			display->SetDelete(display);
			display->SetDeleteChild(display->m_lpChild);
		}
	}
	this->SetDelete(this);
	this->SetDeleteChild(this->m_lpChild);
	CActBase * event = g_lpActMan->GetAction(eACTID_EVENT);
	if (event != NULL) {
		event->SetDelete(event);
		event->SetDeleteChild(event->m_lpChild);
	}
}

// Address: 0x0001EAA0
// Status: matching
// The value of a curve at t, between the two keys around it; 0 and 1 stay as they are.
float CEventPlayer::MapThroughCurve(int curve, float t) {
	if (t == 0.0f || t == 1.0f) {
		return t;
	}
	EaseKey * prev;
	EaseKey * cur;
	for (UINT i = 1; i < 100; i++) {
		prev = &this->data->curves[curve][i - 1];
		cur = &this->data->curves[curve][i];
		if (cur->x > t) {
			break;
		}
	}
	return Lerp(prev->y, cur->y, (t - prev->x) / (cur->x - prev->x));
}

// Address: 0x0001EBE0
// Status: matching
// The segment of an actor's course at a frame, a scene only with useScene. Between segments it is the one that ended last, a path or a followed actor.
int CEventPlayer::FindSegment(int entity, UINT frame, int useScene, UINT * kind) {
	EventEntityRecord * record = this->entities[entity]->record;
	UINT i;
	for (i = 0; i < record->followCount; i++) {
		if (record->followStart[i] <= frame && frame <= record->followEnd[i]) {
			*kind = SEGMENT_FOLLOW;
			return i;
		}
	}
	if (useScene != 0) {
		for (i = 0; i < record->sceneCount; i++) {
			if (record->sceneStart[i] <= frame && frame <= record->sceneEnd[i]) {
				*kind = SEGMENT_SCENE;
				return i;
			}
		}
	}
	UINT pathCount = record->pathCount;
	for (i = 0; i < pathCount; i++) {
		if (record->pathStart[i] <= frame && frame <= record->pathEnd[i]) {
			*kind = SEGMENT_PATH;
			return i;
		}
	}
	UINT followEnded = 0;
	int followIndex = -1;
	for (i = 0; i < record->followCount; i++) {
		UINT end = record->followEnd[i];
		if (followEnded < end && (int)end <= (int)frame) {
			followEnded = end;
			followIndex = i;
		}
	}
	int pathIndex = -1;
	UINT pathEnded = 0;
	for (i = 0; i < pathCount; i++) {
		UINT end = record->pathEnd[i];
		if (pathEnded < end && (int)end <= (int)frame) {
			pathEnded = end;
			pathIndex = i;
		}
	}
	int clamp = 0;
	if (followIndex < 0) {
		*kind = SEGMENT_PATH;
		clamp = 1;
	} else {
		if (pathIndex < 0) {
			*kind = SEGMENT_FOLLOW;
			return followIndex;
		}
		if (followEnded >= pathEnded) {
			*kind = SEGMENT_FOLLOW;
			return followIndex;
		}
		*kind = SEGMENT_PATH;
	}
	if (clamp == 0) {
		return pathIndex;
	}
	if (pathIndex < 0) {
		pathIndex = 0;
	}
	return pathIndex;
}

// Address: 0x0001ED60
// Status: matching
// The motions of an actor that play at a frame, two at most; returns how many.
int CEventPlayer::FindMotions(int entity, UINT frame, int * out) {
	EventEntityRecord * record = this->entities[entity]->record;
	if (record->motionCount <= 0) {
		return 0;
	}
	out[1] = -1;
	out[0] = -1;
	UINT found = 0;
	for (UINT i = 0; i < record->motionCount && found < 2; i++) {
		if (record->motionStart[i] <= frame && frame <= record->motionEnd[i]) {
			out[found++] = i;
		}
	}
	return found;
}

// Address: 0x0001EDD0
// Status: matching
// Plays a scene segment: the camera animation at the segment's frame, turned by the segment's angle
// and placed at its position or at another actor. Keeps what it gives for the camera in
// sceneTarget, sceneRoll and sceneFov.
void CEventPlayer::SampleScene(int entity, int index, int frame, D3DVECTOR * out) {
	EventEntityRecord * record = this->entities[entity]->record;
	this->sceneFlags = record->sceneFlags[index];
	PushIdentityMatrix();
	int pathId;
	DWORD value;
	D3DVECTOR parentPosition;
	D3DVECTOR parentDirection;
	CameraBlock result;
	CameraBlock in;
	D3DVECTOR * origin;
	UINT parent = record->sceneParent[index];
	if (parent == 0) {
		origin = &record->scenePosition[index];
	} else if (parent < this->data->entityCount) {
		if (this->SampleActor(parent, frame, &parentPosition, &pathId, &parentDirection, &value, 0) != 0) {
			origin = &parentPosition;
		} else {
			origin = &record->scenePosition[index];
		}
	} else {
		origin = &record->scenePosition[index];
	}
	TranslateCoord(&origin->x);
	memset(&in, 0, sizeof(in));
	RotateY((int)(record->sceneAngle[index].y * (65536.0f / 360.0f)));
	SampleCameraAnim(&in, this->data->sceneAnimations[index],
	             (float)record->sceneFrame[index] + ((float)frame - (float)record->sceneStart[index]) * record->sceneSpeed[index] * 0.5f,
	             &result);
	PopMatrix();
	if ((this->sceneFlags & SCENE_POSITION) != 0) {
		out->x = result.position.x;
		out->y = result.position.y;
		out->z = result.position.z;
	} else if (this->SampleActor(entity, frame, out, &pathId, &parentDirection, &value, 0) == 0) {
		*out = record->scenePosition[index];
	}
	this->sceneTarget.x = result.target.x;
	this->sceneTarget.y = result.target.y;
	this->sceneTarget.z = result.target.z;
	this->sceneRoll = result.roll;
	this->sceneFov = result.fov;
}

// Address: 0x0001EFC0
// Status: matching
// Quality: stand-in (the weights of the direction read through a volatile cast: the original loads them ahead of the local
// vectors)
// Weights written out as `(second - position_)` and `(position_ - first)` load first without the cast, but then the
// position takes its first two sums in another order. The parentheses in the sums give the original term order.
// Written out `/ (second - first)` keeps the six divisions (a span local becomes one reciprocal); the step pair is one
// array (original slots); the count - 2 case computes its difference directly (the original keeps the x difference on the
// FPU for both paths).
// Samples a path segment of an actor at a frame: the position between the
// two points around it (the curve of the path may bend the parameter), the
// direction it moves in (blended between the directions at the two points)
// and the value of the point before it.
void CEventPlayer::SamplePath(int entity, int segment, int frame, D3DVECTOR * position, D3DVECTOR * direction, DWORD * value) {
	EventEntityRecord * record = this->entities[entity]->record;

	int start = record->pathStart[segment];
	int end = record->pathEnd[segment];
	UINT path = record->pathIds[segment];
	EventData * data = this->data;
	int length = end - start;
	UINT count = data->pathPointCount[path];
	D3DVECTOR * points = data->pathPoints[path];
	DWORD * values = data->pathValues[path];
	if (count == 1 || frame < start || length <= 0) {
		*position = points[0];
		direction->x = 0.0f;
		direction->y = 0.0f;
		direction->z = -1.0f;
		*value = values[0];
		return;
	}
	if (frame > end) {
		*position = points[count - 1];
		direction->x = position->x - points[count - 2].x;
		direction->y = position->y - points[count - 2].y;
		direction->z = position->z - points[count - 2].z;
		*value = values[count - 1];
		return;
	}
	float t = (float)(UINT)(frame - start) / (float)length;
	if (data->pathEased[path] != 0) {
		t = this->MapThroughCurve(path, t);
	}
	UINT index = (int)(t * (float)(count - 1));
	float first = (float)index * (float)length / (float)(count - 1);
	float second = (float)length * (float)(index + 1) / (float)(count - 1);
	float position_ = (float)length * t;
	if (position_ == (float)length) {
		*position = points[index];
		*value = values[index];
		return;
	}
	D3DVECTOR * point = &points[index];
	float after = second - position_;
	float before = position_ - first;
	position->x = (after * point[0].x + before * point[1].x) / (second - first);
	position->y = ((after * point[0].y) + before * point[1].y) / (second - first);

	position->z = (before * point[1].z + after * point[0].z) / (second - first);
	*value = values[index];
	if (index == count - 1) {
		direction->x = point[0].x - point[-1].x;
		direction->y = point[0].y - point[-1].y;
		direction->z = point[0].z - point[-1].z;
		return;
	}
	if (index == count - 2) {
		direction->x = point[1].x - point[0].x;
		direction->y = point[1].y - point[0].y;
		direction->z = point[1].z - point[0].z;
		return;
	}
	D3DVECTOR step[2];   // the steps into and out of the point
	step[0].x = point[1].x - point[0].x;
	step[0].y = point[1].y - point[0].y;
	step[0].z = point[1].z - point[0].z;
	vNormalized(&step[0], &step[0]);
	step[1].x = points[index + 2].x - point[1].x;
	step[1].y = point[2].y - point[1].y;
	step[1].z = point[2].z - point[1].z;
	vNormalized(&step[1], &step[1]);
	direction->x = (*(volatile float *)&before * step[1].x + *(volatile float *)&after * step[0].x) / (second - first);
	direction->y = ((*(volatile float *)&after * step[0].y) + *(volatile float *)&before * step[1].y) / (second - first);
	direction->z = (*(volatile float *)&before * step[1].z + (*(volatile float *)&after * step[0].z)) / (second - first);
}

// Address: 0x0001F340
// Status: matching
// Where an actor is at a frame, the direction it moves in and the value of its path there. Returns 0 when it
// has no segment, 2 for a scene, else 1.
int CEventPlayer::SampleActor(int entity, UINT frame, D3DVECTOR * position, int * pathId, D3DVECTOR * direction, DWORD * value, int useScene) {
	EventEntityRecord * record = this->entities[entity]->record;
	UINT kind;
	int index = this->FindSegment(entity, frame, useScene, &kind);
	if (index < 0) {
		return 0;
	}
	switch (kind) {
	case SEGMENT_FOLLOW: {
		int unused;
		this->SampleActor(record->followActor[index], frame, position, &unused, direction, value, 0);
		position->x += record->followOffset[index].x;
		position->y += record->followOffset[index].y;
		position->z += record->followOffset[index].z;
		return 1;
	}
	case SEGMENT_SCENE:
		this->SampleScene(entity, index, frame, position);
		return 2;
	default:
		this->SamplePath(entity, index, frame, position, direction, value);
		*pathId = record->pathIds[index];
		return 1;
	}
}

// Address: 0x0001F450
// Status: matching
// The motions that an actor plays at a frame (indices in EventData::motions) and the frame of each: they run
// at half the event's rate, and loop or stay on the last frame. For two at once `blend` becomes the weight of
// the second, by how their segments overlap. Returns 0 when there is none.
int CEventPlayer::MotionFrames(int entity, int frame, int * indices, float * frames) {
	EventEntityRecord * record = this->entities[entity]->record;
	Motion ** table = this->data->motions;
	if (record->motionCount == 0 || table == NULL) {
		indices[1] = -1;
		indices[0] = -1;
		*frames = 0.0f;
		return 0;
	}
	int found = this->FindMotions(entity, frame, indices);
	if (found <= 0) {
		return 0;
	}
	for (int i = 0; i < found; i++) {
		int index = indices[i];
		if (index >= 0) {
			float speed = record->motionSpeed[index];
			if (speed <= 0.0f) {
				speed = 0.0001f;
			}
			Motion * animation = table[record->motions[index]];
			if (animation == NULL) {
				return 0;
			}
			int ticks = record->motionOffset[index] - record->motionStart[index] + frame;
			if (record->motionLoop[index] != 0) {
				if (record->motionStart[index] == record->motionEnd[index]) {
					frames[i] = (float)record->motionOffset[index];
				} else {
					int period = (int)((float)(animation->frames * 2) / speed);
					frames[i] = (float)(ticks % period) * speed * 0.5f;
				}
			} else {
				float f = speed * (float)ticks * 0.5f;
				float last = (float)animation->frames;
				if (!(f < last)) {
					f = last - 1.0f;
				}
				frames[i] = f;
			}
			int count = (table[record->motions[index]])->frames;
			if ((float)count <= frames[i]) {
				frames[i] = (float)(count - 1);
			}
		}
	}
	if (found >= 2) {
		UINT startB = record->motionStart[indices[1]];
		UINT startA = record->motionStart[indices[0]];
		int mode;
		if (startB == startA) {
			mode = 2;
		} else if (startB < startA) {
			mode = (record->motionEnd[indices[1]] < record->motionEnd[indices[0]]) ? 1 : 2;
		} else {
			mode = (record->motionEnd[indices[0]] < record->motionEnd[indices[1]]) ? 0 : 2;
		}
		switch (mode) {
		case 0:
			this->entities[entity]->blend = ((float)frame - (float)startB) / ((float)record->motionEnd[indices[0]] - (float)startB);
			break;
		case 1:
			this->entities[entity]->blend = 1.0f - ((float)frame - (float)startA) / ((float)record->motionEnd[indices[1]] - (float)startA);
			break;
		default:
			this->entities[entity]->blend = 0.5f;
			break;
		}
	}
	if (indices[0] >= 0) {
		indices[0] = record->motions[indices[0]];
	}
	if (indices[1] >= 0) {
		indices[1] = record->motions[indices[1]];
	}
	return 1;
}

// Address: 0x0001F750
// Status: matching
// The heading of an actor as a 16-bit angle, 0 toward -z.
int CEventPlayer::ActorHeading(int entity) {
	D3DVECTOR forward = { 0.0f, 0.0f, -1.0f };
	D3DVECTOR heading = this->entities[entity]->direction;
	heading.y = 0.0f;
	float length = FSqrt(heading.x * heading.x + heading.z * heading.z);
	heading.x = heading.x * (1.0f / length);
	heading.z = (1.0f / length) * heading.z;
	float cosine = vDot(&heading, &forward);
	int angle = ACos(cosine);
	if (heading.x > 0.0f) {
		return 0x10000 - angle;
	}
	return angle;
}

// Address: 0x0001F820
// Status: matching
// Takes a motion from the event's file, or from the policeman's when the event says so.
void CEventPlayer::LoadMotion(UINT index) {
	EventData * file = (EventData *)FileGet(eFILETYPE_EVENT, this->data->eventId, eEVENTDATA_FILE, 0);
	switch (file->motionFromEnemy[index]) {
	case 1: {
		EnemyFile * enemy = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KEIKAN, 0, 0);
		if (enemy != NULL) {
			this->data->motions[index] = enemy->animations[file->motionEnemyIndex[index]];
		}
		break;
	}
	default:
		this->data->motions[index] = (Motion *)FileGet(eFILETYPE_EVENT, this->data->eventId, eEVENTDATA_MOTION, index);
		break;
	}
}

// Address: 0x0001F8B0
// Status: matching
// Fills in the parts of a kind of actor from where g_partSources says; a kind whose file is not loaded is
// switched off. All parts get full alpha, and those of a kind with an outline get it, but not the shadow model.
void CEventPlayer::LoadActorParts(UINT kind) {
	EventData * data = this->data;
	if (data->isLoaded[kind] == 0) {
		return;
	}
	EnemyFile * file;
	switch (this->data->partSource[kind]) {
	case eEVENTACTOR_NONE:
		data->isLoaded[kind] = 0;
		break;
	case eEVENTACTOR_PLAYER: {
		data->partCount[kind] = 0xD;
		UINT id = data->characterIds[kind];
		int slot = data->playerSlot[kind];
		if (slot >= 0) {
			id = g_lpActMan->GetGlobal((eGLOBAL)(slot + eGLOBAL_CHARID_BASE));
		}
		if (FileGet(eFILETYPE_CURRENT_PLAYER, id, ePLAYERDATA_MODEL, 0) != NULL) {
			for (int j = 0; j < data->partCount[kind]; j++) {
				data->parts[kind][j] = (CModel *)FileGet(eFILETYPE_CURRENT_PLAYER, id, ePLAYERDATA_MODEL, j);
			}
			if (data->hasShadowModel[kind] == 0) {
				break;
			}
			data->shadowModels[kind] = (CShadowModel *)FileGet(eFILETYPE_CURRENT_PLAYER, id, ePLAYERDATA_SHADOWMODEL, 0);
		} else if (FileGet(eFILETYPE_PLAYER, id, ePLAYERDATA_MODEL, 0) != NULL) {
			for (int j = 0; j < data->partCount[kind]; j++) {
				data->parts[kind][j] = (CModel *)FileGet(eFILETYPE_PLAYER, id, ePLAYERDATA_MODEL, j);
			}
			if (data->hasShadowModel[kind] == 0) {
				break;
			}
			data->shadowModels[kind] = (CShadowModel *)FileGet(eFILETYPE_PLAYER, id, ePLAYERDATA_SHADOWMODEL, 0);
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case eEVENTACTOR_HAYASHI: case eEVENTACTOR_KEIKAN: case eEVENTACTOR_ARMKAIJIN: case eEVENTACTOR_FIREKAIJIN:
	case eEVENTACTOR_ARMED: case eEVENTACTOR_KIGURUMI: case eEVENTACTOR_ZAKO: case eEVENTACTOR_NOISETANK1:
	case eEVENTACTOR_NOISETANK2:
	case eEVENTACTOR_TANK1: case eEVENTACTOR_ROBO1: case eEVENTACTOR_TRAIN1: case eEVENTACTOR_TOWER: case eEVENTACTOR_TANK2:
	case eEVENTACTOR_AKUMU1: case eEVENTACTOR_ZAKO2: case eEVENTACTOR_PATCAR: case eEVENTACTOR_AKUMU2: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		data->partCount[kind] = source->count;
		file = (EnemyFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			for (int j = 0; j < source->count; j++) {
				data->parts[kind][j] = file->models[j];
			}
			if (data->hasShadowModel[kind] != 0 && source->shadowPart >= 0) {
				data->shadowModels[kind] = (CShadowModel *)file->models[source->shadowPart];
			}
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case eEVENTACTOR_ROBO2: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		data->partCount[kind] = source->count;
		file = (EnemyFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			for (int j = 0; j < source->count; j++) {
				data->parts[kind][j] = file->models[j];
			}
			if (data->hasShadowModel[kind] != 0 && source->shadowPart >= 0) {
				data->shadowModels[kind] = (CShadowModel *)file->models[source->shadowPart];
			}
			data->parts[kind][0] = file->models[6];
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case eEVENTACTOR_TRAIN2: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		file = (EnemyFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind][0] = file->models[4];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	case eEVENTACTOR_TRAIN3: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		file = (EnemyFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind][0] = file->models[1];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	case eEVENTACTOR_PEOPLE:
		file = (EnemyFile *)FileGet(eFILETYPE_PEOPLE, 0, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind][0] = file->models[kind % file->modelCount];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	EventPartSource * source = &g_partSources[data->partSource[kind]];
	for (int j = 0; j < data->partCount[kind]; j++) {
		if (data->isLoaded[kind] != 0 && data->parts[kind][j] != NULL) {
			data->parts[kind][j]->alphaOverride = 1.0f;
			data->parts[kind][j]->outlineAlpha = 1.0f;
			if (data->hasOutline[kind] != 0) {
				if (j != source->shadowPart) {
					SET_MODEL_FLAG(data->parts[kind][j], eMODELFLAG_OUTLINED, TRUE);
				}
			} else {
				SET_MODEL_FLAG(data->parts[kind][j], eMODELFLAG_OUTLINED, FALSE);
			}
		}
	}
}

// Address: 0x0001FD10
// Status: matching
// Gives the kind of the actor the fixed texture of SetDrawStates.
void CEventPlayer::UseFixedTextureKey(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	if (entity > 1 && data->isLoaded[actor->record->kind] != 0) {
		data->textureKeyKind[actor->record->kind] = 2;
	}
}

// Address: 0x0001FD50
// Status: matching
// Makes the two pieces of cloth of an actor from the parts 12 and 13 of its kind.
void CEventPlayer::MakeClothGrids(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	actor->firstGrid = new CClothGrid(data->parts[actor->record->kind][12]);
	actor->firstGrid->MakeGrid();
	actor->firstGrid->gravity = 0.0f;
	actor->firstGrid->velocityScale = 0.6f;
	actor->firstGrid->anchorPull = 0.08f;
	actor->firstGrid->windStrength = 0.0f;
	actor->firstGrid->wobbleStrength = 0.0f;
	actor->secondGrid = new CClothGrid(data->parts[actor->record->kind][13]);
	actor->secondGrid->MakeGrid();
	actor->secondGrid->gravity = 0.0f;
	actor->secondGrid->velocityScale = 0.6f;
	actor->secondGrid->anchorPull = 0.04f;
	actor->secondGrid->windStrength = 0.0f;
	actor->secondGrid->wobbleStrength = 0.0f;
}

// Address: 0x0001FE80
// Status: matching
// Lets the eyes close for 5 frames, about every 120 frames at random.
void CEventPlayer::UpdateBlink(UINT entity) {
	if ((int)(g_fRng.get() * 120.0f) == 0) {
		this->entities[entity]->blinkFrames = 5;
	}
	if (this->entities[entity]->blinkFrames > 0) {
		this->entities[entity]->blinkFrames--;
	}
}

// Address: 0x0001FED0
// Status: matching
// Moves the glow of the robo on by half a frame.
void CEventPlayer::AdvanceRoboGlow(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame(file->animations[19], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FF30
// Status: matching
// Moves the light of the barricade's file on by half a frame.
void CEventPlayer::AdvanceBarricadeEffect(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_BARRICADE, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame(file->animations[1], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FF90
// Status: matching
// Moves the light of the searchlight on by half a frame.
void CEventPlayer::AdvanceSearchLightGlow(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SEARCHLIGHT, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame(file->animations[2], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FFF0
// Status: matching
// Moves the two pieces of cloth with the pose of the actor, with a ball in each of two parts of the body to
// keep the second out of it, and the four models of the last stage on by half a frame.
void CEventPlayer::StepClothGrids(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	EnemyFile * file = NULL;
	file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	if (data->isLoaded[actor->record->kind] != 0) {
		CModel * model = data->parts[actor->record->kind][2];
		if (actor->motion != -1) {
			D3DVECTOR4 point;
			PushMatrix();
			TranslateCoord(&actor->position.x);
			RotateY(actor->heading + actor->turn);
			if (this->data->pathTilts[actor->pathId] != 0) {
				RotateX(actor->pitch);
			}
			RotateZ(actor->roll);
			model->Animate(data->motions[actor->motion], actor->motionFrame);
			model->LoadMeshMatrix(eBONE_NECK);
			actor->firstGrid->StepNodes();
			model->LoadMeshMatrix(eBONE_HIPS);
			TransformVertex(&point.x, &g_clothSphereOffset1.x);
			point.w = 3.1603f;
			actor->secondGrid->AddSphere(&point);
			model->LoadMeshMatrix(eBONE_RIGHTTHIGH);
			TransformVertex(&point.x, &g_clothSphereOffset2.x);
			point.w = 3.4805f;
			actor->secondGrid->AddSphere(&point);
			model->LoadMeshMatrix(eBONE_CHEST);
			actor->secondGrid->StepNodes();
			PopMatrix();
		}
		if (file != NULL) {
			for (UINT i = 0; i < 4; i++) {
				AdvanceMotionFrame(file->animations[i], &this->lastStageFrames[i], 0.5f, 0);
			}
		}
	}
}

// Address: 0x00020160
// Status: matching
// Moves the light of the patrol car on by half a frame.
void CEventPlayer::AdvancePatcarLight(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_PATCAR, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame(file->animations[4], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x000201C0
// Status: matching
// Draws the round shadow of the effect file under an actor, turned to the light.
void CEventPlayer::DrawShadow() {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0);
	LightSettings * source = g_lightStack.currentPart;
	if (file == NULL) {
		return;
	}
	CModel * object = file->models[0];
	if (object == NULL) {
		return;
	}
	int angle;
	if (source->rotationDirection.z != 0.0f) {
		angle = ATan(source->rotationDirection.x, source->rotationDirection.z) + 0x8000;
	} else if (source->rotationDirection.x > 0.0f) {
		angle = -0x4000;
	} else if (source->rotationDirection.x < 0.0f) {
		angle = 0x4000;
	} else {
		angle = 0;
	}
	PushMatrix();
	RotateY(angle);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
	object->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	PopMatrix();
}

// Address: 0x000202A0
// Status: matching
// The body and three parts on it.
void CEventPlayer::DrawPlayerParts(int entity, int phase, Motion * animation, float unused) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][1]->DrawAt(object);
		data->parts[kind][5]->DrawAt(object);
		data->parts[kind][9]->DrawAt(object);
	}
}

// Address: 0x00020330
// Status: matching
// The body and the round shadow.
void CEventPlayer::DrawWithShadow(int entity, int phase, Motion * animation, float unused) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		CModel * object = this->data->parts[actor->record->kind][0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		this->DrawShadow();
	}
}

// Address: 0x000203A0
// Status: matching
// The body with its outline, and the round shadow.
void CEventPlayer::DrawNoiseTank(int entity, int phase, Motion * animation, float unused) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		CModel * object = this->data->parts[actor->record->kind][0];
		SET_MODEL_FLAG(object, eMODELFLAG_OUTLINED, TRUE);
		object->alphaOverride = 1.0f;
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		this->DrawShadow();
	}
}

// Address: 0x00020420
// Status: matching
// The body, the head that the first look value picks, and the round shadow.
void CEventPlayer::DrawArmKaijin(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		int look[3];
		for (int i = 0; i <= 2; i++) {
			look[i] = actor->look.value[i];
			if (look[i] < 0) {
				look[i] = 0;
			}
		}
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][look[0] + 6]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x000204D0
// Status: matching
// The body and the head that the first look value picks.
void CEventPlayer::DrawFireKaijin(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		int look[3];
		for (int i = 0; i <= 2; i++) {
			look[i] = actor->look.value[i];
			if (look[i] < 0) {
				look[i] = 0;
			}
		}
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][look[0] + 1]->DrawAt(object);
	}
}

// Address: 0x00020570
// Status: matching
// The body, the eyes, mouth and arms that the look values pick, and the round shadow. With
// look value 3 the eyes blink.
void CEventPlayer::DrawHayashi(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		int look[3];
		for (int i = 0; i <= 2; i++) {
			look[i] = actor->look.value[i];
			if (look[i] < 0) {
				look[i] = 0;
			}
		}
		if (look[0] == 3) {
			int partIndex = actor->blinkFrames <= 0 ? 4 : 3;
			data->parts[kind][partIndex]->DrawAt(object);
		} else {
			data->parts[kind][look[0] + 1]->DrawAt(object);
		}
		data->parts[kind][look[1] + 5]->DrawAt(object);
		data->parts[kind][look[2] + 9]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x00020670
// Status: matching
// The body, and its shadow model in the shadow phases.
void CEventPlayer::DrawTank(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	UINT kind = this->entities[entity]->record->kind;
	CModel * object = data->parts[kind][0];
	switch ((UINT)phase) {
	case eDRAWPHASE_SORTED2:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		break;
	case eDRAWPHASE_SHADOWINCR1:
	case eDRAWPHASE_SHADOWDECR1:
		if (data->hasShadowModel[kind] != 0) {
			CShadowModel * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020700
// Status: matching
void CEventPlayer::DrawSecondPart(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		CModel * object = this->data->parts[actor->record->kind][1];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
}

// Address: 0x00020760
// Status: matching
// The body, the paint on it and the glow in the later phase, and the shadow model.
void CEventPlayer::DrawRobo(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
	if (file == NULL) {
		return;
	}
	UINT kind = actor->record->kind;
	CPaintModel * object = (CPaintModel *)data->parts[kind][0];
	switch (phase) {
	case eDRAWPHASE_SORTED2:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		object->SetShaderConstants();
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->paintAmount[i] = 2.0f;
			} else {
				object->paintAmount[i] = 0.0f;
			}
		}
		break;
	case eDRAWPHASE_SORTED3:
		object->SetShaderConstants();
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
		data->parts[kind][2]->DrawAt(object);
		g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
		object->Animate(animation, frame);
		LoadMatrix(object->matrices->m);
		data->parts[kind][4]->Draw(file->animations[19], actor->effectFrame);
		g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		break;
	case eDRAWPHASE_SHADOWINCR1:
	case eDRAWPHASE_SHADOWDECR1:
		if (data->hasShadowModel[kind] != 0) {
			CShadowModel * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->DrawAt(object);
			}
		}
		break;
	}
}

// Address: 0x00020900
// Status: matching
// The body with all its paint, and the paint once more over it.
void CEventPlayer::DrawRoboWreck(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		CPaintModel * object = (CPaintModel *)data->parts[kind][0];
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->paintAmount[i] = 2.0f;
			} else {
				object->paintAmount[i] = 2.0f;
			}
		}
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		object->SetShaderConstants();
		data->parts[kind][0]->DrawAt(object);
	}
}

// Address: 0x000209B0
// Status: matching
void CEventPlayer::DrawFirstPart(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		CModel * object = this->data->parts[actor->record->kind][0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
}

// Address: 0x00020A10
// Status: matching
// The body with all its paint.
void CEventPlayer::DrawTrainWreck(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		CPaintModel * object = (CPaintModel *)data->parts[kind][0];
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->paintAmount[i] = 2.0f;
			} else {
				object->paintAmount[i] = 2.0f;
			}
		}
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
}

// Address: 0x00020A90
// Status: matching
// Akumu with the paint, the two pieces of cloth and the four models of the last stage, and the shadow model.
void CEventPlayer::DrawTaggedAkumu(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	UINT kind = actor->record->kind;
	switch ((UINT)phase) {
	case eDRAWPHASE_SORTED2: {
		CLayeredModel * object = (CLayeredModel *)data->parts[kind][2];
		for (int i = 0; i < 1; i++) {   // without the loop it compiles differently
			object->layerAlpha[i] = 2.0f;
		}
		object->stage23Key = eTEXTUREKEY_MARK1;
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][5]->DrawAt(object);
		data->parts[kind][8]->DrawAt(object);
		data->parts[kind][9]->DrawAt(object);
		PopMatrix();
		actor->firstGrid->DrawModel();
		actor->secondGrid->DrawModel();
		PushMatrix();
		if (file != NULL) {
			PushMatrix();
			LoadMatrix(this->matrix);
			TranslateCoord(&g_lastStagePosition.x);
			for (int i = 0; i < 4; i++) {
				file->models[i]->Draw(file->animations[i], this->lastStageFrames[i]);
			}
			PopMatrix();
		}
		break;
	}
	case eDRAWPHASE_SHADOWINCR1:
	case eDRAWPHASE_SHADOWDECR1:
		if (data->hasShadowModel[kind] != 0) {
			CShadowModel * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020C00
// Status: matching
// Akumu without the paint, the two pieces of cloth and the four models of the last stage, and the shadow model.
void CEventPlayer::DrawAkumu(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	if (file == NULL) {
		return;
	}
	UINT kind = actor->record->kind;
	switch ((UINT)phase) {
	case eDRAWPHASE_SORTED2: {
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][5]->DrawAt(object);
		data->parts[kind][8]->DrawAt(object);
		data->parts[kind][9]->DrawAt(object);
		PopMatrix();
		actor->firstGrid->DrawModel();
		actor->secondGrid->DrawModel();
		PushMatrix();
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		PushMatrix();
		LoadMatrix(this->matrix);
		TranslateCoord(&g_lastStagePosition.x);
		for (int i = 0; i < 4; i++) {
			file->models[i]->Draw(file->animations[i], this->lastStageFrames[i]);
		}
		PopMatrix();
		break;
	}
	case eDRAWPHASE_SHADOWINCR1:
	case eDRAWPHASE_SHADOWDECR1:
		if (data->hasShadowModel[kind] != 0) {
			CShadowModel * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020D70
// Status: matching
// The car, its light in the later phase, and its shadow model, raised by 6.
void CEventPlayer::DrawPatcar(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	UINT kind = actor->record->kind;
	CModel * object = data->parts[kind][0];
	SET_MODEL_FLAG(object, eMODELFLAG_OUTLINED, FALSE);
	switch (phase) {
	case eDRAWPHASE_SORTED2:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		break;
	case eDRAWPHASE_SORTED3: {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_PATCAR, 0, 0);
		if (file != NULL) {
			CModel * effect = file->models[2];
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw(file->animations[4], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	}
	case eDRAWPHASE_SHADOWINCR1:
	case eDRAWPHASE_SHADOWDECR1: {
		D3DVECTOR offset = { 0.0f, 6.0f, 0.0f };
		TranslateCoord(&offset.x);
		SET_MODEL_FLAG(data->parts[kind][1], eMODELFLAG_OUTLINED, FALSE);
		CModel * second = data->parts[kind][1];
		if (data->hasShadowModel[kind] != 0) {
			second->Draw(0, 0);
		}
		break;
	}
	}
}

// Address: 0x00020F10
// Status: matching
// The car, and in the later phase the light of the barricade's file.
void CEventPlayer::DrawGosousha(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	CModel * object = data->parts[actor->record->kind][0];
	if (actor->drawPhase == phase) {
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
	if (phase == eDRAWPHASE_SORTED3) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_BARRICADE, 0, 0);
		if (file != NULL) {
			CModel * effect = file->models[3];
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw(file->animations[1], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
	}
}

// Address: 0x00021010
// Status: matching
// The searchlight, and in the later phase its light.
void CEventPlayer::DrawSearchLight(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	CModel * object = data->parts[actor->record->kind][0];
	if (actor->drawPhase == phase) {
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
	if (phase == eDRAWPHASE_SORTED3) {
		EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SEARCHLIGHT, 0, 0);
		if (file != NULL) {
			CModel * effect = file->models[4];
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw(file->animations[2], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
	}
}

// Address: 0x00021110
// Status: matching
void CEventPlayer::DrawWithShadowAtFrame(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		CModel * object = this->data->parts[actor->record->kind][0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		this->DrawShadow();
	}
}

// Address: 0x00021180
// Status: matching
// The body and the second part on it, and the round shadow.
void CEventPlayer::DrawZako(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		CModel * object = data->parts[kind][0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind][1]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x00021200
// Status: matching
// All parts of the kind, each drawn twice; those of a layered kind the second time with their layer.
void CEventPlayer::DrawAllParts(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		if (data->drawMode[kind] == eEVENTDRAW_SHADOW) {
			CShadowModel * extra = data->shadowModels[kind];
			extra->Draw(0, 0);
			return;
		}
		for (int i = 0; i < data->partCount[kind]; i++) {
			CModel * part = data->parts[kind][i];
			if (part != NULL) {
				if (i == 0) {
					if (animation != 0) {
						part->Draw(animation, actor->motionFrame);
					} else {
						part->Draw(0, 0);
					}
				} else {
					part->DrawAt(data->parts[kind][0]);
				}
				if (data->isLayered[kind] != 0) {
					((CLayeredModel *)part)->layerV[0] = 0.0f;
					((CLayeredModel *)part)->layerAlpha[0] = 1.0f;
					if (i == 0) {
						if (animation != 0) {
							part->Draw(animation, actor->motionFrame);
						} else {
							part->Draw(0, 0);
						}
					} else {
						part->DrawAt(data->parts[kind][0]);
					}
				} else {
					// the same as above; written once behind the if it compiles differently
					if (i == 0) {
						if (animation != 0) {
							part->Draw(animation, actor->motionFrame);
						} else {
							part->Draw(0, 0);
						}
					} else {
						part->DrawAt(data->parts[kind][0]);
					}
				}
			}
		}
	}
}

// Address: 0x00021320
// Status: matching
// Draws an actor in the pose of its motion, by its mover.
void CEventPlayer::DrawActor(int entity, int phase) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	Motion * animation = NULL;
	if (g_alphaBlendEnabled != 1) {
		g_alphaBlendEnabled = 1;
		g_pMGameGLInterface->setAlphaBlendEnabled(1);
	}
	if (this->entities[entity]->record->motionCount != 0 && actor->motion != -1) {
		animation = data->motions[actor->motion];
	}
	UINT kind = actor->record->kind;
	if (data->isLoaded[kind] != 0) {
		if (phase == eDRAWPHASE_SORTED2 || phase == eDRAWPHASE_SORTED3) {
			if (data->drawMode[kind] == eEVENTDRAW_ADDED) {
				g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			} else {
				g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			}
		}
		(this->*g_drawMovers[actor->mover])(entity, phase, animation, actor->motionFrame);
		if (phase == eDRAWPHASE_SORTED2 || phase == eDRAWPHASE_SORTED3) {
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
	}
}

// Address: 0x00021420
// Status: matching
// Draws an actor at its place, unless it is a player's model, which draws itself.
void CEventPlayer::DrawPlacedActor(int index, unsigned phase) {
	EventEntity * actor = this->entities[index];
	if (actor->record->hasPlayerModel == 0 || this->data->partSource[actor->record->kind] != eEVENTACTOR_PLAYER) {
		PushMatrix();
		TranslateCoord(&actor->position.x);
		RotateY(actor->heading + actor->turn);
		if (this->data->pathTilts[actor->pathId] != 0) {
			RotateX(actor->pitch);
		}
		RotateZ(actor->roll);
		Scale(1.0f, 1.0f, 1.0f);
		this->DrawActor(index, phase);
		PopMatrix();
	}
}

// Address: 0x000214C0
// Status: matching
// Places the camera: it looks from the first actor to the second, with the roll and the field of
// view of the first one's keys. sceneFlags says what a scene gives in their place: 1 the field of
// view, 4 the roll, 8 the target.
void CEventPlayer::PlaceEventCamera() {
	D3DVECTOR none = { 0.0f, 0.0f, 0.0f };
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	camera->SetDrawChildren(1);
	int pathId;
	D3DVECTOR position;
	D3DVECTOR direction;
	DWORD value;
	int kind = this->SampleActor(0, this->frame, &position, &pathId, &direction, &value, 1);
	camera->SetFrom(&position);
	if (kind == 2 && (this->sceneFlags & SCENE_ROLL) != 0) {
		camera->SetRoll(this->sceneRoll);
	} else {
		EventEntityRecord * record = this->entities[0]->record;
		float frame = (float)this->frame;
		int angle;
		if (record->angleCount <= 0) {
			angle = 0;
		} else {
			UINT k;
			for (k = 0; k < record->angleCount; k++) {
				if ((float)record->angleKeys[k] > frame) {
					break;
				}
			}
			float value[2];
			UINT beforeKey;
			if (k == 0) {
				value[0] = 0.0f;
				beforeKey = 0;
			} else {
				value[0] = (float)record->angleValues[k - 1];
				beforeKey = record->angleKeys[k - 1];
			}
			if (k >= record->angleCount) {
				angle = (int)(value[0] * (65536.0f / 360.0f));
			} else if (record->angleEased[k] == 0) {
				angle = (int)(value[0] * (65536.0f / 360.0f));
			} else {
				value[1] = (float)record->angleValues[k];
				UINT span = record->angleKeys[k] - beforeKey;
				angle = (int)(((float)span != 0.0f ? Lerp(value[0], value[1], (frame - (float)beforeKey) / (float)span) : value[1]) * (65536.0f / 360.0f));
			}
		}
		camera->SetRoll(angle);
	}
	if (kind == 2 && (this->sceneFlags & SCENE_TARGET) != 0) {
		camera->SetTo(&this->sceneTarget);
	} else {
		if (this->SampleActor(1, this->frame, &position, &pathId, &direction, &value, 0) != 0) {
			camera->SetTo(&position);
		} else {
			camera->SetTo(&none);
		}
	}
	if (kind == 2 && (this->sceneFlags & SCENE_FOV) != 0) {
		camera->SetFov(this->sceneFov);
		return;
	}
	EventEntityRecord * record = this->entities[0]->record;
	float frame = (float)this->frame;
	int fov;
	if (record->fovCount <= 0) {
		fov = 0x3555;   // 75 degrees
	} else {
		UINT k;
		for (k = 0; k < record->fovCount; k++) {
			if ((float)record->fovKeys[k] > frame) {
				break;
			}
		}
		float value[2];
		UINT beforeKey;
		if (k == 0) {
			value[0] = 75.0f;
			beforeKey = 0;
		} else {
			value[0] = (float)record->fovValues[k - 1];
			beforeKey = record->fovKeys[k - 1];
		}
		if (k >= record->fovCount) {
			fov = (int)(value[0] * (65536.0f / 360.0f));
		} else if (record->fovEased[k] == 0) {
			fov = (int)(value[0] * (65536.0f / 360.0f));
		} else {
			value[1] = (float)record->fovValues[k];
			UINT span = record->fovKeys[k] - beforeKey;
			fov = (int)(((float)span != 0.0f ? Lerp(value[0], value[1], (frame - (float)beforeKey) / (float)span) : value[1]) * (65536.0f / 360.0f));
		}
	}
	camera->SetFov(fov);
}

// Address: 0x00021830
// Status: matching
// Steps the subtitles; returns 1 when the last is over or there are none. The next line is shown when the window
// is free, with the speaker's name in window 5 if the event has it, and its pages are turned after pageFrames.
int CEventPlayer::StepSubtitles() {
	char buffer[0x100];
	EventData * data = this->data;
	UINT lines = data->lineCounts[data->language];
	if (lines <= 0) {
		return 1;
	}
	if (this->line >= (int)lines) {
		return 1;
	}
	if (this->lineWait != 0) {
		this->lineWait--;
		return 0;
	}
	int line = this->line;
	if (line < 0) {
		line = 0;
	}
	if (line >= (int)lines) {
		line = lines - 1;
	}
	this->textBox = g_subtitleBoxes[data->lineStyles[data->language][line]];
	if (this->textBox == eMESSAGEWINDOW_BOTTOM && data->secondBoxFlags[data->language][line] != 0) {
		this->textBox = eMESSAGEWINDOW_BOTTOMCENTRED;
	}
	int status = GetWindowState(this->textBox);
	switch (status) {
	case eWINDOWSTATE_WAITS:
	case eWINDOWSTATE_WAITSLAST:
		if (this->pageCountdown <= 0) {
			this->pageCountdown = data->pageFrames[data->language][this->line][this->page] - 1;
			if (this->pageCountdown < 0) {
				this->pageCountdown = 0;
			}
		}
		this->pageCountdown--;
		if (this->pageCountdown <= 0) {
			TurnPage(this->textBox);
			this->page++;
			if (status == eWINDOWSTATE_WAITSLAST) {
				if (this->line + 1 < (int)data->lineCounts[data->language]) {
					this->lineWait = this->data->lineWaits[this->data->language][this->line + 1] - 1;
				} else {
					this->lineWait = 0;
				}
				if (this->lineWait < 0) {
					this->lineWait = 0;
					return 0;
				}
			}
		}
		break;
	case eWINDOWSTATE_NONE: {
		this->line++;
		line = this->line;
		if (line >= (int)data->lineCounts[data->language]) {
			return 1;
		}
		this->page = 0;
		this->textBox = g_subtitleBoxes[data->lineStyles[data->language][line]];
		if (this->textBox == eMESSAGEWINDOW_BOTTOM && data->secondBoxFlags[data->language][line] != 0) {
			this->textBox = eMESSAGEWINDOW_BOTTOMCENTRED;
		}
		char * text = data->texts[line];
		if (text[0] == '$' && text[1] == 'e') {
			return 1;
		}
		int id = data->lineCharacters[0][line];
		ShowTextMessage(this->textBox, id, data->charDelay, text, 0);
		if (g_eventMappings[findInEventMappingArray(this->eventId)].values[2] == 0) {
			return 0;
		}
		strcpy(buffer, "$n");
		strcat(buffer, g_talkSpeakerNames[data->language][id]);
		strcat(buffer, "$r$e$r");
		ShowTextMessage(eMESSAGEWINDOW_BOTTOMCENTRED, id, 0, buffer, 0);
		return 0;
	}
	}
	return 0;
}

// Address: 0x00021B20
// Status: matching
// Starts and stops the sounds of an actor at their frames and keeps them at their places. Those of the first
// two actors have a fixed place, those of the others one on the actor or a part of it.
void CEventPlayer::RunSoundCues(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventEntityRecord * record = actor->record;
	EventCues * cues = &record->cues;
	D3DVECTOR point;
	for (UINT i = 0; i < cues->count; i++) {
		if (cues->start[i] == this->frame) {
			UINT sound = cues->sound[i];
			if (sound == 0x39) {
				sound = this->data->eventId + 100;
			}
			actor->soundHandles[i] = playSound(sound, cues->volume[i], NULL);
		}
		UINT stop = cues->stop[i];
		if (stop != 0 && stop == this->frame) {
			StopSound(actor->soundHandles[i]);
			actor->soundHandles[i] = -1;
		}
		if (entity >= 2) {
			if (this->data->isLoaded[actor->record->kind] != 0) {
				CModel * model = this->data->parts[actor->record->kind][0];
				PushIdentityMatrix();
				TranslateCoord(&actor->position.x);
				RotateY(actor->heading + actor->turn);
				if (this->data->pathTilts[actor->pathId] != 0) {
					RotateX(actor->pitch);
				}
				RotateZ(actor->roll);
				if (cues->model[i] != 0) {
					if (actor->motion < 0) {
						model->Animate(0, 0);
					} else {
						model->Animate(this->data->motions[actor->motion], actor->motionFrame);
					}
					model->LoadMeshMatrix(cues->part[i]);
				}
				memset(&point, 0, sizeof(point));
				TranslateCoord(&cues->position[i].x);
				TransformVertex(&point.x, NULL);
				SetSoundPosition3D(actor->soundHandles[i], &point);
				PopMatrix();
			}
		} else {
			SetSoundPosition3D(actor->soundHandles[i], &cues->position[i]);
		}
	}
}

// Address: 0x00021D00
// Status: matching
// Starts the voice that is due in this frame and readies the next one in the other stream.
void CEventPlayer::PlayVoiceStreams() {
	EventSounds * sounds = &this->data->soundList;
	for (UINT i = 0; i < sounds->count; i++) {
		if (this->frame == sounds->frames[i]) {
			ResumeVoiceStream(this->voiceSlot);
			this->voiceSlot ^= 1;
			if (i < sounds->count - 1 && (UINT)sounds->frames[i + 1] < (UINT)this->data->frameCount) {
				PrepareVoiceStream(this->voiceSlot, sounds->list[i + 1]);
			}
			break;
		}
	}
}

// Address: 0x00021D90
// Status: matching
// Takes over the changes of the look values that are due, and hands them to the model of a player: values
// below 4 pick one of its own parts (0 with a blink the closed eyes), those from 4 on a model of the event.
void CEventPlayer::UpdateLooks(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventEntityRecord * record = actor->record;
	UINT i;
	if (!(this->data->kindCount > 0)) {
		return;
	}
	if (this->data->isLoaded[record->kind] == 0) {
		return;
	}
	for (i = 0; i < record->lookCount; i++) {
		if (record->lookFrame[i] == this->frame) {
			actor->look.value[record->lookSlot[i]] = record->lookValue[i];
		}
	}
	if (actor->record->hasPlayerModel == 0) {
		return;
	}
	if (this->data->partSource[actor->record->kind] != eEVENTACTOR_PLAYER) {
		return;
	}
	EventLook look = actor->look;
	for (i = 0; i <= 2; i++) {
		if (look.value[i] >= 4) {
			look.value[i] = -1;
		}
	}
	if (look.value[0] == 0 && actor->blinkFrames > 0) {
		look.value[0] = 1;
	}
	for (i = 0; i < 3; i++) {
		if (look.value[i] >= 0) {
			look.value[i] = g_lookParts[i][look.value[i]];
		}
	}
	actor->player->SetPartModels(look.value[0], look.value[1], look.value[2]);
	CModel * values[3];
	memset(values, 0, sizeof(values));
	if (actor->look.value[0] >= 4) {
		values[0] = this->data->lookModels[0][actor->look.value[0] - 4];
	}
	if (actor->look.value[1] >= 4) {
		values[1] = this->data->lookModels[1][actor->look.value[1] - 4];
	}
	if (actor->look.value[2] >= 4) {
		values[2] = this->data->lookModels[2][actor->look.value[2] - 4];
	}
	actor->player->SetReplacementModels(values[0], values[1], values[2]);
}

// Address: 0x00021F30
// Status: matching
// Starts the screen fade that is due in this frame.
void CEventPlayer::StartScreenFades() {
	EventFades * fades = &this->data->fades;
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	for (UINT i = 0; i < fades->count; i++) {
		if (this->frame == fades->frames[i]) {
			// a defect: the camera makes two steps a frame, so the fade takes half the time
			float speed = 1.0f / (float)fades->durations[i];
			BYTE from, to;
			if (fades->toBlack[i] == 0) {
				from = 0xFF;
				to = 0;
			} else {
				from = 0;
				to = 0xFF;
			}
			if (fades->white[i] == 0) {
				camera->SetColour(from << 24);
				camera->StartColourFade(to << 24, speed);
			} else {
				camera->SetColour(from << 24 | 0xFFFFFF);
				camera->StartColourFade(to << 24 | 0xFFFFFF, speed);
			}
		}
	}
}

// Address: 0x00022010
// Status: matching
// Starts and stops the effects of an actor at their frames and keeps them at their places, as RunSoundCues.
void CEventPlayer::RunEffectCues(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventEntityRecord * record = actor->record;
	EventEffects * effects = &record->effects;
	D3DVECTOR point;
	for (UINT i = 0; i < effects->count; i++) {
		if (effects->start[i] == this->frame) {
			actor->effectHandles[i] = MakeEventEffect(this->data->effectFiles[effects->kind[i]].records, 0, 0);
		}
		if (effects->stop[i] == this->frame) {
			StopEffectEmission(actor->effectHandles[i]);
		}
		if (entity >= 2) {
			CModel * model = this->data->parts[actor->record->kind][0];
			if (model != NULL) {
				PushIdentityMatrix();
				TranslateCoord(&actor->position.x);
				RotateY(actor->heading + actor->turn);
				if (this->data->pathTilts[actor->pathId] != 0) {
					RotateX(actor->pitch);
				}
				RotateZ(actor->roll);
				if (effects->model[i] != 0) {
					if (actor->motion < 0) {
						model->Animate(0, 0);
					} else {
						model->Animate(this->data->motions[actor->motion], actor->motionFrame);
					}
					model->LoadMeshMatrix(effects->part[i]);
				}
				memset(&point, 0, sizeof(point));
				TranslateCoord(&effects->position[i].x);
				TransformVertex(&point.x, NULL);
				SetEffectPosition(actor->effectHandles[i], &point);
				TransformNormal(&point.x, &effects->direction[i].x);
				SetEffectDirection(actor->effectHandles[i], &point);
				PopMatrix();
			}
		} else {
			SetEffectPosition(actor->effectHandles[i], &effects->position[i]);
			SetEffectDirection(actor->effectHandles[i], &effects->direction[i]);
		}
	}
}

// The tests that end cases 10 and 0xB of CEventPlayer::StepModelState; see its note.
// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes, and the tests written out in both cases as else-if chains take the helper's copy out of the fold)
static __forceinline void stepEnd7F(EventEntity * actor, int next) {
	if (next == 1) {
		actor->player->PlayAnimation(0x7F);
		actor->modelState = 0;
		return;
	}
	if (next == 4) {
		actor->modelState = 4;
		return;
	}
	if (next == 0xD) {
		actor->modelState = 0xD;
	}
}

// Address: 0x00022200
// Status: matching
// The animation of a player's model that has no motion of its own, by the value of its path: 0
// skating, 1 a jump, 2 a fall (skating while it stands still), 3 a grind. modelState goes from one to
// the other by short animations.
void CEventPlayer::StepModelState(UINT entityIndex) {
	EventEntity * actor = this->entities[entityIndex];
	int next;   // a defect: not set for another value of the path
	if (actor->pathValue == EventEntity::PATH_SKATE) {
		next = EventEntity::MODEL_STARTSKATE;
	}
	if (actor->pathValue == EventEntity::PATH_JUMP) {
		next = EventEntity::MODEL_STARTJUMP;
	}
	if (actor->pathValue == EventEntity::PATH_GRIND) {
		next = EventEntity::MODEL_STARTGRIND;
	}
	if (actor->pathValue == EventEntity::PATH_FALL) {
		next = EventEntity::MODEL_STARTSKATE;
		if (actor->speed != 0.0f) {
			next = EventEntity::MODEL_STARTFALL;
		}
	}
	if (actor->modelState == -1) {
		actor->modelState = next;
	}
	switch (actor->modelState) {
	case EventEntity::MODEL_LAND:
		// a defect, here and where a grind is left or entered: goes on while the animation still plays
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = EventEntity::MODEL_STARTSKATE;
			return;
		}
		break;
	case EventEntity::MODEL_STARTSKATE:
		actor->player->PlayAnimation(ePLAYERANIMATION_SKATE);
		actor->modelState = EventEntity::MODEL_SKATE;
		return;
	case EventEntity::MODEL_SKATE:
		if (actor->speed == 0.0f) {
			actor->player->PlayAnimation(ePLAYERANIMATION_STAND);
		} else {
			actor->player->PlayAnimation(ePLAYERANIMATION_SKATE);
		}
		if (next == EventEntity::MODEL_STARTJUMP) {
			actor->modelState = EventEntity::MODEL_STARTJUMP;
			return;
		}
		if (next == EventEntity::MODEL_STARTGRIND) {
			actor->modelState = EventEntity::MODEL_STARTGRIND;
			return;
		}
		if (next == EventEntity::MODEL_STARTFALL) {
			actor->modelState = EventEntity::MODEL_STARTFALL;
			return;
		}
		return;
	case EventEntity::MODEL_LEAVEGRIND:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = EventEntity::MODEL_STARTJUMP;
			return;
		}
		break;
	case EventEntity::MODEL_STARTJUMP:
		actor->player->PlayAnimation(ePLAYERANIMATION_JUMPFAST);
		actor->modelState = EventEntity::MODEL_JUMP;
		return;
	case EventEntity::MODEL_JUMP:
		if (actor->prevPosition.y > actor->position.y) {
			actor->modelState = EventEntity::MODEL_JUMPTOP;
			actor->stateFrames = 10;
			return;
		}
	case EventEntity::MODEL_JUMPFALL:
		if (next == EventEntity::MODEL_STARTSKATE) {
			actor->player->PlayAnimation(ePLAYERANIMATION_LANDHIGH);
			actor->modelState = EventEntity::MODEL_LAND;
			return;
		}
		if (next == EventEntity::MODEL_STARTFALL) {
			actor->modelState = EventEntity::MODEL_STARTFALL;
			return;
		}
		if (next == EventEntity::MODEL_STARTGRIND) {
			actor->modelState = EventEntity::MODEL_STARTGRIND;
		}
		break;
	case EventEntity::MODEL_JUMPTOP:
		if (--actor->stateFrames <= 0) {
			actor->player->PlayAnimation(ePLAYERANIMATION_JUMPFASTFALL);
			actor->modelState = EventEntity::MODEL_JUMPFALL;
			actor->stateFrames = 0x3C;
			return;
		}
		if (next == EventEntity::MODEL_STARTSKATE) {
			actor->player->PlayAnimation(ePLAYERANIMATION_LANDHIGH);
			actor->modelState = EventEntity::MODEL_LAND;
			return;
		}
		if (next == EventEntity::MODEL_STARTFALL) {
			actor->modelState = EventEntity::MODEL_STARTFALL;
			return;
		}
		if (next == EventEntity::MODEL_STARTGRIND) {
			actor->modelState = EventEntity::MODEL_STARTGRIND;
		}
		break;
	case EventEntity::MODEL_ENTERGRIND:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = EventEntity::MODEL_STARTGRIND;
			return;
		}
		break;
	case EventEntity::MODEL_STARTGRIND:
		actor->player->PlayAnimation(ePLAYERANIMATION_GRIND1);
		actor->modelState = EventEntity::MODEL_GRIND;
		return;
	case EventEntity::MODEL_GRIND:
		if (next == EventEntity::MODEL_STARTSKATE) {
			actor->player->PlayAnimation(ePLAYERANIMATION_GRIND1FALL);
			actor->modelState = EventEntity::MODEL_LAND;
			return;
		}
		if (next == EventEntity::MODEL_STARTJUMP) {
			actor->player->PlayAnimation(ePLAYERANIMATION_GRIND1JUMP);
			actor->modelState = EventEntity::MODEL_LEAVEGRIND;
			return;
		}
		if (next == EventEntity::MODEL_STARTFALL) {
			actor->player->PlayAnimation(ePLAYERANIMATION_GRIND1FALL);
			actor->modelState = EventEntity::MODEL_DROPFROMGRIND;
			return;
		}
		return;
	case EventEntity::MODEL_DROPFROMGRIND:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = EventEntity::MODEL_STARTFALL;
			return;
		}
		break;
	case EventEntity::MODEL_STARTFALL:
		actor->player->PlayAnimation(ePLAYERANIMATION_FALL);
		actor->modelState = EventEntity::MODEL_FALL;
		actor->stateFrames = 0xB4;
		return;
	case EventEntity::MODEL_FALL:
		if (--actor->stateFrames <= 0) {
			actor->player->PlayAnimation(ePLAYERANIMATION_LONGFALL);
			actor->modelState = EventEntity::MODEL_LONGFALL;
			return;
		}
		stepEnd7F(actor, next);
		break;
	case EventEntity::MODEL_LONGFALL:
		stepEnd7F(actor, next);
		break;
	}
}

// Address: 0x00022530
// Status: matching
// Moves the model of a player with its actor and gives it the pose of the actor's motions (two are blended),
// or an animation from the player's own file: the one that is due, else by StepModelState.
void CEventPlayer::StepPlayerActor(UINT entityIndex) {
	int angles[3] = { 0, 0, 0 };
	EventEntity * actor = this->entities[entityIndex];
	EventEntityRecord * record = actor->record;
	if (this->data->kindCount > 0 && this->data->isLoaded[record->kind] != 0 && record->hasPlayerModel != 0 && actor->player != NULL) {
		angles[0] = actor->pitch;
		angles[1] = actor->heading + actor->turn + 0x8000;
		actor->speed = vDist(&actor->position, &actor->prevPosition);
		if (actor->speed > 0.0f) {
			actor->speed = 100.0f;
		}
		actor->player->PlacePlayerAt(&actor->position, angles, actor->speed, 0.0f);
		if (actor->motion >= 0) {
			if (actor->secondMotion < 0) {
				actor->player->SetPose(this->data->motions[actor->motion], 0.0f, actor->motionFrame);
				return;
			}
			CModel * file;   // a defect: not set when neither file is there
			if (FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, ePLAYERDATA_MODEL, 0) != NULL) {
				file = (CModel *)FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, ePLAYERDATA_MODEL, 0);
			} else if (FileGet(eFILETYPE_PLAYER, actor->characterId, ePLAYERDATA_MODEL, 0) != NULL) {
				file = (CModel *)FileGet(eFILETYPE_PLAYER, actor->characterId, ePLAYERDATA_MODEL, 0);
			}
			if (file != NULL) {
				PoseTreeBlend(file->meshes, actor->blendedPose, 0,
					this->data->motions[actor->secondMotion], actor->secondMotionFrame,
					this->data->motions[actor->motion], actor->motionFrame, 1.0f - actor->blend);
				actor->player->SetPose(actor->blendedPose, 0.0f, 0);
				return;
			}
		} else if (actor->voiceHold < 0) {
			if (actor->voiceLine < 0) {
				for (UINT i = 0; i < record->voiceCount; i++) {
					if (record->voiceStart[i] == (UINT)this->frame) {
						actor->voiceLine = i;
						actor->player->PlayAnimation(record->voiceAnimation[i]);
						break;
					}
				}
			} else if (record->voiceStop[actor->voiceLine] == (UINT)this->frame) {
				actor->voiceLine = -1;
			}
			if (actor->voiceLine < 0) {
				this->StepModelState(entityIndex);
			}
		}
	}
}

// Address: 0x00022770
// Status: matching
// Gives all parts of all kinds their second texture and the light of the region that the camera is in.
void CEventPlayer::SetDrawStates() {
	EventData * data = this->data;
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	if (data != NULL) {
		D3DVECTOR * position = &camera->cameraPosition;
		int handle = g_stageRegions.FindRegion(position, this->regionHandle);
		this->regionHandle = handle;
		float light = g_stageRegions.GetLightValue(position, handle);
		for (UINT i = 0; i < data->kindCount; i++) {
			for (UINT j = 0; j < (UINT)data->partCount[i]; j++) {
				CModel * part = data->parts[i][j];
				if (part != NULL) {
					switch (data->textureKeyKind[i]) {
					case eTEXTUREKIND_CHARACTER:
						part->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
						break;
					case eTEXTUREKIND_STAGE:
						part->stage1Key = TextureKeyForKind(eTEXTUREKIND_STAGE);
						break;
					case 2:
						part->stage1Key = 0x299D7657;
						break;
					}
					part->stage1VOffset = light;
				}
			}
		}
	}
}

// Address: 0x00022840
// Status: matching
// Sorts depths, and order with them, from first to last: upwards with mode 0, else downwards.
void CEventPlayer::SortDepths(int mode, int first, int last) {
	float pivot = (this->depths[first] + this->depths[last]) * 0.5f;
	int i = first;
	int j = last;
	if (first < last) {
		do {
			float depth = this->depths[i];
			if (mode == 0) {
				while (depth < pivot) {
					depth = this->depths[++i];
				}
				depth = this->depths[j];
				while (depth > pivot) {
					depth = this->depths[--j];
				}
			} else {
				while (depth > pivot) {
					depth = this->depths[++i];
				}
				depth = this->depths[j];
				while (depth < pivot) {
					depth = this->depths[--j];
				}
			}
			if (i >= j) {
				break;
			}
			float swapDepth = this->depths[i];
			int swapActor = this->order[i];
			this->depths[i] = this->depths[j];
			this->order[i] = this->order[j];
			this->depths[j] = swapDepth;
			this->order[j] = swapActor;
			i++;
			j--;
			if (i == j) {
				j++;
			}
		} while (i < j);
	}
	if (first < i - 1) {
		this->SortDepths(mode, first, i - 1);
	}
	if (last > j + 1) {
		this->SortDepths(mode, j + 1, last);
	}
}

// Address: 0x00022990
// Status: matching
CEventPlayer::~CEventPlayer() {
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	if (camera != NULL) {
		camera->SetColour(0);
		camera->StartColourFade(0, 1.0f);
	}
	StopVoiceLines();
	pauseMusicVoiceStreams(0);
	PauseVoiceLine(0);
	EndWindow(eMESSAGEWINDOW_BALLOON);
	EndWindow(eMESSAGEWINDOW_BOARD);
	EndWindow(eMESSAGEWINDOW_CENTRE);
	EndWindow(eMESSAGEWINDOW_TOP);
	EndWindow(eMESSAGEWINDOW_BOTTOM);
	EndWindow(eMESSAGEWINDOW_BOTTOMCENTRED);
	if (this->entities != NULL) {
		for (UINT i = 0; i < this->data->entityCount; i++) {
			EventEntity * actor = this->entities[i];
			if (actor != NULL) {
				if (actor->blendedPose != NULL) {
					FreeAnimation(actor->blendedPose);
				}
				if (actor->player != NULL) {
					delete actor->player;
				}
				if (actor->firstGrid != NULL) {
					delete actor->firstGrid;
				}
				if (actor->secondGrid != NULL) {
					delete actor->secondGrid;
				}
				delete actor;
			}
		}
		delete[] this->entities;
	}
	if (g_ownsEventFile != 0) {
		FileFree(eFILETYPE_EVENT, this->data->eventId);
	}
}

// Address: 0x00022AF0
// Status: matching
// Moves the actors from the third on to the current frame: place, turn, roll, heading, pitch and motions.
void CEventPlayer::StepActors() {
	for (UINT i = 2; i < this->data->entityCount; i++) {
		D3DVECTOR direction;
		EventEntity * actor = this->entities[i];
		actor->prevPosition = actor->position;
		this->SampleActor(i, this->frame, &actor->position, &actor->pathId, &actor->direction, &actor->pathValue, 0);
		if (this->frame == 0) {
			actor->prevPosition = actor->position;
		}
		EventEntityRecord * record = this->entities[i]->record;
		float frame = (float)this->frame;
		int turn;
		if (record->turnCount <= 0) {
			turn = 0;
		} else {
			UINT k;
			for (k = 0; k < record->turnCount; k++) {
				if ((float)record->turnKeys[k] > frame) {
					break;
				}
			}
			float value[2];
			UINT beforeKey;
			if (k == 0) {
				value[0] = 0.0f;
				beforeKey = 0;
			} else {
				value[0] = (float)record->turnValues[k - 1];
				beforeKey = record->turnKeys[k - 1];
			}
			if (k >= record->turnCount) {
				turn = (int)(value[0] * (65536.0f / 360.0f));
			} else if (record->turnEased[k] == 0) {
				turn = (int)(value[0] * (65536.0f / 360.0f));
			} else {
				value[1] = (float)record->turnValues[k];
				UINT span = record->turnKeys[k] - beforeKey;
				turn = (int)(((float)span != 0.0f ? Lerp(value[0], value[1], (frame - (float)beforeKey) / (float)span) : value[1]) * (65536.0f / 360.0f));
			}
		}
		actor->turn = turn;
		frame = (float)this->frame;
		record = this->entities[i]->record;
		int roll;
		if (record->angleCount <= 0) {
			roll = 0;
		} else {
			UINT k;
			for (k = 0; k < record->angleCount; k++) {
				if ((float)record->angleKeys[k] > frame) {
					break;
				}
			}
			float value[2];
			UINT beforeKey;
			if (k == 0) {
				value[0] = 0.0f;
				beforeKey = 0;
			} else {
				value[0] = (float)record->angleValues[k - 1];
				beforeKey = record->angleKeys[k - 1];
			}
			if (k >= record->angleCount) {
				roll = (int)(value[0] * (65536.0f / 360.0f));
			} else if (record->angleEased[k] == 0) {
				roll = (int)(value[0] * (65536.0f / 360.0f));
			} else {
				value[1] = (float)record->angleValues[k];
				UINT span = record->angleKeys[k] - beforeKey;
				roll = (int)(((float)span != 0.0f ? Lerp(value[0], value[1], (frame - (float)beforeKey) / (float)span) : value[1]) * (65536.0f / 360.0f));
			}
		}
		actor->roll = roll;
		actor->heading = this->ActorHeading(i);
		if (this->data->pathTilts[actor->pathId] != 0) {
			direction = actor->direction;
			vNormalized(&direction, &direction);
			actor->pitch = ASin(direction.y);
		}
		this->MotionFrames(i, this->frame, &actor->motion, (float *)&actor->motionFrame);
	}
}

// Address: 0x00022E50
// Status: matching
// Makes the actors of the event from its records, the models of the players among them, and collects their
// parts and motions. A motion with motionRandom starts at a random frame.
void CEventPlayer::LoadEventData(void * unused) {
	int angles[3] = { 0, 0, 0 };
	D3DVECTOR position = { 0.0f, 0.0f, 0.0f };
	EventData * data = (EventData *)FileGet(eFILETYPE_EVENT, this->eventId, eEVENTDATA_FILE, 0);
	this->data = data;
	this->entities = new EventEntity *[data->entityCount];
	for (UINT i = 0; i < this->data->entityCount; i++) {
		this->entities[i] = new EventEntity(&this->data->records[i]);
	}
	for (UINT i = 2; i < this->data->entityCount; i++) {
		EventEntity * actor = this->entities[i];
		actor->characterId = -1;
		UINT kind = actor->record->kind;
		if (this->data->partSource[kind] == eEVENTACTOR_PLAYER) {
			int slot = data->playerSlot[kind];
			if (slot >= 0) {
				actor->characterId = g_lpActMan->GetGlobal((eGLOBAL)(slot + eGLOBAL_CHARID_BASE));
			} else {
				actor->characterId = data->characterIds[kind];
			}
		}
	}
	for (UINT i = 2; i < this->data->entityCount; i++) {
		EventEntity * actor = this->entities[i];
		EventEntityRecord * record = actor->record;
		if (this->data->partSource[record->kind] == eEVENTACTOR_PLAYER && record->hasPlayerModel != 0) {
			if (actor->characterId == -1) {
				this->data->isLoaded[record->kind] = 0;
			} else if (FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, ePLAYERDATA_MODEL, 0) != NULL) {
				actor->player = new CPlayerStandIn(actor->characterId, &position, angles, 0);
				actor->player->PlayAnimation(ePLAYERANIMATION_STAND);
			} else {
				this->data->isLoaded[actor->record->kind] = 0;
			}
		}
	}
	for (UINT i = 0; i < this->data->kindCount; i++) {
		this->LoadActorParts(i);
	}
	for (UINT i = 0; i < this->data->motionFileCount; i++) {
		this->LoadMotion(i);
	}
	for (UINT i = 0; i < this->data->entityCount; i++) {
		EventEntity * actor = this->entities[i];
		for (UINT j = 0; j < actor->record->motionCount; j++) {
			if (this->data->motions[actor->record->motions[j]] != NULL && actor->record->motionRandom[j] != 0) {
				actor->record->motionOffset[j] = (UINT)(g_fRng.get() * (float)(this->data->motions[actor->record->motions[j]])->frames);
			}
		}
	}
	for (UINT i = 2; i < this->data->entityCount; i++) {
		EventEntity * actor = this->entities[i];
		actor->mover = this->data->partSource[actor->record->kind];
	}
}

// Address: 0x000231E0
// Status: matching
// Sorts the actors from the third on by their distance from the camera, the farthest first.
void CEventPlayer::SortActors() {
	EventData * data = this->data;
	this->visibleCount = 0;
	for (int i = 0; i < (int)data->entityCount - 2; i++) {
		EventEntity * entity = this->entities[i + 2];
		D3DVECTOR position = entity->position;
		TransformVertex(&position.x, &position.x);
		this->depths[this->visibleCount] = position.z;
		this->order[this->visibleCount] = i + 2;
		this->visibleCount++;
	}
	if (this->visibleCount > 1) {
		this->SortDepths(1, 0, this->visibleCount - 1);
	}
}

// Address: 0x000232A0
// Status: matching
void CEventPlayer::DrawListEvent(unsigned phase) {
	StoreMatrix(this->matrix);
	switch (this->state) {
	case STATE_PLAYS:
		switch (phase) {
		case eDRAWPHASE_DEPTH2:
		case eDRAWPHASE_DEPTH3:
			this->SortActors();
			this->SetDrawStates();
			this->m_fZ = -10.0f;
			return;
		case eDRAWPHASE_SORTED2:
		case eDRAWPHASE_SORTED3:
			for (int i = 0; i < this->visibleCount; i++) {
				this->DrawPlacedActor(this->order[i], phase);
			}
			break;
		case eDRAWPHASE_SHADOWINCR1:
		case eDRAWPHASE_SHADOWDECR1:
			this->SortActors();
			for (int i = 0; i < this->visibleCount; i++) {
				this->DrawPlacedActor(this->order[i], phase);
			}
			break;
		}
		break;
	}
}

// Address: 0x001C4B90
const int g_subtitleBoxes[5] = { 0, 1, 2, 3, 4 };

// Address: 0x001EBAE0
D3DRECT g_eventFullScreenRect = { 0, 0, 640, 480 };

// Address: 0x001EBAF0
EventPartSource g_partSources[25] = {
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ eFILETYPE_ENEMY, 13, eENEMY_HAYASHI, -1 },
	{ eFILETYPE_ENEMY, 2, eENEMY_KEIKAN, -1 },
	{ eFILETYPE_ENEMY, 10, eENEMY_ARMKAIJIN, -1 },
	{ eFILETYPE_ENEMY, 5, eENEMY_FIREKAIJIN, -1 },
	{ eFILETYPE_ENEMY, 3, eENEMY_ARMED, -1 },
	{ eFILETYPE_ENEMY, 5, eENEMY_KIGURUMI, -1 },
	{ eFILETYPE_ENEMY, 2, eENEMY_ZAKO, -1 },
	{ eFILETYPE_ENEMY, 2, eENEMY_NOISETANK, -1 },
	{ eFILETYPE_ENEMY, 2, eENEMY_NOISETANK, -1 },
	{ eFILETYPE_PEOPLE, 0, 0, -1 },
	{ eFILETYPE_ENEMY, 4, eENEMY_TANK, 3 },
	{ eFILETYPE_ENEMY, 8, eENEMY_ROBO, 1 },
	{ eFILETYPE_ENEMY, 6, eENEMY_TRAIN, -1 },
	{ eFILETYPE_ENEMY, 6, eENEMY_TOWER, -1 },
	{ eFILETYPE_ENEMY, 4, eENEMY_TANK, 3 },
	{ eFILETYPE_ENEMY, 8, eENEMY_ROBO, 1 },
	{ eFILETYPE_ENEMY, 6, eENEMY_TRAIN, -1 },
	{ eFILETYPE_ENEMY, 16, eENEMY_AKUMU, 3 },
	{ eFILETYPE_ENEMY, 6, eENEMY_TRAIN, -1 },
	{ eFILETYPE_ENEMY, 2, eENEMY_ZAKO, -1 },
	{ eFILETYPE_ENEMY, 5, eENEMY_PATCAR, 1 },
	{ eFILETYPE_ENEMY, 16, eENEMY_AKUMU, 3 }
};

typedef void (CEventPlayer::*DrawMoverFn)(int entity, int phase, Motion * animation, float frame);
typedef void (CEventPlayer::*LoadMoverFn)(UINT entity);
// Address: 0x001EBC80
LoadMoverFn g_loadMovers[28] = {
	0,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::MakeClothGrids,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::UseFixedTextureKey,
	&CEventPlayer::MakeClothGrids,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	0
};

typedef void (CEventPlayer::*UpdateMoverFn)(UINT entity);
// Address: 0x001EBCF0
UpdateMoverFn g_updateMovers[28] = {
	0,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::UpdateBlink,
	&CEventPlayer::UpdateBlink,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::AdvanceRoboGlow,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::StepClothGrids,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::Nop1Arg,
	&CEventPlayer::AdvancePatcarLight,
	&CEventPlayer::StepClothGrids,
	&CEventPlayer::AdvanceBarricadeEffect,
	&CEventPlayer::AdvanceSearchLightGlow,
	0
};

// Address: 0x001EBD60
DrawMoverFn g_drawMovers[27] = {
	0,
	&CEventPlayer::DrawAllParts,
	&CEventPlayer::DrawPlayerParts,
	&CEventPlayer::DrawHayashi,
	&CEventPlayer::DrawWithShadow,
	&CEventPlayer::DrawArmKaijin,
	&CEventPlayer::DrawFireKaijin,
	&CEventPlayer::DrawAllParts,
	&CEventPlayer::DrawAllParts,
	&CEventPlayer::DrawZako,
	&CEventPlayer::DrawNoiseTank,
	&CEventPlayer::DrawAllParts,
	&CEventPlayer::DrawWithShadow,
	&CEventPlayer::DrawTank,
	&CEventPlayer::DrawRobo,
	&CEventPlayer::DrawFirstPart,
	&CEventPlayer::DrawFirstPart,
	&CEventPlayer::DrawSecondPart,
	&CEventPlayer::DrawRoboWreck,
	&CEventPlayer::DrawTrainWreck,
	&CEventPlayer::DrawTaggedAkumu,
	&CEventPlayer::DrawFirstPart,
	&CEventPlayer::DrawWithShadowAtFrame,
	&CEventPlayer::DrawPatcar,
	&CEventPlayer::DrawAkumu,
	&CEventPlayer::DrawGosousha,
	&CEventPlayer::DrawSearchLight
};

// Address: 0x001EBDCC
int g_lookParts[3][4] = {
	{ 1, 2, 3, 4 },
	{ 5, 6, 7, 8 },
	{ 9, 0xa, 0xb, 0xc }
};

// Address: 0x001EBE00
char * g_soundBanks[57] = {
	"SOUND_BANK_PLAYER_CMN_1P", "SOUND_BANK_PLAYER_CMN_2P", "SOUND_BANK_PLAYER_CMN_3P", "SOUND_BANK_PLAYER_CMN_4P", "SOUND_BANK_PLAYER_1P", "SOUND_BANK_PLAYER_2P", "SOUND_BANK_PLAYER_3P", "SOUND_BANK_PLAYER_4P",
	"SOUND_BANK_SYSTEM", "SOUND_BANK_DJK", "SOUND_BANK_PLAYER_CMN", "SOUND_BANK_PLAYER_BEAT", "SOUND_BANK_PLAYER_GUM", "SOUND_BANK_PLAYER_CORN", "SOUND_BANK_PLAYER_COMBO", "SOUND_BANK_PLAYER_BOOGIE",
	"SOUND_BANK_PLAYER_GARAM", "SOUND_BANK_PLAYER_RHYTH", "SOUND_BANK_PLAYER_CUBE", "SOUND_BANK_PLAYER_YOYO", "SOUND_BANK_PLAYER_SODA", "SOUND_BANK_PLAYER_CLUTCH", "SOUND_BANK_PLAYER_JAZZ", "SOUND_BANK_PLAYER_PJAM",
	"SOUND_BANK_PLAYER_RAPID99", "SOUND_BANK_PLAYER_IMMORTALS", "SOUND_BANK_PLAYER_NOISETANK", "SOUND_BANK_PLAYER_LSHOCKERS", "SOUND_BANK_PLAYER_DRIDERS", "SOUND_BANK_PLAYER_ZEROBEAT", "SOUND_BANK_PLAYER_ROBOY", "SOUND_BANK_PLAYER_POTS",
	"SOUND_BANK_PLAYER_GOUJI", "SOUND_BANK_PLAYER_AKUMU", "SOUND_BANK_ENEMY_CMN", "SOUND_BANK_ENEMY_POLICE", "SOUND_BANK_ENEMY_SEARCHLIGHT", "SOUND_BANK_ENEMY_HAYASHI_GUN", "SOUND_BANK_ENEMY_HAYASHI_BLADE", "SOUND_BANK_ENEMY_ARMY",
	"SOUND_BANK_ENEMY_CAR", "SOUND_BANK_ENEMY_HELI", "SOUND_BANK_ENEMY_HARRIER", "SOUND_BANK_ENEMY_TANK", "SOUND_BANK_ENEMY_ROBO", "SOUND_BANK_ENEMY_NOISETANK", "SOUND_BANK_ENEMY_FIREKAIJIN", "SOUND_BANK_ENEMY_ARMKAIJIN",
	"SOUND_BANK_ENEMY_TRAIN", "SOUND_BANK_ENEMY_BOSS", "SOUND_BANK_PEOPLE", "SOUND_BANK_STAGE00", "SOUND_BANK_STAGE01", "SOUND_BANK_STAGE02", "SOUND_BANK_STAGE03", "SOUND_BANK_STAGE04",
	"SOUND_BANK_GARAGE"
};

// Address: 0x001EBEE4
D3DVECTOR g_lastStagePosition = { 144.77585f, -658.3994f, 46.67175f };

// Address: 0x001EBEF0
D3DVECTOR g_clothSphereOffset2 = { -0.002f, 2.026f, -0.0081f };

// Address: 0x001EBEFC
D3DVECTOR g_clothSphereOffset1 = { -0.002f, 0.3996f, -0.6527f };

// Address: 0x00230D94
DWORD g_ownsEventFile = 0;


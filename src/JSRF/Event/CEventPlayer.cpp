/* JSRF Decompilation: JSRF/Event/CEventPlayer.cpp
The CEventPlayer object (vtable 0x001C4BA8, id 0x1DDD), 0x0001E4D0-0x000239C9: the actor constructor, the
constructor, destructor and end of the event, the animation helpers the update uses (the curve lookup,
the key search, the path interpolation), the per actor steps, the loader, the depth sort of the visible
actors, the draw (slot 6), the loader LoadEvent and the update (slot 4). The destructor is at 0x00022990
and the scalar deleting destructor at 0x00023380 is generated with the vtable by the constructor.
*/

#include "EventPlayerTypes.hpp"
#include "CEventCamera.hpp"   // CEventCamera
#include "../Stage/CStageRegions.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x0001E4D0
// Status: matching
// The three zeros are a loop: written as three stores (or memset), VC7 moves the
// store of unused_0x04 after them.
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
	this->drawPhase = 8;
	this->effectFrame = g_fRng.get() * 15.0f;
}

// Address: 0x0001E540
// Status: matching
CEventPlayer::CEventPlayer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CEventPlayer) - sizeof(CActBase));
	this->eventId = eventId;
	this->line = -1;
	EndWindow(0);
	EndWindow(1);
	EndWindow(2);
	EndWindow(3);
	EndWindow(4);
	EndWindow(5);
	this->frame = g_eventMappings[findInEventMappingArray(eventId)].values[1];
}

// Address: 0x00023380
// Status: matching
// CEventPlayer::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000233A0
// Status: matching
// Loads the event: the data record, the buffers of the depth sort, the row of
// the event in the event table, the bars of the text display, then what each
// actor allocates.
void CEventPlayer::LoadEvent() {
	D3DVECTOR from = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR to = { 0.0f, 0.0f, -1.0f };
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	this->LoadEventData(FileGet(eFILETYPE_EVENT, this->eventId, 0, 0));
	if (this->data->entityCount > 0) {
		this->depths = new float[this->data->entityCount];
		this->order = new int[this->data->entityCount];
	}
	this->index = 0;
	while (g_eventMappings[this->index].id != this->eventId) {
		this->index++;
	}
	EventSounds * sounds = &this->data->soundList;
	StopVoiceLines();
	if (sounds->count > 0) {
		PrepareVoiceStream(FALSE, *sounds->list);
	}
	CActBase * display = g_lpActMan->GetAction(eACTID_SCREENBARS);
	if (this->data->lineCounts[this->data->language] != NULL) {
		if (this->data->showBars != 0 && display == NULL) {
			new CScreenBars(g_lpActMan->GetAction(eACTID_MISSION), eACTID_SCREENBARS, (eACTFLAG)4, 0, 1.5f, 0);
			SetBarsFrames(30.0f);
			SetBarsTarget(1);
		}
		this->lineWait = *this->data->lineWaits[this->data->language] - 1;
		if (this->lineWait < 0) {
			this->lineWait = 0;
		}
	} else if (display == NULL) {
		new CScreenBars(g_lpActMan->GetAction(eACTID_MISSION), eACTID_SCREENBARS, (eACTFLAG)4, 0, 1.5f, 0);
		SetBarsFrames(30.0f);
		SetBarsTarget(1);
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
			this->entities[i]->blendedPose = NewAnimation((Motion *)this->data->motions[*this->entities[i]->record->motions], 1);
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
// Loads the event when its file is there, waits for the sound, then plays it:
// steps every actor, the camera and the text, and ends the event when the
// last frame has been shown or the player presses a button for an event seen
// before.
void CEventPlayer::Exec0Event() {
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	D3DVECTOR from = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR to = { 0.0f, 0.0f, -1.0f };
	switch (this->state) {
	case 2:
		this->StepActors();
		for (UINT i = 0; i < this->data->entityCount; i++) {
			this->StepPlayerActor(i);
			this->UpdateLooks(i);
			this->RunEffectCues(i);
			this->RunSoundCues(i);
			if (i >= 2 && this->data->partSource[this->entities[i]->record->kind] > 0) {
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
				if (playing != 0 && finished == 0 && GetVoiceLineState(0) == 0 && GetVoiceLineState(1) == 0) {
					this->EndEvent();
					return;
				}
			}
		}
		if (g_SaveData.GetEventSeen(this->eventId) && (g_activeControllerInput.pressedButtonMask & 5)) {
			this->EndEvent();
		}
		break;
	case 1:
		if (GetVoiceLineState(0) == 2) {
			this->state = 2;
		}
		camera->SetFrom(&from);
		camera->SetTo(&to);
		camera->SetDrawChildren(0);
		break;
	case 0:
		if (FileCheck(eFILETYPE_EVENT, this->eventId)) {
			this->LoadEvent();
			if (this->data->soundList.count != 0) {
				if (this->eventId < 200 || this->eventId >= 0x118) {
					FadeStream(0, 0, 0.95f, 0x3C);
				}
				this->state = 1;
			} else {
				this->state = 2;
			}
		}
		break;
	}
}

// Address: 0x0001E600
// Status: matching
// Patches the actors by the name of their model: the texture key of the armoured car and the yakuza, the draw phase of
// the lights, the wind and the eye of the noise tank, and the mover of the armoured car and the searchlight.
void CEventPlayer::PatchActors() {
	EventData * data = this->data;
	for (UINT i = 0; i < data->kindCount; i++) {
		if (data->partSource[i] == 1 && strstr(data->names[i], "gosousha_run.mdb") != NULL) {
			data->parts[i]->object[0]->stage1Key = (DWORD)FileGet(eFILETYPE_STAGEOBJ, 0, 0, 4);
		}
	}
	for (UINT i = 0; i < data->kindCount; i++) {
		if (data->partSource[i] == 1 && strstr(data->names[i], "dl_01_yakuza_.mdb") != NULL) {
			data->textureKeyKind[i] = 2;
			data->parts[i]->object[0]->stage1Key = 2;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->names[entity->record->kind], "_sl_03_ori_.mdb") != NULL) {
			entity->drawPhase = 0xD;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->names[entity->record->kind], "e_searchlight_light.mdb") != NULL) {
			entity->drawPhase = 0xD;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->names[entity->record->kind], "e_tower_wind.mdb") != NULL) {
			entity->drawPhase = 0xD;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		EventEntity * entity = this->entities[i];
		if (strstr(data->names[entity->record->kind], "ntank_break_eye.mdb") != NULL) {
			entity->drawPhase = 0xD;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		if (strstr(data->names[this->entities[i]->record->kind], "gosousha_run.mdb") != NULL) {
			this->entities[i]->mover = 0x19;
		}
	}
	for (UINT i = 2; i < data->entityCount; i++) {
		if (strstr(data->names[this->entities[i]->record->kind], "slight.mdb") != NULL) {
			this->entities[i]->mover = 0x1A;
		}
	}
}

// Address: 0x0001E8C0
// Status: matching
// Ends the event: marks it seen, fades the screen, frees what the actors
// and the depth sort allocated and the text display, and deletes the event
// objects.
void CEventPlayer::EndEvent() {
	g_SaveData.SetEventSeen(this->data->eventId);
	FadeStream(0, 0, 1.0f, 0x3C);
	for (UINT i = 0; i < this->data->entityCount; i++) {
		for (UINT j = 0; j < this->entities[i]->record->effects.count; j++) {
			int handle = this->entities[i]->effectHandles[j];
			if (handle > 0) {
				EndEffect(handle);
			}
		}
	}
	for (UINT i = 0; i < this->data->entityCount; i++) {
		if (this->entities[i]->soundHandles != NULL) {
			delete this->entities[i]->soundHandles;
		}
		if (this->entities[i]->effectHandles != NULL) {
			delete this->entities[i]->effectHandles;
		}
	}
	g_lpActMan->setEventNextFrame(FALSE);
	EndWindow(5);
	if (this->order != NULL) {
		delete this->order;
	}
	if (this->depths != NULL) {
		delete this->depths;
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
// The key pointers are taken from this->data->curves[curve] inside the loop
// (VC7 hoists and unrolls it by 9); a keys local loads the curve index first.
// Maps a parameter through a curve of the event data: the value between the
// two keys around it, 0 and 1 stay as they are.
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
// Finds the segment of an actor that covers a frame: kind 1 a follow
// segment, 2 a scene segment (only with useScene), 0 a path segment. Between
// segments it takes the latest one that has ended: the follow or the path
// segment, whichever ended last.
int CEventPlayer::FindSegment(int entity, UINT frame, int useScene, UINT * kind) {
	EventEntityRecord * record = this->entities[entity]->record;
	UINT i;
	for (i = 0; i < record->followCount; i++) {
		if (record->followStart[i] <= frame && frame <= record->followEnd[i]) {
			*kind = 1;
			return i;
		}
	}
	if (useScene != 0) {
		for (i = 0; i < record->sceneCount; i++) {
			if (record->sceneStart[i] <= frame && frame <= record->sceneEnd[i]) {
				*kind = 2;
				return i;
			}
		}
	}
	UINT pathCount = record->pathCount;
	for (i = 0; i < pathCount; i++) {
		if (record->pathStart[i] <= frame && frame <= record->pathEnd[i]) {
			*kind = 0;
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
		*kind = 0;
		clamp = 1;
	} else {
		if (pathIndex < 0) {
			*kind = 1;
			return followIndex;
		}
		if (followEnded >= pathEnded) {
			*kind = 1;
			return followIndex;
		}
		*kind = 0;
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
// Finds the (at most two) motions of an actor that play at a frame.
// The limit of two is part of the loop condition: as an early return in the
// body, VC7 pushes ebx in the prologue instead of on the loop path only.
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
// Samples a scene segment of an actor: plays the scene animation at the
// segment's frame, turned by the segment's angle and placed at its position
// (or at the position of another actor), and keeps the five values the
// animation returns after the position for the camera.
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
	SampleCameraAnim(&in, (CameraAnim *)this->data->sceneAnimations[index],
	             (float)record->sceneFrame[index] + ((float)frame - (float)record->sceneStart[index]) * record->sceneSpeed[index] * 0.5f,
	             &result);
	PopMatrix();
	if ((this->sceneFlags & 2) != 0) {
		out->x = result.position.x;
		out->y = result.position.y;
		out->z = result.position.z;
	} else if (this->SampleActor(entity, frame, out, &pathId, &parentDirection, &value, 0) == 0) {
		*out = record->scenePosition[index];
	}
	this->sceneTarget.x = result.direction.x;
	this->sceneTarget.y = result.direction.y;
	this->sceneTarget.z = result.direction.z;
	this->sceneRoll = result.roll;
	this->sceneFov = result.fov;
}

// Address: 0x0001EFC0
// Status: matching
// Quality: stand-in (volatile, see note)
// The weights have the original slots (after 0x3c, before 0x34). The original loads a weight first in the three
// products of the direction, where VC7 loads a local array first whatever the source order, so these reads go through a
// volatile cast. That is a stand-in that gives the bytes, not a claim about the original wording. The parentheses are
// load-bearing: `((after * point[0].y) + ...)` for y and `(... + (step[0].z * after))` for z give the original term order.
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
// Samples an actor at a frame: the position, the direction it moves in and
// a value of the path. Returns which kind of segment gave it (see
// FindSegment), 0 when none covers the frame.
int CEventPlayer::SampleActor(int entity, UINT frame, D3DVECTOR * position, int * pathId, D3DVECTOR * direction, DWORD * value, int useScene) {
	EventEntityRecord * record = this->entities[entity]->record;
	UINT kind;
	int index = this->FindSegment(entity, frame, useScene, &kind);
	if (index < 0) {
		return 0;
	}
	switch (kind) {
	case 1: {
		int unused;
		this->SampleActor(record->followActor[index], frame, position, &unused, direction, value, 0);
		position->x += record->followOffset[index].x;
		position->y += record->followOffset[index].y;
		position->z += record->followOffset[index].z;
		return 1;
	}
	case 2:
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
// Finds the frame of each motion an actor plays at an event frame (at most two): the index of the motion in the
// event data's list and its frame, doubled speed, looping or held on the last frame. With two motions playing
// together it also sets the weight of the second (the actor's blend) from how their segments overlap. Returns 0
// when the actor plays none.
int CEventPlayer::MotionFrames(int entity, int frame, int * indices, float * frames) {
	EventEntityRecord * record = this->entities[entity]->record;
	void ** table = this->data->motions;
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
			Motion * animation = (Motion *)table[record->motions[index]];
			if (animation == NULL) {
				return 0;
			}
			int ticks = record->motionLength[index] - record->motionStart[index] + frame;
			if (record->motionLoop[index] != 0) {
				if (record->motionStart[index] == record->motionEnd[index]) {
					frames[i] = (float)record->motionLength[index];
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
			int count = ((Motion *)table[record->motions[index]])->frames;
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
// The angle (0x10000 a turn) of an actor's heading in the floor plane, from
// the direction (0, 0, -1).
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
// Loads a motion of the event: from the event file, or from the policeman's file for those the event file marks.
void CEventPlayer::LoadMotion(UINT index) {
	EventFile * file = (EventFile *)FileGet(eFILETYPE_EVENT, this->data->eventId, 0, 0);
	switch (file->fromEnemy[index]) {
	case 1: {
		EventEnemyFile * enemy = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KEIKAN, 0, 0);
		if (enemy != NULL) {
			this->data->motions[index] = enemy->list[file->enemyIndex[index]];
		}
		break;
	}
	default:
		this->data->motions[index] = FileGet(eFILETYPE_EVENT, this->data->eventId, 2, index);
		break;
	}
}

// Address: 0x0001F8B0
// Status: matching
// The switch reads this->data->partSource (the cases read data->...): with
// the same expression VC7 keeps the value in ebx and folds the table index of
// the single-kind cases to constants; the original reloads it in each case.
// Case 0xC is last (its isLoaded = 0 is the shared tail of the failed
// loads); id is read before slot; the file tests are written positive first,
// the second as an else-if (a nested `== NULL` test with break rotates the
// scratch registers of that arm, so the two FileGet(type, id, 1, 0) tails do
// not cross-jump). The final loop reads the source entry through a pointer
// taken before it (the original's hoisted shl/add and its 1.0f/~0x10
// registers).
// Loads the parts of a kind of actor by its part source: the player's own parts (2), parts listed in g_partSources
// (most kinds), a person of the crowd (0xC), or the fifth or second model of the train's file (0x13, 0x15). A kind
// whose file is missing is switched off. Then every part gets its full alpha, and the outline for the kinds that
// have one (all parts but the shadow model).
void CEventPlayer::LoadActorParts(UINT kind) {
	EventData * data = this->data;
	if (data->isLoaded[kind] == 0) {
		return;
	}
	EventPartFile * file;
	switch (this->data->partSource[kind]) {
	case 0:
		data->isLoaded[kind] = 0;
		break;
	case 2: {
		data->partCount[kind] = 0xD;
		UINT id = data->characterIds[kind];
		int slot = data->playerSlot[kind];
		if (slot >= 0) {
			id = g_lpActMan->GetGlobal((eGLOBAL)(slot + eGLOBAL_CHARID_BASE));
		}
		if (FileGet(eFILETYPE_CURRENT_PLAYER, id, 0, 0) != NULL) {
			for (int j = 0; j < data->partCount[kind]; j++) {
				data->parts[kind]->object[j] = (EventResourceObject *)FileGet(eFILETYPE_CURRENT_PLAYER, id, 0, j);
			}
			if (data->hasShadowModel[kind] == 0) {
				break;
			}
			data->shadowModels[kind] = (EventResourceObject *)FileGet(eFILETYPE_CURRENT_PLAYER, id, 1, 0);
		} else if (FileGet(eFILETYPE_PLAYER, id, 0, 0) != NULL) {
			for (int j = 0; j < data->partCount[kind]; j++) {
				data->parts[kind]->object[j] = (EventResourceObject *)FileGet(eFILETYPE_PLAYER, id, 0, j);
			}
			if (data->hasShadowModel[kind] == 0) {
				break;
			}
			data->shadowModels[kind] = (EventResourceObject *)FileGet(eFILETYPE_PLAYER, id, 1, 0);
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
	case 13: case 14: case 15: case 16: case 17: case 0x14: case 0x16: case 0x17: case 0x18: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		data->partCount[kind] = source->count;
		file = (EventPartFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			for (int j = 0; j < source->count; j++) {
				data->parts[kind]->object[j] = file->list[j];
			}
			if (data->hasShadowModel[kind] != 0 && source->shadowPart >= 0) {
				data->shadowModels[kind] = file->list[source->shadowPart];
			}
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case 0x12: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		data->partCount[kind] = source->count;
		file = (EventPartFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			for (int j = 0; j < source->count; j++) {
				data->parts[kind]->object[j] = file->list[j];
			}
			if (data->hasShadowModel[kind] != 0 && source->shadowPart >= 0) {
				data->shadowModels[kind] = file->list[source->shadowPart];
			}
			data->parts[kind]->object[0] = file->list[6];
		} else {
			data->isLoaded[kind] = 0;
		}
		break;
	}
	case 0x13: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		file = (EventPartFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind]->object[0] = file->list[4];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	case 0x15: {
		EventPartSource * source = &g_partSources[data->partSource[kind]];
		file = (EventPartFile *)FileGet(source->type, source->id, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind]->object[0] = file->list[1];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	case 0xC:
		file = (EventPartFile *)FileGet(eFILETYPE_PEOPLE, 0, 0, 0);
		if (file != NULL) {
			data->partCount[kind] = 1;
			data->parts[kind]->object[0] = file->list[kind % file->count];
			break;
		}
		data->isLoaded[kind] = 0;
		break;
	}
	EventPartSource * source = &g_partSources[data->partSource[kind]];
	for (int j = 0; j < data->partCount[kind]; j++) {
		if (data->isLoaded[kind] != 0 && data->parts[kind]->object[j] != NULL) {
			data->parts[kind]->object[j]->alphaOverride = 1.0f;
			data->parts[kind]->object[j]->outlineAlpha = 1.0f;
			if (data->hasOutline[kind] != 0) {
				if (j != source->shadowPart) {
					data->parts[kind]->object[j]->flags &= ~0x10;
					data->parts[kind]->object[j]->flags |= 0x10;
				}
			} else {
				data->parts[kind]->object[j]->flags &= ~0x10;
			}
		}
	}
}

// Address: 0x0001FD10
// Status: matching
// Both locals are loaded before the test because each has two uses; the kind
// read twice gives the shared kind * 4 (shl).
// Gives a kind of actor (from the third on) the fixed texture key of SetDrawStates.
void CEventPlayer::UseFixedTextureKey(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	if (entity > 1 && data->isLoaded[actor->record->kind] != 0) {
		data->textureKeyKind[actor->record->kind] = 2;
	}
}

// Address: 0x0001FD50
// Status: matching
// Makes the two cloth grids of an actor from the 13th and 14th part of its kind and sets them up.
void CEventPlayer::MakeClothGrids(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	actor->firstGrid = new CClothGrid(data->parts[actor->record->kind]->object[12]);
	actor->firstGrid->MakeGrid();
	actor->firstGrid->gravity = 0.0f;
	actor->firstGrid->velocityScale = 0.6f;
	actor->firstGrid->anchorPull = 0.08f;
	actor->firstGrid->windStrength = 0.0f;
	actor->firstGrid->wobbleStrength = 0.0f;
	actor->secondGrid = new CClothGrid(data->parts[actor->record->kind]->object[13]);
	actor->secondGrid->MakeGrid();
	actor->secondGrid->gravity = 0.0f;
	actor->secondGrid->velocityScale = 0.6f;
	actor->secondGrid->anchorPull = 0.04f;
	actor->secondGrid->windStrength = 0.0f;
	actor->secondGrid->wobbleStrength = 0.0f;
}

// Address: 0x0001FE80
// Status: matching
// The blink of an actor: started at 5 frames on one frame in 120 (random), counted down to 0 otherwise.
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
// Steps the glow of the robo (the 20th motion of its file) of an actor from the third on by half a frame.
void CEventPlayer::AdvanceRoboGlow(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame((Motion *)file->list[19], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FF30
// Status: matching
// As AdvanceRoboGlow, with the second motion of the barricade's file.
void CEventPlayer::AdvanceBarricadeEffect(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_BARRICADE, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame((Motion *)file->list[1], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FF90
// Status: matching
// As AdvanceRoboGlow, with the third motion of the searchlight's file.
void CEventPlayer::AdvanceSearchLightGlow(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SEARCHLIGHT, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame((Motion *)file->list[2], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x0001FFF0
// Status: matching
// Steps the two cloth grids of an actor in the pose of its motion, with a sphere at each of two parts of the body in
// the second, and advances the four motions of the last stage's file into lastStageFrames.
void CEventPlayer::StepClothGrids(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	EventEnemyFile * file = NULL;
	file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	if (data->isLoaded[actor->record->kind] != 0) {
		CModel * model = data->parts[actor->record->kind]->object[2];
		if (actor->motion != -1) {
			D3DVECTOR4 point;
			PushMatrix();
			TranslateCoord(&actor->position.x);
			RotateY(actor->heading + actor->turn);
			if (this->data->pathTilts[actor->pathId] != 0) {
				RotateX(actor->pitch);
			}
			RotateZ(actor->roll);
			model->Animate((Motion *)data->motions[actor->motion], actor->motionFrame);
			model->LoadMeshMatrix(10);
			actor->firstGrid->StepNodes();
			model->LoadMeshMatrix(1);
			TransformVertex(&point.x, g_clothSphereOffset1);
			point.w = 3.1603f;
			actor->secondGrid->AddSphere(&point);
			model->LoadMeshMatrix(2);
			TransformVertex(&point.x, g_clothSphereOffset2);
			point.w = 3.4805f;
			actor->secondGrid->AddSphere(&point);
			model->LoadMeshMatrix(9);
			actor->secondGrid->StepNodes();
			PopMatrix();
		}
		if (file != NULL) {
			for (UINT i = 0; i < 4; i++) {
				AdvanceMotionFrame((Motion *)file->list[i], &this->lastStageFrames[i], 0.5f, 0);
			}
		}
	}
}

// Address: 0x00020160
// Status: matching
// As AdvanceRoboGlow, with the fifth motion of the patrol car's file.
void CEventPlayer::AdvancePatcarLight(UINT entity) {
	EventEntity * actor = this->entities[entity];
	if (entity > 1 && this->data->isLoaded[actor->record->kind] != 0) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_PATCAR, 0, 0);
		if (file != NULL) {
			AdvanceMotionFrame((Motion *)file->list[4], &actor->effectFrame, 0.5f, 0);
		}
	}
}

// Address: 0x000201C0
// Status: matching
// Draws the shadow model of the effect file turned to the light (the heading from its x and z), darkening what is
// under it.
void CEventPlayer::DrawShadow() {
	EventPartFile * file = (EventPartFile *)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0);
	LightSettings * source = g_lightStack.currentPart;
	if (file == NULL) {
		return;
	}
	EventResourceObject * object = file->list[0];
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
	g_pMGameGLInterface->SetBlendFunc(0x306, 0);
	object->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
	PopMatrix();
}

// Address: 0x000202A0
// Status: matching
// In the actor's draw phase draws the first part of its kind, by the motion when there is one, and three more parts
// at it.
void CEventPlayer::DrawPlayerParts(int entity, int phase, Motion * animation, float unused) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[1]->DrawAt(object);
		data->parts[kind]->object[5]->DrawAt(object);
		data->parts[kind]->object[9]->DrawAt(object);
	}
}

// Address: 0x00020330
// Status: matching
// As DrawPlayerParts for the first part only, then DrawShadow.
void CEventPlayer::DrawWithShadow(int entity, int phase, Motion * animation, float unused) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		EventResourceObject * object = this->data->parts[actor->record->kind]->object[0];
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
// As DrawWithShadow, with the outline and at full alpha.
void CEventPlayer::DrawNoiseTank(int entity, int phase, Motion * animation, float unused) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		EventResourceObject * object = this->data->parts[actor->record->kind]->object[0];
		object->flags |= 0x10;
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
// In the actor's draw phase draws the first part, by the motion when there is one, the part its first look value picks
// at it (negative values count as 0), and the shadow.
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
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[look[0] + 6]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x000204D0
// Status: matching
// As DrawArmKaijin with the part of the first set (object 1 on) and without the shadow.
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
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, actor->motionFrame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[look[0] + 1]->DrawAt(object);
	}
}

// Address: 0x00020570
// Status: matching
// As DrawArmKaijin at the frame given, with a part of each of the three sets of the kind (the first set takes object 3
// or 4 when its look value is 3, by the blink of the actor).
void CEventPlayer::DrawHayashi(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		int look[3];
		int i = 0;  // the counter outside the for clause is needed for code generation
		for (; i <= 2; i++) {
			look[i] = actor->look.value[i];
			if (look[i] < 0) {
				look[i] = 0;
			}
		}
		if (look[0] == 3) {
			// The index in a local fixes the order of the part load and the index arithmetic.
			int partIndex = (actor->blinkFrames <= 0) + 3;
			data->parts[kind]->object[partIndex]->DrawAt(object);
		} else {
			data->parts[kind]->object[look[0] + 1]->DrawAt(object);
		}
		data->parts[kind]->object[look[1] + 5]->DrawAt(object);
		data->parts[kind]->object[look[2] + 9]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x00020670
// Status: matching
// Draws the first part in phase 8, by the motion when there is one, and the shadow model in phases 15 and 16.
void CEventPlayer::DrawTank(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	UINT kind = this->entities[entity]->record->kind;
	EventResourceObject * object = data->parts[kind]->object[0];
	switch ((UINT)phase) {
	case 8:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		break;
	case 15:
	case 16:
		if (data->hasShadowModel[kind] != 0) {
			EventResourceObject * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020700
// Status: matching
// Draws the second part in the actor's draw phase.
void CEventPlayer::DrawSecondPart(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		EventResourceObject * object = this->data->parts[actor->record->kind]->object[1];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
}

// Address: 0x00020760
// Status: matching
// Draws the robo by phase (needs its file): 8 the body, whose four tag values are set to 2 or 0 by the kind; 13 the
// third part and the glow (the fifth) with additive blending; 15 and 16 the shadow model.
void CEventPlayer::DrawRobo(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
	if (file == NULL) {
		return;
	}
	UINT kind = actor->record->kind;
	EventResourceObject * object = data->parts[kind]->object[0];
	switch (phase) {
	case 8:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		object->SetShaderConstants();
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->shaderValues[i] = 2.0f;
			} else {
				object->shaderValues[i] = 0.0f;
			}
		}
		break;
	case 13:
		object->SetShaderConstants();
		g_pMGameGLInterface->SetBlendFunc(0x302, 1);
		data->parts[kind]->object[2]->DrawAt(object);
		g_pMGameGLInterface->SetCullMode(0);
		object->Animate(animation, frame);
		LoadMatrix(object->matrices->m);
		data->parts[kind]->object[4]->Draw((Motion *)file->list[19], actor->effectFrame);
		g_pMGameGLInterface->SetCullMode(1);
		g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		break;
	case 15:
	case 16:
		if (data->hasShadowModel[kind] != 0) {
			EventResourceObject * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->DrawAt(object);
			}
		}
		break;
	}
}

// Address: 0x00020900
// Status: matching
// In the actor's draw phase sets the four tag values of the first part to 2 and draws it, then once more at itself.
void CEventPlayer::DrawRoboWreck(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		EventResourceObject * object = data->parts[kind]->object[0];
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->shaderValues[i] = 2.0f;
			} else {
				object->shaderValues[i] = 2.0f;
			}
		}
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		object->SetShaderConstants();
		data->parts[kind]->object[0]->DrawAt(object);
	}
}

// Address: 0x000209B0
// Status: matching
// Draws the first part in the actor's draw phase.
void CEventPlayer::DrawFirstPart(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		EventResourceObject * object = this->data->parts[actor->record->kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
}

// Address: 0x00020A10
// Status: matching
// In the actor's draw phase sets the four tag values of the first part to 2 and draws it.
void CEventPlayer::DrawTrainWreck(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		EventResourceObject * object = data->parts[kind]->object[0];
		for (int i = 0; i < 4; i++) {
			if (data->isLayered[kind] != 0) {
				object->shaderValues[i] = 2.0f;
			} else {
				object->shaderValues[i] = 2.0f;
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
// The shader value is set in a loop of one, the four-value loop of DrawRoboWreck
// cut down: its counter is the one the animation loop reuses, which keeps the
// store ahead of the vtable load of SetAnimation and gives the [eax + esi]
// order of the list[i] load.
// Phase 8 draws the third part with three more at it, the two cloth grids of the actor and, when its file is loaded,
// the four models of the last stage by lastStageFrames; phases 15 and 16 draw the shadow model.
void CEventPlayer::DrawTaggedAkumu(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	UINT kind = actor->record->kind;
	switch ((UINT)phase) {
	case 8: {
		EventResourceObject * object = data->parts[kind]->object[2];
		for (int i = 0; i < 1; i++) {
			object->shaderValues[i] = 2.0f;
		}
		object->stage23Key = 0x102;
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[5]->DrawAt(object);
		data->parts[kind]->object[8]->DrawAt(object);
		data->parts[kind]->object[9]->DrawAt(object);
		PopMatrix();
		actor->firstGrid->DrawModel();
		actor->secondGrid->DrawModel();
		PushMatrix();
		if (file != NULL) {
			PushMatrix();
			LoadMatrix(this->matrix);
			TranslateCoord(g_lastStagePosition);
			for (int i = 0; i < 4; i++) {
				file->objects[i]->Draw((Motion *)file->list[i], this->lastStageFrames[i]);
			}
			PopMatrix();
		}
		break;
	}
	case 15:
	case 16:
		if (data->hasShadowModel[kind] != 0) {
			EventResourceObject * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020C00
// Status: matching
// As DrawTaggedAkumu with the first part, and nothing without the last stage's file.
void CEventPlayer::DrawAkumu(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	if (file == NULL) {
		return;
	}
	UINT kind = actor->record->kind;
	switch ((UINT)phase) {
	case 8: {
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[5]->DrawAt(object);
		data->parts[kind]->object[8]->DrawAt(object);
		data->parts[kind]->object[9]->DrawAt(object);
		PopMatrix();
		actor->firstGrid->DrawModel();
		actor->secondGrid->DrawModel();
		PushMatrix();
		g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		PushMatrix();
		LoadMatrix(this->matrix);
		TranslateCoord(g_lastStagePosition);
		for (int i = 0; i < 4; i++) {
			file->objects[i]->Draw((Motion *)file->list[i], this->lastStageFrames[i]);
		}
		PopMatrix();
		break;
	}
	case 15:
	case 16:
		if (data->hasShadowModel[kind] != 0) {
			EventResourceObject * extra = data->shadowModels[kind];
			if (extra != NULL) {
				extra->Draw(0, 0);
			}
		}
		break;
	}
}

// Address: 0x00020D70
// Status: matching
// Draws the patrol car without outline by phase: 8 the body; 13 its light with additive blending; 15 and 16 the second
// part, the shadow model, 6 higher.
void CEventPlayer::DrawPatcar(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	UINT kind = actor->record->kind;
	EventResourceObject * object = data->parts[kind]->object[0];
	object->flags &= ~0x10;
	switch (phase) {
	case 8:
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		break;
	case 13: {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_PATCAR, 0, 0);
		if (file != NULL) {
			EventResourceObject * effect = file->objects[2];
			g_pMGameGLInterface->SetCullMode(0);
			g_pMGameGLInterface->SetBlendFunc(0x302, 1);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw((Motion *)file->list[4], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(1);
			g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		}
		break;
	}
	case 15:
	case 16: {
		float offset[3] = { 0.0f, 6.0f, 0.0f };
		TranslateCoord(offset);
		data->parts[kind]->object[1]->flags &= ~0x10;
		EventResourceObject * second = data->parts[kind]->object[1];
		if (data->hasShadowModel[kind] != 0) {
			second->Draw(0, 0);
		}
		break;
	}
	}
}

// Address: 0x00020F10
// Status: matching
// Draws the first part in the actor's draw phase; in phase 13 also the effect of the barricade's file (its fourth
// model) with additive blending.
void CEventPlayer::DrawGosousha(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	EventResourceObject * object = data->parts[actor->record->kind]->object[0];
	if (actor->drawPhase == phase) {
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
	if (phase == 13) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_BARRICADE, 0, 0);
		if (file != NULL) {
			EventResourceObject * effect = file->objects[3];
			g_pMGameGLInterface->SetCullMode(0);
			g_pMGameGLInterface->SetBlendFunc(0x302, 1);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw((Motion *)file->list[1], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(1);
			g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		}
	}
}

// Address: 0x00021010
// Status: matching
// As DrawGosousha with the searchlight's file (its fifth model, the third motion).
void CEventPlayer::DrawSearchLight(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	EventResourceObject * object = data->parts[actor->record->kind]->object[0];
	if (actor->drawPhase == phase) {
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
	}
	if (phase == 13) {
		EventEnemyFile * file = (EventEnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SEARCHLIGHT, 0, 0);
		if (file != NULL) {
			EventResourceObject * effect = file->objects[4];
			g_pMGameGLInterface->SetCullMode(0);
			g_pMGameGLInterface->SetBlendFunc(0x302, 1);
			object->Animate(animation, frame);
			LoadMatrix(object->matrices->m);
			effect->Draw((Motion *)file->list[2], actor->effectFrame);
			g_pMGameGLInterface->SetCullMode(1);
			g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		}
	}
}

// Address: 0x00021110
// Status: matching
// As DrawWithShadow at the frame given.
void CEventPlayer::DrawWithShadowAtFrame(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		EventResourceObject * object = this->data->parts[actor->record->kind]->object[0];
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
// In the actor's draw phase draws the first part at the frame given, the second at it, and the shadow.
void CEventPlayer::DrawZako(int entity, int phase, Motion * animation, float frame) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		EventResourceObject * object = data->parts[kind]->object[0];
		if (animation != 0) {
			object->Draw(animation, frame);
		} else {
			object->Draw(0, 0);
		}
		data->parts[kind]->object[1]->DrawAt(object);
		this->DrawShadow();
	}
}

// Address: 0x00021200
// Status: matching
// The second start/attach block is written in both arms of the weight test
// (VC7 merges the copies); written once after it, the second SetAnimation(0, 0)
// pushes both zeros before mov ecx, esi.
// In the actor's draw phase draws the first part, by the motion when there is one, and the others at it, twice over;
// for the layered kinds the first tag value is set to 1 and the third to 0 in between. Draw mode 4 draws
// only the shadow model.
void CEventPlayer::DrawAllParts(int entity, int phase, Motion * animation, float frame) {
	EventData * data = this->data;
	EventEntity * actor = this->entities[entity];
	if (actor->drawPhase == phase) {
		UINT kind = actor->record->kind;
		if (data->drawMode[kind] == 4) {
			EventResourceObject * extra = data->shadowModels[kind];
			extra->Draw(0, 0);
			return;
		}
		for (int i = 0; i < data->partCount[kind]; i++) {
			EventResourceObject * part = data->parts[kind]->object[i];
			if (part != NULL) {
				if (i == 0) {
					if (animation != 0) {
						part->Draw(animation, actor->motionFrame);
					} else {
						part->Draw(0, 0);
					}
				} else {
					part->DrawAt(data->parts[kind]->object[0]);
				}
				if (data->isLayered[kind] != 0) {
					part->shaderValues[2] = 0.0f;
					part->shaderValues[0] = 1.0f;
					if (i == 0) {
						if (animation != 0) {
							part->Draw(animation, actor->motionFrame);
						} else {
							part->Draw(0, 0);
						}
					} else {
						part->DrawAt(data->parts[kind]->object[0]);
					}
				} else {
					if (i == 0) {
						if (animation != 0) {
							part->Draw(animation, actor->motionFrame);
						} else {
							part->Draw(0, 0);
						}
					} else {
						part->DrawAt(data->parts[kind]->object[0]);
					}
				}
			}
		}
	}
}

// Address: 0x00021320
// Status: matching
// Draws one actor in a phase: turns alpha blending on, picks the motion of the actor (when its record has any) and
// runs the draw mover of the actor (g_drawMovers) for the kinds that are loaded. Phases 8 and 13 draw with a blend
// of their own (additive for draw mode 3).
void CEventPlayer::DrawActor(int entity, int phase) {
	EventEntity * actor = this->entities[entity];
	EventData * data = this->data;
	Motion * animation = NULL;
	if (g_alphaBlendEnabled != 1) {
		g_alphaBlendEnabled = 1;
		g_pMGameGLInterface->setAlphaBlendEnabled(1);
	}
	if (this->entities[entity]->record->motionCount != 0 && actor->motion != -1) {
		animation = (Motion *)data->motions[actor->motion];
	}
	UINT kind = actor->record->kind;
	if (data->isLoaded[kind] != 0) {
		if (phase == 8 || phase == 0xD) {
			if (data->drawMode[kind] == 3) {
				g_pMGameGLInterface->SetBlendFunc(0x302, 1);
			} else {
				g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
			}
		}
		(this->*g_drawMovers[actor->mover])(entity, phase, animation, actor->motionFrame);
		if (phase == 8 || phase == 0xD) {
			g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
		}
	}
}

// Address: 0x00021420
// Status: matching
// Draws an actor in a phase, in its own matrix (the position and the three turns), unless its kind takes the player's
// parts and its record has a player model, which draws itself.
void CEventPlayer::DrawPlacedActor(int index, unsigned phase) {
	EventEntity * actor = this->entities[index];
	if (actor->record->hasPlayerModel == 0 || this->data->partSource[actor->record->kind] != 2) {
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
// The curve lookups are written as in StepActors (see there); the next
// key's value is the result when the two keys share a frame. The position of
// the second actor is passed by two calls in an if/else (VC7 shares their
// tail; a ternary argument does not).
// Places the camera of the event (CEventCamera) for this frame: it looks from
// the position of the first actor to the position of the second (a scene
// segment of the first actor may give both, with its own roll and field of
// view), rolled and zoomed by the two curves of the camera record. A curve
// holds the value of the key before the frame, or eases to the next key when
// the next key is marked so.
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
	if (kind == 2 && (this->sceneFlags & 4) != 0) {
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
			float value[2];   // the values of the keys around the frame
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
	if (kind == 2 && (this->sceneFlags & 8) != 0) {
		camera->SetTo(&this->sceneTarget);
	} else {
		if (this->SampleActor(1, this->frame, &position, &pathId, &direction, &value, 0) != 0) {
			camera->SetTo(&position);
		} else {
			camera->SetTo(&none);
		}
	}
	if (kind == 2 && (this->sceneFlags & 1) != 0) {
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
		float value[2];   // the values of the keys around the frame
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
// The two tests of the first exit are separate ifs: VC7 then emits that
// return 1 inline before it saves ebp (one combined test shares a single
// return 1 at the end). The text buffer (0x100, the frame) is declared at
// function scope, which keeps the load of the language table below the
// inline strcpy; the count of the next line is read through data, its wait
// through this->data, as the original loads them.
// Steps the subtitles; returns 1 when there are none left (or none in the
// language) and the caller can go on, 0 while a line is showing. A line is
// shown once the one before it has ended (GetWindowState gives the state of the
// text box: 0 free, 1 or 3 showing). States 1 and 3 count the frames of each
// page down and turn the page; state 3 (the last page of a line) also
// sets the wait before the next line. A new line is shown with its style,
// and for events that ask for it a second box (style 5) repeats it with the
// text of the language table between $n and $r$e$r.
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
	if (this->textBox == 4 && data->secondBoxFlags[data->language][line] != 0) {
		this->textBox = 5;
	}
	int status = GetWindowState(this->textBox);
	switch (status) {
	case 1:
	case 3:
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
			if (status == 3) {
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
	case 0: {
		this->line++;
		line = this->line;
		if (line >= (int)data->lineCounts[data->language]) {
			return 1;
		}
		this->page = 0;
		this->textBox = g_subtitleBoxes[data->lineStyles[data->language][line]];
		if (this->textBox == 4 && data->secondBoxFlags[data->language][line] != 0) {
			this->textBox = 5;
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
		ShowTextMessage(5, id, 0, buffer, 0);
		return 0;
	}
	}
	return 0;
}

// Address: 0x00021B20
// Status: matching
// The point is declared at function scope: VC7 then keeps the load of the
// cue position below its memset, as the original does (a block-scope array
// lets it hoist the load above the zeroing).
// Runs the sound cues of an actor on this frame: starts a sound on its start
// frame (the event id plus 100 for sound 0x39), stops it on its stop frame,
// and moves it to the position of its cue (in world space for the first two
// actors, otherwise through the matrix of the actor).
void CEventPlayer::RunSoundCues(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventEntityRecord * record = actor->record;
	EventCues * cues = &record->cues;
	float point[3];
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
				CModel * model = this->data->parts[actor->record->kind]->object[0];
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
						model->Animate((Motion *)this->data->motions[actor->motion], actor->motionFrame);
					}
					model->LoadMeshMatrix(cues->part[i]);
				}
				memset(point, 0, sizeof(point));
				TranslateCoord(&cues->position[i].x);
				TransformVertex(point, NULL);
				SetSoundPosition3D(actor->soundHandles[i], (D3DVECTOR *)point);
				PopMatrix();
			}
		} else {
			SetSoundPosition3D(actor->soundHandles[i], &cues->position[i]);
		}
	}
}

// Address: 0x00021D00
// Status: matching
// Called every frame: when a voice of the list starts on this frame, starts the stream loaded for it, changes the slot
// and loads the next voice, if it begins before the end of the event.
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
// The look values are handled by loops over the three slots: the clamp loop (`<= 2`, not unrolled) and the table
// loop (`< 3`, unrolled; VC7 keeps look.value[0] and [1] in ecx/edx, refreshes them after the clamp store and
// leaves [2] in memory). The model values are one zeroed array (memset gives xor eax, eax; mov edi, eax; mov edx, eax).
// Looks of an actor (the three values of look): applies the changes
// that start on this frame; for the kinds of the player's parts it then hands the
// values to the player as indices of the tables (the first is the
// eyes, which close while the countdown of the actor runs) and as model
// values of the event data.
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
	if (this->data->partSource[actor->record->kind] != 2) {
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
	struct PlayerModel * values[3];
	memset(values, 0, sizeof(values));
	if (actor->look.value[0] >= 4) {
		values[0] = this->data->firstLookModels[actor->look.value[0] - 4];
	}
	if (actor->look.value[1] >= 4) {
		values[1] = this->data->secondLookModels[actor->look.value[1] - 4];
	}
	if (actor->look.value[2] >= 4) {
		values[2] = this->data->thirdLookModels[actor->look.value[2] - 4];
	}
	actor->player->SetReplacementModels(values[0], values[1], values[2]);
}

// Address: 0x00021F30
// Status: matching
// Both calls are written out in each branch: VC7 merges the identical
// StartColourFade tails itself (one call after the if/else puts the colour in
// another register and moves the reload of this).
// Called every frame: starts the screen fades of the list that begin on this
// frame, from opaque to clear or the other way (black or white), over their
// duration.
void CEventPlayer::StartScreenFades() {
	EventFades * fades = &this->data->fades;
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	for (UINT i = 0; i < fades->count; i++) {
		if (this->frame == fades->frames[i]) {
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
// The point is declared at function scope, as in RunSoundCues, so that its
// zeroing comes before the load of the cue position.
// Runs the effect cues of an actor on this frame (the same as RunSoundCues,
// for the effects of the event data): makes the effect on its start frame,
// stops it on its stop frame, and places it with a position and a direction
// (as they are for the first two actors, otherwise through the matrix of
// the actor).
void CEventPlayer::RunEffectCues(UINT entity) {
	EventEntity * actor = this->entities[entity];
	EventEntityRecord * record = actor->record;
	EventEffects * effects = &record->effects;
	float point[3];
	for (UINT i = 0; i < effects->count; i++) {
		if (effects->start[i] == this->frame) {
			actor->effectHandles[i] = MakeEventEffect((ParticleParams *)this->data->effectFiles[effects->kind[i]].file, 0, 0);
		}
		if (effects->stop[i] == this->frame) {
			StopEffectEmission(actor->effectHandles[i]);
		}
		if (entity >= 2) {
			CModel * model = this->data->parts[actor->record->kind]->object[0];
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
						model->Animate((Motion *)this->data->motions[actor->motion], actor->motionFrame);
					}
					model->LoadMeshMatrix(effects->part[i]);
				}
				memset(point, 0, sizeof(point));
				TranslateCoord(&effects->position[i].x);
				TransformVertex(point, NULL);
				SetEffectPosition(actor->effectHandles[i], (D3DVECTOR *)point);
				TransformNormal(point, &effects->direction[i].x);
				SetEffectDirection(actor->effectHandles[i], (D3DVECTOR *)point);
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
// `next` is left uninitialized for a mode other than 0-3 (an original defect: VC7 then reads the dead slot of the first parameter, the
// original's `mov edi, [esp+0x14]`), and the mode tests read actor->pathValue itself (a mode local lets VC7 thread the tests
// into an else-if chain; the original tests all four). The counters test `<= 0` (test/jg) and case 2 calls in an if/else
// with the zero test first. The tests of cases 10 and 0xB are one inlined helper: its compare and store of 4 are the two uses
// that keep 4 in ebp, and case 0xB's PlayAnimation(0x7F) becomes `push 0x7F; jmp` into case 0xE's copy. Written out in both
// cases with a return in each test, that tail stays apart; as else-if chains the function matches, but the helper's copy
// leaves the object and the fold of the image moves. The tests of cases 7 and 6 are written out: a helper for them breaks
// case 6's merge.
// Steps the state of an actor that plays a player model: the state is set from
// the mode of the actor (pathValue) the first time, then each state starts a
// player animation (PlayAnimation) and waits for it (IsAnimationDone) before it
// goes to the next. Cases 7, 6 and 11 end in the same tests, which the
// original shares between them.
void CEventPlayer::StepModelState(UINT entityIndex) {
	EventEntity * actor = this->entities[entityIndex];
	int next;
	if (actor->pathValue == 0) {
		next = 1;
	}
	if (actor->pathValue == 1) {
		next = 4;
	}
	if (actor->pathValue == 3) {
		next = 0xD;
	}
	if (actor->pathValue == 2) {
		next = 1;
		if (actor->speed != 0.0f) {
			next = 9;
		}
	}
	if (actor->modelState == -1) {
		actor->modelState = next;
	}
	switch (actor->modelState) {
	case 0:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = 1;
			return;
		}
		break;
	case 1:
		actor->player->PlayAnimation(6);
		actor->modelState = 2;
		return;
	case 2:
		if (actor->speed == 0.0f) {
			actor->player->PlayAnimation(0);
		} else {
			actor->player->PlayAnimation(6);
		}
		if (next == 4) {
			actor->modelState = 4;
			return;
		}
		if (next == 0xD) {
			actor->modelState = 0xD;
			return;
		}
		if (next == 9) {
			actor->modelState = 9;
			return;
		}
		return;
	case 3:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = 4;
			return;
		}
		break;
	case 4:
		actor->player->PlayAnimation(0x6A);
		actor->modelState = 5;
		return;
	case 5:
		if (actor->prevPosition.y > actor->position.y) {
			actor->modelState = 6;
			actor->stateFrames = 10;
			return;
		}
	case 7:
		if (next == 1) {
			actor->player->PlayAnimation(0x6C);
			actor->modelState = 0;
			return;
		}
		if (next == 9) {
			actor->modelState = 9;
			return;
		}
		if (next == 0xD) {
			actor->modelState = 0xD;
		}
		break;
	case 6:
		if (--actor->stateFrames <= 0) {
			actor->player->PlayAnimation(0x6B);
			actor->modelState = 7;
			actor->stateFrames = 0x3C;
			return;
		}
		if (next == 1) {
			actor->player->PlayAnimation(0x6C);
			actor->modelState = 0;
			return;
		}
		if (next == 9) {
			actor->modelState = 9;
			return;
		}
		if (next == 0xD) {
			actor->modelState = 0xD;
		}
		break;
	case 0xC:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = 0xD;
			return;
		}
		break;
	case 0xD:
		actor->player->PlayAnimation(0x18);
		actor->modelState = 0xE;
		return;
	case 0xE:
		if (next == 1) {
			actor->player->PlayAnimation(0x1F);
			actor->modelState = 0;
			return;
		}
		if (next == 4) {
			actor->player->PlayAnimation(0x1D);
			actor->modelState = 3;
			return;
		}
		if (next == 9) {
			actor->player->PlayAnimation(0x1F);
			actor->modelState = 8;
			return;
		}
		return;
	case 8:
		if (actor->player->IsAnimationDone() == 0) {
			actor->modelState = 9;
			return;
		}
		break;
	case 9:
		actor->player->PlayAnimation(0x7E);
		actor->modelState = 10;
		actor->stateFrames = 0xB4;
		return;
	case 10:
		if (--actor->stateFrames <= 0) {
			actor->player->PlayAnimation(0x80);
			actor->modelState = 0xB;
			return;
		}
		stepEnd7F(actor, next);
		break;
	case 0xB:
		stepEnd7F(actor, next);
		break;
	}
}

// Address: 0x00022530
// Status: matching
// Steps an actor that plays a player model: places the model (PlacePlayerAt)
// by the position and the angles of the actor, then plays the player
// animation, blended from two motions when the actor has two, or the voice
// lines of the player model by their frames.
// Original defect: when neither player file exists, `file` is never set (the
// original reads its stack slot, which holds the argument).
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
				actor->player->SetPose((Motion *)this->data->motions[actor->motion], 0.0f, actor->motionFrame);
				return;
			}
			CModel * file;
			if (FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, 0, 0) != NULL) {
				file = (CModel *)FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, 0, 0);
			} else if (FileGet(eFILETYPE_PLAYER, actor->characterId, 0, 0) != NULL) {
				file = (CModel *)FileGet(eFILETYPE_PLAYER, actor->characterId, 0, 0);
			}
			if (file != NULL) {
				PoseTreeBlend(file->meshes, actor->blendedPose, 0,
					(Motion *)this->data->motions[actor->secondMotion], actor->secondMotionFrame,
					(Motion *)this->data->motions[actor->motion], actor->motionFrame, 1.0f - actor->blend);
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
// Sets, for every part of every kind of the event, the draw state by textureKeyKind (0 and 1 take the texture stage key
// of that kind, 2 a fixed key) and the value GetLightValue gives for the camera position (the light of the region the
// camera is in).
void CEventPlayer::SetDrawStates() {
	EventData * data = this->data;
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	if (data != NULL) {
		D3DVECTOR * position = (D3DVECTOR *)camera->cameraPosition;
		int handle = g_stageRegions.FindRegion(position, this->regionHandle);
		this->regionHandle = handle;
		float light = g_stageRegions.GetLightValue(position, handle);
		for (UINT i = 0; i < data->kindCount; i++) {
			for (UINT j = 0; j < (UINT)data->partCount[i]; j++) {
				EventResourceObject * part = data->parts[i]->object[j];
				if (part != NULL) {
					switch (data->textureKeyKind[i]) {
					case 0:
						part->stage1Key = TextureKeyForKind(0);
						break;
					case 1:
						part->stage1Key = TextureKeyForKind(1);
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
// Quicksort of the depths (and with them the order of the actors) from first
// to last: mode 0 sorts ascending, any other mode descending. VC7 turns the
// second recursive call into a jump back to the top (tail recursion). The
// walks index this->depths and the first depth is read before the mode test
// (the original shares that compare between the two modes); a walking pointer
// or a local copy of this->depths swaps edx and edi throughout.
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
// Ends the event's hold on the game: puts the camera back to the player
// (fades it in), resumes the audio, clears the six text lines and frees the
// actors with what each made (the animation buffer, the player model and the
// two cloth grids), then the event file if it was loaded for this event.
CEventPlayer::~CEventPlayer() {
	CEventCamera * camera = (CEventCamera *)g_lpActMan->GetAction(eACTID_EVENTCAMERA);
	if (camera != NULL) {
		camera->SetColour(0);
		camera->StartColourFade(0, 1.0f);
	}
	StopVoiceLines();
	pauseMusicVoiceStreams(0);
	PauseVoiceLine(0);
	EndWindow(0);
	EndWindow(1);
	EndWindow(2);
	EndWindow(3);
	EndWindow(4);
	EndWindow(5);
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
		delete this->entities;
	}
	if (g_ownsEventFile != 0) {
		FileFree(eFILETYPE_EVENT, this->data->eventId);
	}
}

// Address: 0x00022AF0
// Status: matching
// The curve lookups convert in each arm of an if/else-if chain (the
// original's separate `fld before; jmp` copies are VC7's merged tails of
// those conversions; a result variable joined before one conversion keeps
// one copy, or keeps `before` on the FPU), and the two key values are one
// array per lookup: its own 8-byte slot, not shared with the other lookup.
// The interpolation is a ternary inside the conversion (an if/else with two
// conversions puts the loop index in ebx for the rest of the body), and
// `direction` is declared at the top of the loop body (in its block, VC7
// schedules the copy of x after the other two).
// Steps the actors from the third on to the current frame: keeps the last
// position, takes the new position, direction and path from the path
// animation, the turn and the roll from their key curves (degrees to 16 bit
// angles), the pitch from the direction for the kinds that tilt, and the
// motions that play.
void CEventPlayer::StepActors() {
	for (UINT i = 2; i < this->data->entityCount; i++) {
		D3DVECTOR direction;
		EventEntity * actor = this->entities[i];
		actor->prevPosition = actor->position;
		this->SampleActor(i, this->frame, &actor->position, &actor->pathId, &actor->direction, (DWORD *)&actor->pathValue, 0);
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
			float value[2];   // the values of the keys around the frame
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
			float value[2];   // the values of the keys around the frame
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
// The random start reads actor->record at each use (a record local kept the
// register of the animation index for the record); the file id of a player is
// stored in each arm of its test, not through an id local.
// Loads the event data (the event file of the event id), makes the actors
// from its records, gives the actors from the third on the file of their
// player (from the global of the player slot, or the id of the event), makes
// their player models, loads the motions, and starts the animations of the
// actors that start on a random frame. The parameter is not used.
void CEventPlayer::LoadEventData(void * unused) {
	int angles[3] = { 0, 0, 0 };
	D3DVECTOR position = { 0.0f, 0.0f, 0.0f };
	EventData * data = (EventData *)FileGet(eFILETYPE_EVENT, this->eventId, 0, 0);
	this->data = data;
	this->entities = (EventEntity **)operator new(data->entityCount * sizeof(EventEntity *));
	for (UINT i = 0; i < this->data->entityCount; i++) {
		this->entities[i] = new EventEntity(&this->data->records[i]);
	}
	for (UINT i = 2; i < this->data->entityCount; i++) {
		EventEntity * actor = this->entities[i];
		actor->characterId = -1;
		UINT kind = actor->record->kind;
		if (this->data->partSource[kind] == 2) {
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
		if (this->data->partSource[record->kind] == 2 && record->hasPlayerModel != 0) {
			if (actor->characterId == -1) {
				this->data->isLoaded[record->kind] = 0;
			} else if (FileGet(eFILETYPE_CURRENT_PLAYER, actor->characterId, 0, 0) != NULL) {
				actor->player = new CPlayerStandIn(actor->characterId, &position, angles, 0);
				actor->player->PlayAnimation(0);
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
				actor->record->motionLength[j] = (UINT)(g_fRng.get() * (float)((Motion *)this->data->motions[actor->record->motions[j]])->frames);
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
// Collects the actors from the third on with their depths (the z of their
// position in view space) and sorts them (SortDepths: first, mode, last).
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
	case 2:
		switch (phase) {
		case 7:
		case 0xC:
			this->SortActors();
			this->SetDrawStates();
			this->m_fZ = -10.0f;
			return;
		case 8:
		case 0xD:
			for (int i = 0; i < this->visibleCount; i++) {
				this->DrawPlacedActor(this->order[i], phase);
			}
			break;
		case 0xF:
		case 0x10:
			this->SortActors();
			for (int i = 0; i < this->visibleCount; i++) {
				this->DrawPlacedActor(this->order[i], phase);
			}
			break;
		}
		break;
	}
}

extern const int g_subtitleBoxes[5];
// Address: 0x001C4B90
const int g_subtitleBoxes[5] = { 0, 1, 2, 3, 4 };

// Address: 0x001EBAE0
D3DRECT g_eventFullScreenRect = { 0, 0, 640, 480 };

// Address: 0x001EBAF0
EventPartSource g_partSources[25] = {
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ (eFILETYPE)-1, 0, 0xffffffff, -1 },
	{ (eFILETYPE)5, 0xd, 1, -1 },
	{ (eFILETYPE)5, 2, 0, -1 },
	{ (eFILETYPE)5, 0xa, 0xb, -1 },
	{ (eFILETYPE)5, 5, 0xa, -1 },
	{ (eFILETYPE)5, 3, 4, -1 },
	{ (eFILETYPE)5, 5, 5, -1 },
	{ (eFILETYPE)5, 2, 3, -1 },
	{ (eFILETYPE)5, 2, 0xf, -1 },
	{ (eFILETYPE)5, 2, 0xf, -1 },
	{ (eFILETYPE)0xc, 0, 0, -1 },
	{ (eFILETYPE)5, 4, 8, 3 },
	{ (eFILETYPE)5, 8, 0xc, 1 },
	{ (eFILETYPE)5, 6, 0xd, -1 },
	{ (eFILETYPE)5, 6, 0x15, -1 },
	{ (eFILETYPE)5, 4, 8, 3 },
	{ (eFILETYPE)5, 8, 0xc, 1 },
	{ (eFILETYPE)5, 6, 0xd, -1 },
	{ (eFILETYPE)5, 0x10, 0x13, 3 },
	{ (eFILETYPE)5, 6, 0xd, -1 },
	{ (eFILETYPE)5, 2, 3, -1 },
	{ (eFILETYPE)5, 5, 2, 1 },
	{ (eFILETYPE)5, 0x10, 0x13, 3 }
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
float g_lastStagePosition[3] = { 144.77585f, -658.3994f, 46.67175f };

// Address: 0x001EBEF0
float g_clothSphereOffset2[3] = { -0.002f, 2.026f, -0.0081f };

// Address: 0x001EBEFC
// Layout: stand-in (a three-float offset declared nine long to fill the space before the next data)
float g_clothSphereOffset1[9] = { -0.002f, 0.3996f, -0.6527f };

extern LightStack g_lightStack;
// Address: 0x00230D94
DWORD g_ownsEventFile = 0;

extern Inputs g_activeControllerInput;

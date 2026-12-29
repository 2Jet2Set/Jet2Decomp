/* JSRF Decompilation: JSRF/Graffiti/CSwitch.cpp
CSwitch, a thing in the stage that is switched by painting its tag, such as a noise tank.
*/

#include "CSwitch.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The tag on the switch and its box
// Address: 0x0021A1A8
static TagMarkSource g_switchTagMark = {
	{ {
		{ 0.0f, -5.0f, 0.0f },
		{ 0.0f, 20.0f, 0.0f },
		{ 0.0f, 10.0f, -20.0f },
		{ 0.0f, 10.0f, 20.0f },
		{ -20.0f, 10.0f, 0.0f },
		{ 20.0f, 10.0f, 0.0f }
	}, {
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ -1.0f, 0.0f, 0.0f },
		{ 1.0f, 0.0f, 0.0f }
	} },
	{ 0.0f, 23.0f, 0.0f },
	{ 0.0f, 15.0f, 0.0f }
};

// Address: 0x0021A250
static TagData g_switchTag = {
	{ {
		{ 0.0f, -5.0f, 0.0f },
		{ 0.0f, 20.0f, 0.0f },
		{ 0.0f, 10.0f, -20.0f },
		{ 0.0f, 10.0f, 20.0f },
		{ -20.0f, 10.0f, 0.0f },
		{ 20.0f, 10.0f, 0.0f }
	}, {
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ -1.0f, 0.0f, 0.0f },
		{ 1.0f, 0.0f, 0.0f }
	} },
	{ 0.0f, 23.0f, 0.0f },
	&g_switchTagMark, 1,
	(eTAGTYPE)1, 0, NULL, NULL, NULL
};

// Address: 0x000ED7E0
// Status: matching
CSwitch::CSwitch(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, SwitchRecord * record, UINT index)
	: CActBase(lpParent, ActID, Flags) {
	this->position = record->position;
	this->angles = record->angles;
	this->flags = 0;
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SWITCH, 0, 0);
	switch (record->kind) {
	case 0:
		this->model = file->models[0];
		this->painted = (CLayeredModel *)file->models[1];
		this->animation = file->animations[0];
		this->animation2 = file->animations[2];
		break;
	case 1:
		this->model = file->models[2];
		this->painted = (CLayeredModel *)file->models[3];
		this->animation = file->animations[0];
		this->animation2 = file->animations[2];
		break;
	case KIND_NOISETANK:
		this->model = file->models[4];
		this->painted = (CLayeredModel *)file->models[5];
		this->animation = file->animations[2];
		this->animation2 = file->animations[1];
		this->id = index;
		break;
	}
	this->kind = record->kind;
	this->effect = -1;
	this->frame = 0.0f;
	PushMatrix();
	TranslateCoord(&this->position.x);
	RotateCoord(&this->angles.x, 0);
	this->entry.collision = g_collisionManager.MakeObject(file->collisions[record->kind], -1);
	if (record->kind == KIND_NOISETANK && g_SaveData.GetNoiseTankDone(index)) {
		this->tag = -1;
		this->tagFraction = 1.0f;
		this->tagOffset = 0.0f;
	} else {
		this->tag = g_lpTagManager.AddTag(&g_switchTag, -1, -1, TRUE, 0.1f, eTAGTARGET_ENEMY, this->m_ActID, -1);
		this->tagFraction = 0.0f;
		this->tagOffset = 0.0f;
	}
	PopMatrix();
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000ED420
// Status: matching
CSwitch::~CSwitch() {
	if (this->effect != -1) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->DeleteEffect(this->effect);
		}
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->entry.collision != NULL) {
		g_collisionManager.RemoveObject(this->entry.collision);
	}
}

// Address: 0x000ED4D0
// Status: matching
// Keeps the collision and the tag active while the player is within 100 units, and loops the animation.
void CSwitch::Exec0Default() {
	float distance = vDist(&g_missionPlayer->playerPosition, &this->position);
	if (distance < 100.0f) {
		g_collisionManager.registerObjectCollisions(&this->entry);
	}
	if (this->tag != -1) {
		if (distance < 100.0f) {
			g_lpTagManager.SetTagActive(this->tag, TRUE);
		} else {
			g_lpTagManager.SetTagActive(this->tag, FALSE);
		}
	}
	if (this->animation != NULL) {
		if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
			this->frame = 0.0f;
		}
	}
}

// Address: 0x000ED570
// Status: matching
// Once the tag is painted shows the second model. Above a noise tank an effect starts, and the
// save data keeps that it is done.
void CSwitch::Exec1Default() {
	if (!(this->flags & eMEMBERFLAG_BEATEN)) {
		if (g_missionGeometry->CheckTagPainted(&this->tag, &this->tagOffset, &this->tagFraction)) {
			this->flags |= eMEMBERFLAG_BEATEN;
			this->RemoveFromOwner();
			this->animation = this->animation2;
			this->frame = 0.0f;
			if (this->kind == KIND_NOISETANK) {
				D3DVECTOR place = this->position;
				place.y += 21.0f;
				CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (effects != NULL) {
					this->effect = effects->CreateEffect(eEFFECT_NOISETANKDONE, &place, NULL);
				}
				g_SaveData.SetNoiseTankDone(this->id);
			}
		}
		AddMapObject(this->owner->kind, &this->position);
	}
}

// Address: 0x000ED670
// Status: matching
void CSwitch::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position.x);
	if (phase == eDRAWPHASE_SORTED2) {
		RotateCoord(&this->angles.x, 0);
		if (this->flags & eMEMBERFLAG_BEATEN) {
			CLayeredModel * lit = this->painted;
			lit->layerAlpha[0] = this->tagFraction;
			lit->layerV[0] = this->tagOffset;
			lit->stage1VOffset = this->light;
			lit->Draw(this->animation, this->frame);
		} else {
			this->model->stage1VOffset = this->light;
			this->model->Draw(this->animation, this->frame);
		}
		g_missionGeometry->DrawTagMarker(this->tag);
		return;
	}
	D3DVECTOR place;
	TransformVertex(&place.x, NULL);
	this->m_fZ = place.z;
}

// Address: 0x000ED730
// Status: matching
void CSwitch::DrawListFreezeCam(unsigned phase) {
	TranslateCoord(&this->position.x);
	if (phase == eDRAWPHASE_SORTED2) {
		RotateCoord(&this->angles.x, 0);
		if (this->flags & eMEMBERFLAG_BEATEN) {
			CLayeredModel * lit = this->painted;
			lit->layerAlpha[0] = this->tagFraction;
			lit->layerV[0] = this->tagOffset;
			lit->stage1VOffset = this->light;
			lit->Draw(this->animation, this->frame);
		} else {
			this->model->stage1VOffset = this->light;
			this->model->Draw(this->animation, this->frame);
		}
		return;
	}
	D3DVECTOR place;
	TransformVertex(&place.x, NULL);
	this->m_fZ = place.z;
}

inline void CSwitch::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000EDA10
// Status: matching
// CSwitch::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000EDA30
// Status: matching
// Makes a switch for each entry of the record and links them into a path.
void __cdecl MakeSwitch(CMissionObject * owner, SwitchRecords * record) {
	SwitchRecord * entry = record->entries;
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < record->count; i++, entry++) {
		CSwitch * member = new CSwitch(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_SORTED2, entry, i);
		member->AddToOwner(prev, owner, i);
		prev = member;
	}
	FileGet(eFILETYPE_ENEMY, eENEMY_SWITCH, 0, 0);
}

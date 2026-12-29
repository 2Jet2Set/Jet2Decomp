/* JSRF Decompilation: JSRF/Graffiti/CPlacedRobo.cpp
Object 0x000EBD60-0x000ED00F: the mission object CPlacedRobo (vtable
0x001CEF20, 16 slots, second vtable 0x001CEF18 at 0x44; 0x378 bytes), a
member of a mission object that stands on four feet. It derives from CActBase,
from the path node CMissionMember (0x44-0xBB) and from the helper CRoboBase
(0xBC-0x127, the one CRobo uses): the constructor stores the vtable of
the node, runs the constructor of the helper (0x000EB830) and only then
stores its own two vtables, so the helper is a base and not a member.

*/

#include <string.h>
#include "CPlacedRobo.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The collider sphere of the four bodies
// Address: 0x0021A0EC
static ColliderSpherePart g_bodySpherePart = { { 0.0f, 0.0f, 0.0f, 1.5f }, { 0.0f, 0.0f, 0.0f }, 4, 0x13 };
// Address: 0x0021A110
static ColliderSphere g_placedRoboFootSphere = { &g_bodySpherePart, 1, { 0.0f, 0.0f, 0.0f, 1.5f } };

// The four feet in the frame of the nodes of the model (0x0021A158) that
// carry them, where the body sits (0x0021A128) and where the query for the
// contacts is placed (0x0021A174)
// Address: 0x0021A128
static D3DVECTOR g_placedRoboFootOffsets[4] = {
	{ -0.846f, -12.0f, -0.4178f },
	{ 0.7666f, -12.0f, -0.5861f },
	{ -0.8353f, -12.0f, 0.4388f },
	{ 0.846f, -12.0f, 0.4178f }
};
// Address: 0x0021A158
static UINT g_placedRoboFootNodes[4] = { 5, 9, 0xD, 0x11 };

// Where the effect of the state 2 starts, in the frame of the model
// Address: 0x0021A168
static D3DVECTOR g_bombStartOffset = { 0.0f, 2.0561f, 0.3634f };
// Address: 0x0021A174
static D3DVECTOR g_placedRoboFootQueryOffsets[4] = {
	{ -0.846f, -7.0f, -0.4178f },
	{ 0.7666f, -7.0f, -0.5861f },
	{ -0.8353f, -7.0f, 0.4388f },
	{ 0.846f, -7.0f, 0.4178f }
};

// Address: 0x000ECB50
// Status: matching
CPlacedRobo::CPlacedRobo(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD * record)
	: CActBase(lpParent, ActID, Flags), CRoboBase(1) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
	this->models = file->models;
	this->model = this->models[0];
	this->animations = file->animations;
	CShadowModel * shadow = (CShadowModel *)this->models[1];
	shadow->shadowLength = 500.0f;
	shadow->shadowOffset = 3.0f;
	this->flags = 0;
	this->state = 0;
	this->counter = 0;
	this->sphere = this->model->wholeMesh->sphere;
	this->index = 0;
	this->animation = this->animations[8];
	this->animation2 = NULL;
	this->glowFrame = 0.0f;
	this->idleFrame = 0.0f;
	this->frame = 0.0f;
	this->pose = NewAnimation(this->animations[0], 1);
	for (int i = 0; i < 4; i++) {
		this->bodies[i].collider = g_collisionManager.createColliderSphere(&g_placedRoboFootSphere);
		this->bodies[i].mask1 = 0x10;
		this->bodies[i].mask2 = 1;
		this->bodies[i].results = NULL;
	}
	this->collision = g_collisionManager.MakeObject(file->collisions[0], this->m_ActID);
	this->entry.collision = this->collision;
	this->MakeRails();
	for (int i = 0; i < 4; i++) {
		memset(&this->queries[i], 0, sizeof(CollisionQuery));
		this->queries[i].mask = 0x11F;
		this->feet[i].w = 5.0f;
		this->footStates[i] = 0;
	}
	this->RegisterTags(this->m_ActID);
	this->tagFraction[1] = 0.0f;
	this->tagFraction[0] = 0.0f;
	this->CRoboBase::tagOffset[1] = 0.0f;
	this->CRoboBase::tagOffset[0] = 0.0f;
	this->pointSprite = g_pointRegistry.AddPoint(1, FALSE, -1, -1);
	this->releasePoint = 0;
}

// Address: 0x000ECD90
// Status: matching
// CPlacedRobo::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000ECDB0
// Status: matching
void CPlacedRobo::Exec0Default() {
	(this->*g_placedRoboStates[this->state])();
	this->PoseAnimations();
	this->model->Animate(this->pose, 0.0f);
	this->QueueCollision();
	if (!(this->flags & 0x4000000)) {
		this->FollowFeet();
		this->model->LoadMeshMatrix(0);
		TransformVertex(&this->position.x, NULL);
		this->distance = vDist(&this->position, &g_missionPlayer->playerPosition);
		this->RefreshTags(this->model);
		if (this->pointSprite != -1) {
			TransformVertex(&this->position.x, NULL);
			g_pointRegistry.SetPointPosition(this->pointSprite, &this->position);
		}
	}
}

// Address: 0x000ECE70
// Status: matching
void CPlacedRobo::Exec1Default() {
	if (!(this->flags & 0x4000000)) {
		this->UpdateFeet();
		float * current = this->tagFraction;
		float before[4];
		memcpy(before, current, sizeof(before));
		UINT done = this->CountPaintedTags(&this->owner->flags);
		for (UINT i = 0; i < 4; i++, current++) {
			if (before[i] != *current) {
				this->flags |= 0x2000000;
				break;
			}
		}
		if (done >= 4) {
			this->flags |= 0x4000000;
			this->state = 5;
			this->releasePoint = 1;
			this->counter = 0;
			return;
		}
		AddMapObject(this->owner->kind, &this->position);
	}
}

// Address: 0x000ECF50
// Status: matching
// Makes a member for each entry of the record, links them into a path and
// hands the owner the sound callback.
void __cdecl MakePlacedRobo(CMissionObject * owner, PlacedRoboRecords * record) {
	DWORD * entry = record->entries;
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < record->count; i++, entry++) {
		CPlacedRobo * member = new CPlacedRobo(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)(eACTFLAG_OPAQUE1 | eACTFLAG_SORTED3 | eACTFLAG_SHADOW2), entry);
		member->AddToOwner(prev, owner, i);
		owner->callback = PlayRoboSound;
		prev = member;
	}
}

inline void CPlacedRobo::Nop0Arg() {
}

// Address: 0x0018C0C0
// Status: matching
// Symbol: _$E1
// Address: 0x00258520
PlacedRoboState g_placedRoboStates[8] = {
	&CPlacedRobo::Start, &CPlacedRobo::TurnToNextSide, &CPlacedRobo::LaunchBombs,
	&CPlacedRobo::EndLaunch, &CPlacedRobo::WaitToLaunch, &CPlacedRobo::BecomeWreck,
	&CPlacedRobo::Nop0Arg, &CPlacedRobo::Nop0Arg
};

// Address: 0x000EBD60
// Status: matching
CPlacedRobo::~CPlacedRobo() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 4; i++) {
			effects->DeleteEffect(this->footEffects[i]);
		}
		effects->DeleteEffect(this->topEffect);
	}
	if (this->pointSprite != -1) {
		g_pointRegistry.RemovePoint(this->pointSprite);
	}
	this->RemoveTags();
	this->FreeRails();
	if (this->collision != NULL) {
		g_collisionManager.RemoveObject(this->collision);
	}
	for (int i = 0; i < 4; i++) {
		if (this->bodies[i].collider != NULL) {
			g_collisionManager.freeCollider(this->bodies[i].collider);
		}
	}
	FreeAnimation(this->pose);
}

// Address: 0x000EBE70
// Status: matching
void CPlacedRobo::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: {
		CModel * model = this->model;
		model->Animate(this->pose, 0.0f);
		model->LoadMeshMatrix(0);
		TransformVertex(&this->sphere.x, &this->models[0]->wholeMesh->sphere.x);
		if (this->sphere.z < 600.0f) {
			model->flags |= 0x10;
		} else {
			model->flags &= ~0x10;
		}
		this->SetModelPaint(model);
		model->stage1VOffset = this->light;
		model->DrawAt(model);
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->pointSprite);
			this->releasePoint = 0;
			this->pointSprite = -1;
		}
		if (this->owner->flags & 0x4000000) {
			this->models[7]->stage1VOffset = this->light;
			this->models[7]->DrawAt(this->model);
			return;
		}
		this->model->LoadMeshMatrix(0);
		g_missionGeometry->UpdatePointSprite(this->pointSprite);
		this->DrawTags(this->model);
		break;
	}
	case eDRAWPHASE_SORTED3:
		if (!(this->owner->flags & 0x4000000)) {
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			this->model->SetShaderConstants();
			this->models[2]->DrawAt(this->model);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
			LoadMatrix((float *)this->model->matrices);
			this->models[4]->Draw(this->animations[0x13], this->glowFrame);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	case eDRAWPHASE_DEPTH3:
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		this->models[1]->DrawAt(this->model);
		break;
	}
}

// Address: 0x000EC0B0
// Status: matching
void CPlacedRobo::DrawListFreezeCam(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1: {
		CModel * model = this->model;
		model->Animate(this->pose, 0.0f);
		model->LoadMeshMatrix(0);
		TransformVertex(&this->sphere.x, &this->models[0]->wholeMesh->sphere.x);
		if (this->sphere.z < 600.0f) {
			model->flags |= 0x10;
		} else {
			model->flags &= ~0x10;
		}
		this->SetModelPaint(model);
		model->stage1VOffset = this->light;
		model->DrawAt(model);
		if (this->owner->flags & 0x4000000) {
			this->models[7]->stage1VOffset = this->light;
			this->models[7]->DrawAt(this->model);
			return;
		}
		break;
	}
	case eDRAWPHASE_SORTED2:
		if (!(this->owner->flags & 0x4000000)) {
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			this->model->SetShaderConstants();
			this->models[2]->DrawAt(this->model);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
			LoadMatrix((float *)this->model->matrices);
			this->models[4]->Draw(this->animations[0x13], this->glowFrame);
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		this->models[1]->DrawAt(this->model);
		break;
	}
}

// Inline: folded into 0x000B3DE0
inline void CPlacedRobo::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000EC290
// Status: matching
// State 0: starts the first animation and the effects of the four feet.
void CPlacedRobo::Start() {
	this->state = 1;
	this->counter = 0;
	this->index = 0;
	this->column = 0;
	this->animation = this->animations[8];
	this->animation2 = NULL;
	this->glowFrame = 0.0f;
	this->idleFrame = 0.0f;
	this->frame = 0.0f;
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 4; i++) {
			this->footEffects[i] = effects->CreateEffect(0x3B, NULL, NULL);
		}
		this->topEffect = effects->CreateEffect(0x3C, NULL, NULL);
	}
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000EC350
// Status: matching
// State 1: plays the animation of the index; at its end takes the next index
// and starts the state 2.
void CPlacedRobo::TurnToNextSide() {
	this->flags &= ~0x2000000;
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->state = 2;
		if (this->index != 3) {
			this->index++;
		} else {
			this->index = 0;
		}
		this->animation = this->animations[12 + this->index];
		this->frame = 0.0f;
		this->animation2 = this->animations[2];
		this->frame2 = 0.0f;
		this->column = 0;
	}
}

// Address: 0x000EC3E0
// Status: matching
// State 2: at the end of the second animation starts the third, and makes the
// bombs, their effect and their sound at the place of the model.
void CPlacedRobo::LaunchBombs() {
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (AdvanceMotionFrame(this->animation2, &this->frame2, 0.5f, TRUE)) {
		this->state = 3;
		this->animation2 = this->animations[3];
		this->frame2 = 0.0f;
		PushMatrix();
		this->model->Animate(this->pose, 0.0f);
		this->model->LoadMeshMatrix(0);
		D3DVECTOR place;
		TransformVertex(&place.x, &g_bombStartOffset.x);
		PopMatrix();
		SpawnRoboBombs(&place, this->column, this->index);
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(0x3D, &place, NULL);
		}
		this->owner->RunCallback(0x32, &place);
		if (++this->column > 2) {
			this->column = 0;
		}
	}
}

// Address: 0x000EC500
// Status: matching
// State 3: plays both animations; at the end of the second goes on to the
// state 4.
void CPlacedRobo::EndLaunch() {
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (AdvanceMotionFrame(this->animation2, &this->frame2, 0.5f, TRUE)) {
		this->state = 4;
		this->animation2 = NULL;
		this->frame2 = 0.0f;
		this->counter = 0;
	}
}

// Address: 0x000EC570
// Status: matching
// State 4: waits; when the flag 0x2000000 is set starts the state 1, and after
// 480 frames at the end of the animation starts the state 2.
void CPlacedRobo::WaitToLaunch() {
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (++this->counter > 0x1E0) {
		if ((float)this->animation->frames - 1.0f <= this->frame) {
			this->state = 2;
			this->animation2 = this->animations[2];
			this->frame2 = 0.0f;
			this->owner->RunCallback(0x31, &this->position);
		}
	} else if (this->flags & 0x2000000) {
		this->state = 1;
		this->animation = this->animations[8 + this->index];
		this->frame = 0.0f;
		this->flags &= ~0x2000000;
	}
}

// Address: 0x000EC650
// Status: matching
// State 5: after a second hides the object, takes the last model and lets go
// of the effects and the sounds.
void CPlacedRobo::BecomeWreck() {
	if (++this->counter > 0x3C) {
		this->state = 6;
		this->flags |= 0x2000;
		this->RemoveFromOwner();
		this->model = this->models[6];
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			for (int i = 0; i < 4; i++) {
				effects->DeleteEffect(this->footEffects[i]);
			}
			effects->DeleteEffect(this->topEffect);
		}
		for (int i = 0; i < 4; i++) {
			this->owner->StopSoundHandle(&this->sounds[i]);
			this->owner->StopSoundHandle(&this->sounds[4 + i]);
		}
	}
}

// Address: 0x000EC720
// Status: matching
// Poses the model with the two animations, and while the object shows moves
// the frames of the two that the draw plays.
void CPlacedRobo::PoseAnimations() {
	PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->animation, this->frame, this->animations[6], this->idleFrame);
	if (this->animation2 != NULL) {
		PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->pose, 0, this->animation2, this->frame2);
	}
	if (!(this->flags & 0x4000000)) {
		AdvanceMotionFrame(this->animations[6], &this->idleFrame, 0.5f, FALSE);
		AdvanceMotionFrame(this->animations[0x13], &this->glowFrame, 0.5f, FALSE);
	}
}

// Address: 0x000EC7E0
// Status: matching
// Queues the collision object, the contact queries and the four bodies at
// the feet of the model.
void CPlacedRobo::QueueCollision() {
	PushMatrix();
	g_collisionManager.MoveObjectCollision(this->collision, this->pose, 0.0f);
	g_collisionManager.registerObjectCollisions(&this->entry);
	this->PlaceRails(this->model);
	for (UINT i = 0; i < 4; i++) {
		if (!(this->flags & 0x4000000)) {
			this->model->LoadMeshMatrix(g_placedRoboFootNodes[i]);
			TransformVertex(&this->feet[i].x, &g_placedRoboFootQueryOffsets[i].x);
			g_collisionManager.makeAABB(&this->queries[i].bounds, (D3DVECTOR *)&this->feet[i], 1, this->feet[i].w);
			g_collisionManager.addQuery(&this->queries[i], this->m_ActID);
			TranslateCoord(&g_placedRoboFootOffsets[i].x);
			g_collisionManager.TransformSphereCollider(this->bodies[i].collider, &g_placedRoboFootSphere);
			g_collisionManager.addColliderSphereQuery(&this->bodies[i]);
		}
	}
	PopMatrix();
}

// Address: 0x000EC910
// Status: matching
// Looks for contacts at each foot: the state of a foot that touches something
// goes to 0 or 1, the state of one that does not goes to 2 or 3.
void CPlacedRobo::UpdateFeet() {
	for (int i = 0; i < 4; i++) {
		SegmentHits contacts;
		if ((this->queries[i].results.stageResultCnt > 0 || this->queries[i].results.objectResultCnt > 0)
			&& g_collisionManager.TraceSphere(&this->queries[i].results, (D3DVECTOR *)&this->feet[i], this->feet[i].w, &contacts, 0xFFFF, -1)) {
			this->footStates[i] = (1 < this->footStates[i]);
		} else {
			this->footStates[i] = (this->footStates[i] < 2) + 2;
		}
	}
}

// Address: 0x000EC990
// Status: matching
// Follows the four feet with their effects and sounds: the states 0 and 1
// keep the effect, the states 2 and 3 stop it (the states 1 and 3 start the
// change).
void CPlacedRobo::FollowFeet() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects == NULL) {
		return;
	}
	PushMatrix();
	for (int i = 0; i < 4; i++) {
		switch (this->footStates[i]) {
		case 1:
			effects->CreateEffect(0x3A, (D3DVECTOR *)&this->feet[i], NULL);
			effects->SetEmissionStopped(this->footEffects[i], 0);
			if (this->owner->IsSoundHandlePlaying(this->sounds[i])) {
				this->owner->StopSoundHandle(&this->sounds[i]);
			}
			this->sounds[i] = this->owner->RunCallback(0x2F, (D3DVECTOR *)&this->feet[i]);
		case 0:
			effects->SetPosition(this->footEffects[i], (D3DVECTOR *)&this->feet[i]);
			break;
		case 3:
			effects->SetEmissionStopped(this->footEffects[i], 1);
			if (this->owner->IsSoundHandlePlaying(this->sounds[i])) {
				this->owner->StopSoundHandle(&this->sounds[i]);
			}
			this->sounds[i] = this->owner->RunCallback(0x2E, (D3DVECTOR *)&this->feet[i]);
		case 2:
			if (this->owner->IsSoundHandlePlaying(this->sounds[i])) {
				this->owner->MoveSoundHandle(this->sounds[i], (D3DVECTOR *)&this->feet[i]);
			}
			break;
		}
		if (this->owner->IsSoundHandlePlaying(this->sounds[4 + i])) {
			this->owner->MoveSoundHandle(this->sounds[4 + i], (D3DVECTOR *)&this->feet[i]);
		} else {
			this->sounds[4 + i] = this->owner->RunCallback(0x30, (D3DVECTOR *)&this->feet[i]);
		}
	}
	D3DVECTOR top = { 0.0f, 44.2253f, 6.3819f };
	this->model->LoadMeshMatrix(0);
	TransformVertex(&top.x, &top.x);
	effects->SetPosition(this->topEffect, &top);
	PopMatrix();
}

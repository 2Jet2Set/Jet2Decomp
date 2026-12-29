/* JSRF Decompilation: JSRF/Actor/CSearchLight.cpp
Object 0x000E3720-?: the mission object CSearchLight (vtable 0x001CED20, 16
slots, second vtable 0x001CED18 at 0x44; 0x22C bytes), a member of the group
that the factory 0x000E4E10 makes for a mission object, the sound callback
that the factory stores in its owner, and the machine of the group
(CLightBeams, vtable 0x001CED6C: its methods start at 0x000E5030 and are not
written in this file yet). It derives from CActBase and from CMissionMember, like CSquadEnemy, but overrides only the slots below.
*/

#include "CSearchLight.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The mark of the tag and the tag that the object registers
// Address: 0x002188E8
static TagMarkSource g_searchLightTagMark = {
	{ {
		{ -30.0f, -24.0f, -30.0f },
		{ 30.0f, -24.0f, -30.0f },
		{ 30.0f, -24.0f, 10.0f },
		{ -30.0f, -24.0f, 10.0f },
		{ 30.0f, -24.0f, -30.0f },
		{ -30.0f, 20.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 3.2e-05f, 12.066109f, -3.690448f },
	{ 4.2e-05f, 1.467461f, -3.69045f }
};

// Address: 0x00218990
static TagData g_searchLightTag = {
	{ {
		{ -30.0f, -24.0f, -30.0f },
		{ 30.0f, -24.0f, -30.0f },
		{ 30.0f, -24.0f, 10.0f },
		{ -30.0f, -24.0f, 10.0f },
		{ 30.0f, -24.0f, -30.0f },
		{ -30.0f, 20.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 3.2e-05f, 12.066109f, -3.690448f },
	&g_searchLightTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// A sphere collider that no code of this object uses
// Address: 0x00218A48
ColliderSpherePart g_spareSphereParts[1] = {
	{ { 0.0f, 5.0f, 0.0f, 5.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_OBJECT, eENEMY_SEARCHLIGHT }
};
// Address: 0x00218A6C
ColliderSphere g_spareSphere = { g_spareSphereParts, 1, { 0.0f, 5.0f, 0.0f, 5.0f } };

// The cylinder that the members register for their collisions
// Address: 0x00218A84
static ColliderCylinderPart g_memberCylinderParts[1] = {
	{ { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 10.0f, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_OBJECT, eENEMY_SEARCHLIGHT }
};
// Address: 0x00218AB4
static ColliderCylinder g_memberCylinder = { g_memberCylinderParts, 1, { 0.0f, 0.0f, 0.0f, 10.0f } };

// Address: 0x00218ACC
static D3DVECTOR g_sphereOffset = { 0.0f, 1.9f, -6.5f };
// Address: 0x00218AD8
static D3DVECTOR g_muzzleOffset = { -6.6f, -0.84f, -13.9f };
// Address: 0x00218AE4
D3DVECTOR4 g_drawSphereTemplate = { 0.0f, 0.0f, 0.0f, 300.0f };

// The points that the two collision objects of a member are moved to
// Address: 0x00218AF4
static D3DVECTOR g_longRailNormals[3] = {
	{ 0.270837f, 0.94984f, 0.156368f },
	{ 0.769085f, 0.459723f, 0.444031f },
	{ 0.828019f, -0.292995f, 0.478057f }
};
// Address: 0x00218B18
static D3DVECTOR g_longRailPoints[3] = {
	{ 2.862633f, 13.760762f, 25.381582f },
	{ -23.852676f, 23.91756f, 9.957493f },
	{ -16.975729f, 49.8304f, 13.9279f }
};
// Address: 0x00218B3C
static D3DVECTOR g_shortRailNormals[2] = {
	{ -0.826548f, 0.298483f, -0.477207f },
	{ -0.826548f, 0.298483f, -0.477207f }
};
// Address: 0x00218B54
static D3DVECTOR g_shortRailPoints[2] = {
	{ -29.6062f, 21.834105f, 6.635691f },
	{ -21.600464f, 51.392967f, 11.257809f }
};

// Address: 0x000E3720
// Status: matching
// The sound for an event of the owner (the callback that MakeSearchLight stores
// in it).
int __cdecl PlaySearchLightSound(int event, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(0x10);
	int id;
	switch (event) {
	case eENEMYSOUND_ATTACK:
		id = (int)(g_missionPlayer->random->get() * 3.0f);
		break;
	case eENEMYSOUND_LIGHTTURNS:
		id = 8;
		break;
	case eENEMYSOUND_BEATEN:
		id = 0xB;
		break;
	case eENEMYSOUND_FIRE:
		group = 0x22;
		id = 4;
		break;
	case eENEMYSOUND_ARMHITS:
		group = 0x22;
		id = 5;
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, position);
}

// Address: 0x000E45D0
// Status: matching
CSearchLight::CSearchLight(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PathRecord * record)
	: CActBase(lpParent, ActID, Flags) {
	this->position = record->position;
	this->angles = record->angles;
	this->points = record->points;
	this->pointCount = record->count;
	this->flags = 0;
	this->state = STATE_SWEEP;
	this->tilt = 0;
	this->turn = 0;
	this->target = this->points[0];
	this->probeTo = this->position;
	this->index = 0;
	this->probeFrom = this->position;
	this->turnSpeed = 0xF;
	this->cooldown = 0;
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_SEARCHLIGHT, 0, 0);
	this->models = file->models;
	this->sphere = this->models[0]->wholeMesh->sphere;
	this->drawSphere = g_drawSphereTemplate;
	this->animations = file->animations;
	this->glowFrame = 0.0f;
	this->pose = NewAnimation(this->animations[0], 1);
	this->startPose = NewAnimation(this->animations[0], 1);
	this->entry.collision = g_collisionManager.MakeObject(file->collisions[0], this->m_ActID);
	ObjectGrindPathFile rail = { (GrindPathNode *)&g_scratchPad, 2, 0 };
	this->shortRail = g_collisionManager.MakeRail(&rail, -1);
	rail.nodeCnt = 3;
	this->longRail = g_collisionManager.MakeRail(&rail, -1);
	this->cylinderQuery.collider = g_collisionManager.createColliderCylinder(&g_memberCylinder);
	this->cylinderQuery.mask1 = 1 << eCOLLIDERTYPE_OBJECT;
	this->cylinderQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->cylinderQuery.results = NULL;
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = eSURFACEMASK_ALL & ~(eSURFACE_ENEMYFLOOR | eSURFACE_ENEMYWALL);
	if (((CMissionObject *)this->m_lpParent)->flags & eOBJECTFLAG_TAGGABLE) {
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->tag = g_lpTagManager.AddTag(&g_searchLightTag, -1, -1, TRUE, 0.1f, 1, this->m_ActID, -1);
		PopMatrix();
		this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	} else {
		this->tag = -1;
		this->point = -1;
	}
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	this->releasePoint = 0;
	this->turnSound = -1;
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000E48F0
// Status: matching
// CSearchLight::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000E3830
// Status: matching
CSearchLight::~CSearchLight() {
	this->owner->StopSoundHandle(&this->turnSound);
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->cylinderQuery.collider != NULL) {
		g_collisionManager.freeCollider(this->cylinderQuery.collider);
	}
	if (this->longRail != -1) {
		g_collisionManager.RemoveRail(this->longRail);
	}
	if (this->shortRail != -1) {
		g_collisionManager.RemoveRail(this->shortRail);
	}
	if (this->entry.collision != NULL) {
		g_collisionManager.RemoveObject(this->entry.collision);
	}
	FreeAnimation(this->startPose);
	FreeAnimation(this->pose);
}

// Address: 0x000E3930
// Status: matching
void CSearchLight::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->sphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SORTED2: {
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		CLayeredModel * model;
		if (!(this->flags & eMEMBERFLAG_BEATEN)) {
			model = (CLayeredModel *)this->models[0];
		} else {
			model = (CLayeredModel *)this->models[1];
		}
		PushMatrix();
		model->Animate(this->pose, 0.0f);
		model->LoadMeshMatrix(2);
		TranslateCoord(&g_sphereOffset.x);
		StoreMatrix(this->matrix);
		TransformVertex(&this->drawSphere.x, NULL);
		PopMatrix();
		if (this->drawSphere.z > 600.0f || !g_pMGameGLInterface->SphereVisibility(&this->drawSphere)) {
			this->flags |= FLAG_BEAM_HIDDEN;
		} else {
			this->flags &= ~FLAG_BEAM_HIDDEN;
		}
		int visible = g_missionGeometry->GetVisibility(model, &this->sphere, 300.0f, 500.0f, 700.0f);
		if (visible == eVISIBILITY_HIDDEN) {
			return;
		}
		if (visible == eVISIBILITY_NEAR) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else if (visible == eVISIBILITY_MIDDLE) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, FALSE);
		}
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->stage1VOffset = this->light;
		model->Draw(this->pose, 0.0f);
		model->LoadMeshMatrix(2);
		g_missionGeometry->DrawTagMarker(this->tag);
		break;
	}
	case eDRAWPHASE_SORTED3:
		if (this->flags & eMEMBERFLAG_BEATEN) {
			return;
		}
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->models[4]->Draw(this->animations[2], this->glowFrame);
		LoadMatrix(this->matrix);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
		this->models[2]->Draw(0, 0);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		break;
	}
}

// Address: 0x000E3BB0
// Status: matching
void CSearchLight::DrawListFreezeCam(unsigned phase) {
	TranslateCoord(&this->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->sphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SORTED2: {
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		CLayeredModel * model;
		if (!(this->flags & eMEMBERFLAG_BEATEN)) {
			model = (CLayeredModel *)this->models[0];
		} else {
			model = (CLayeredModel *)this->models[1];
		}
		PushMatrix();
		model->Animate(0, 0);
		model->LoadMeshMatrix(2);
		TranslateCoord(&g_sphereOffset.x);
		StoreMatrix(this->matrix);
		TransformVertex(&this->drawSphere.x, NULL);
		PopMatrix();
		if (this->drawSphere.z > 600.0f || !g_pMGameGLInterface->SphereVisibility(&this->drawSphere)) {
			this->flags |= FLAG_BEAM_HIDDEN;
		} else {
			this->flags &= ~FLAG_BEAM_HIDDEN;
		}
		int visible = g_missionGeometry->GetVisibility(model, &this->sphere, 300.0f, 500.0f, 700.0f);
		if (visible == eVISIBILITY_HIDDEN) {
			return;
		}
		if (visible == eVISIBILITY_NEAR) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else if (visible == eVISIBILITY_MIDDLE) {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, TRUE);
		} else {
			SET_MODEL_FLAG(model, eMODELFLAG_OUTLINED, FALSE);
		}
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->Draw(0, 0);
		break;
	}
	case eDRAWPHASE_SORTED3:
		if (this->flags & eMEMBERFLAG_BEATEN) {
			return;
		}
		LoadMatrix(this->matrix);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
		this->models[2]->Draw(0, 0);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		break;
	}
}

inline void CSearchLight::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000E3D80
// Status: matching
void CSearchLight::EnterAimAtPlayer() {
	this->target = g_missionPlayer->playerPosition;
	this->target.y += 10.0f;
	this->cylinderQuery.collider->parts->radius = 15.0f;
	this->cylinderQuery.collider->parts->radius = 15.0f;
	this->counter = 0xC;
	this->state = STATE_SHOOT_AT_PLAYER;
	this->owner->RunCallback(eENEMYSOUND_ATTACK, &this->position);
}

// Address: 0x000E3E00
// Status: matching
void CSearchLight::EnterSweep() {
	this->target = this->points[this->index];
	this->cylinderQuery.collider->parts->radius = 10.0f;
	this->cylinderQuery.collider->parts->radius = 10.0f;
	this->turnSpeed = 0xF;
	this->cooldown = 0x3C;
	this->state = STATE_SWEEP;
	this->owner->StopSoundHandle(&this->gunSound);
}

// Address: 0x000E3E80
// Status: matching
void CSearchLight::EnterFinished() {
	this->flags |= eMEMBERFLAG_BEATEN;
	this->state = STATE_STAY_FINISHED;
	this->RemoveFromOwner();
	this->finishBlend = 0.0f;
	PoseTreeAtTime(this->models[0]->meshes, this->startPose, 0, this->pose, 0.0f);
	this->owner->StopSoundHandle(&this->turnSound);
	this->owner->RunCallback(eENEMYSOUND_BEATEN, &this->position);
	g_missionGeometry->ShowDefeatedCount();
}

// The empty state 5: folded into the identical body at 0x00011C90.
void CSearchLight::StayFinished() {
}

// Address: 0x000E3F10
// Status: matching
void CSearchLight::UpdateCollision() {
	if (this->flags & eMEMBERFLAG_HIDDEN) {
		return;
	}
	PushMatrix();
	g_collisionManager.MoveObjectCollision(this->entry.collision, this->pose, 0.0f);
	g_collisionManager.registerObjectCollisions(&this->entry);
	if (!(this->flags & eMEMBERFLAG_BEATEN)) {
		this->models[0]->LoadMeshMatrix(2);
		if (this->distance < 300.0f && this->cooldown == 0) {
			this->cylinderQuery.collider->parts->from = this->probeFrom;
			this->cylinderQuery.collider->parts->to = this->probeTo;
			vLerp(&this->cylinderQuery.collider->centre, &this->probeFrom, &this->probeTo, 0.5f);
			this->cylinderQuery.collider->radius = this->length * 0.5f + 10.0f;
			g_collisionManager.addColliderCylinderQuery(&this->cylinderQuery);
		} else {
			this->cylinderQuery.results = NULL;
		}
		D3DVECTOR direction = { 0.0f, 0.0f, -1.0f };
		TransformVertex(&this->probeFrom.x, NULL);
		TransformNormal(&direction.x, &direction.x);
		this->normal = direction;
		vProd(&direction, &direction, 300.0f);
		vSum(&this->probeTo, &this->probeFrom, &direction);
		if (this->distance < 300.0f) {
			g_collisionManager.PointsBounds(&this->query.bounds, &this->probeFrom, 2);
			g_collisionManager.addQuery(&this->query, this->m_ActID);
		} else {
			this->query.results.stageResultCnt = 0;
			this->query.results.objectResultCnt = 0;
		}
	}
	ObjectGrindPathNode * object = g_collisionManager.FindGrindPathNode(this->shortRail);
	this->models[0]->LoadMeshMatrix(0);
	if (object != NULL) {
		for (int i = 0; i < (int)object->nodeCnt; i++) {
			TransformVertex(&object->nodes[0][i].pos.x, &g_shortRailPoints[i].x);
			TransformNormal(&object->nodes[0][i].normal.x, &g_shortRailNormals[i].x);
			object->nodes[1][i].pos = object->nodes[0][i].pos;
			object->nodes[1][i].normal = object->nodes[0][i].normal;
		}
		g_collisionManager.PathBounds(&object->bounds, object->nodes[0], object->nodeCnt);
	}
	object = g_collisionManager.FindGrindPathNode(this->longRail);
	if (object != NULL) {
		for (int i = 0; i < (int)object->nodeCnt; i++) {
			TransformVertex(&object->nodes[0][i].pos.x, &g_longRailPoints[i].x);
			TransformNormal(&object->nodes[0][i].normal.x, &g_longRailNormals[i].x);
			object->nodes[1][i].pos = object->nodes[0][i].pos;
			object->nodes[1][i].normal = object->nodes[0][i].normal;
		}
		g_collisionManager.PathBounds(&object->bounds, object->nodes[0], object->nodeCnt);
	}
	PopMatrix();
}

// Address: 0x000E4910
// Status: matching
void CSearchLight::Exec0Default() {
	(this->*g_searchLightStates[this->state])();
	this->UpdatePose();
	this->distance = vDist(&this->position, &g_missionPlayer->playerPosition);
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->angles.y + 0x8000);
	RotateX(this->angles.x);
	RotateZ(this->angles.z);
	this->models[0]->Animate(this->pose, 0.0f);
	this->UpdateCollision();
	if (this->tag != -1) {
		this->models[0]->LoadMeshMatrix(2);
		if (this->distance < 100.0f) {
			g_lpTagManager.SetTagActive(this->tag, TRUE);
			g_missionGeometry->RefreshTagPosition(this->tag);
		} else {
			g_lpTagManager.SetTagActive(this->tag, FALSE);
		}
	}
	PopMatrix();
}

// Address: 0x000E4250
// Status: matching
void CSearchLight::UpdatePose() {
	if (!(this->flags & eMEMBERFLAG_BEATEN)) {
		float turnFrame = (float)this->turn * 3.0517578e-05f + 1.0f;
		float tiltFrame = 1.0f - (float)this->tilt * 0.00012207031f;
		tiltFrame = fmax(tiltFrame, 0.0f);
		tiltFrame = fmin(tiltFrame, 2.0f);
		PoseTreeOverlaid(this->models[0]->meshes, this->pose, 0, this->animations[0], turnFrame, this->animations[1], tiltFrame);
		AdvanceMotionFrame(this->animations[2], &this->glowFrame, 0.5f, FALSE);
	} else if (this->finishBlend < 1.0f) {
		this->finishBlend = this->finishBlend + (1.0f / 60.0f);
		PoseTreeBlend(this->models[0]->meshes, this->pose, 0, this->startPose, 0.0f, this->animations[3], 0.0f, this->finishBlend);
	}
}

// Address: 0x000E4A00
// Status: matching
void CSearchLight::Sweep() {
	int turn = this->TurnToTarget();
	if (turn == 0) {
		this->index++;
		if (this->index >= this->pointCount) {
			this->index = 0;
		}
		this->target = this->points[this->index];
	} else {
		if (max(turn, -turn) < 0x888) {
			this->turnSpeed--;
			if (this->turnSpeed < 0xF) {
				this->turnSpeed = 0xF;
			}
		} else if (this->turnSpeed < 0x3C) {
			this->turnSpeed++;
		}
	}
	if (this->cooldown > 0) {
		this->cooldown--;
	}
}

// Address: 0x000E4AB0
// Status: matching
void CSearchLight::ShootAtPlayer() {
	this->turnSpeed = (int)((2.0f - this->distance * 0.0033333334f) * 91.0f);
	this->target = g_missionPlayer->playerPosition;
	this->target.y += 10.0f;
	this->TurnToTarget();
	this->counter--;
	if (this->counter <= 0) {
		this->counter = 0xC;
		D3DVECTOR direction = g_missionPlayer->olderPositionCopy;
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->models[0]->Animate(this->pose, 0.0f);
		this->models[0]->LoadMeshMatrix(2);
		D3DVECTOR muzzle;
		TransformVertex(&muzzle.x, &g_muzzleOffset.x);
		PopMatrix();
		vSub(&direction, &muzzle);
		SpawnShot(NULL, &muzzle, &direction, 0);
	}
	if (this->owner->IsSoundHandlePlaying(this->gunSound)) {
		this->owner->MoveSoundHandle(this->gunSound, &this->position);
	} else {
		this->gunSound = this->owner->RunCallback(eENEMYSOUND_FIRE, &this->owner->position);
	}
}

// Address: 0x000E4370
// Status: matching
// Turns the light toward its target: the tilt and the turn follow
// the direction (in the frame of the model) at the speed of +0x144. Returns
// how far the turn still has to go.
int CSearchLight::TurnToTarget() {
	PushMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->angles.y + 0x8000);
	RotateX(this->angles.x);
	RotateZ(this->angles.z);
	this->models[0]->Animate(0, 0);
	this->models[0]->LoadMeshMatrix(2);
	D3DVECTOR direction;
	D3DVECTOR here;
	TransformVertex(&here.x, NULL);
	vDiff(&direction, &this->target, &here);
	if (this->owner->IsSoundHandlePlaying(this->turnSound)) {
		this->owner->MoveSoundHandle(this->turnSound, &here);
	} else {
		this->turnSound = this->owner->RunCallback(eENEMYSOUND_LIGHTTURNS, &here);
	}
	TransposeMatrix();
	TransformNormal(&direction.x, &direction.x);
	PopMatrix();
	int tilt;
	if (direction.y > 0.0f) {
		tilt = ATan(direction.y, FSqrt(direction.x * direction.x + direction.z * direction.z));
		if (tilt > 0x2000) {
			tilt = 0x2000;
		}
	} else if (direction.y < 0.0f) {
		tilt = ATan(direction.y, FSqrt(direction.x * direction.x + direction.z * direction.z));
		if (tilt < -0x2000) {
			tilt = -0x2000;
		}
	} else {
		tilt = 0;
	}
	this->tilt = g_missionGeometry->MoveAngleTowards(this->tilt, tilt, this->turnSpeed);
	int turn = (short)(ATan(direction.x, direction.z) - 0x8000);
	this->turn = (short)g_missionGeometry->MoveAngleTowards(this->turn, turn, this->turnSpeed);
	return turn - this->turn;
}

// Address: 0x000E4C20
// Status: matching
// Aims (state 1) when the beam's cylinder touches the player and goes back to the sweep (3) when it no longer
// does. Then takes probeTo, the end of the beam, out of the walls: traced from both ends, it goes to the
// middle of the two contacts; with one contact only, 10 along the normal, or against it when the wall was
// found from the far end.
void CSearchLight::TraceBeam() {
	if (this->cylinderQuery.results != NULL) {
		if (this->state != STATE_SHOOT_AT_PLAYER) {
			this->state = STATE_ENTER_AIM_AT_PLAYER;
		}
	} else if (this->state == STATE_SHOOT_AT_PLAYER) {
		this->state = STATE_ENTER_SWEEP;
	}
	if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt != 0) {
		BOOL first = FALSE;
		BOOL second = FALSE;
		BOOL reversed = FALSE;
		SegmentHits hits;
		float distance;
		D3DVECTOR pointA;
		D3DVECTOR pointB;
		if (g_collisionManager.TraceSegment(&this->query.results, &this->probeFrom, &this->probeTo, &hits, eSURFACEMASK_ALL, -1)) {
			void * contact;
			if (g_collisionManager.NearestContact(&hits, &contact) == 0) {
				pointA = ((SegmentStageHit *)contact)->point;
				distance = ((SegmentStageHit *)contact)->distance;
			} else {
				pointA = ((SegmentObjectHit *)contact)->point;
				distance = ((SegmentObjectHit *)contact)->distance;
			}
			first = TRUE;
		}
		if (g_collisionManager.TraceSegment(&this->query.results, &this->probeTo, &this->probeFrom, &hits, eSURFACEMASK_ALL, -1)) {
			void * contact;
			if (this->FindFarthestContact(&hits, &contact) == 0) {
				pointB = ((SegmentStageHit *)contact)->point;
			} else {
				pointB = ((SegmentObjectHit *)contact)->point;
			}
			second = TRUE;
			if (first && vDist(&this->probeFrom, &pointB) < distance) {
				reversed = TRUE;
			}
		}
		if (!reversed && first && second) {
			vLerp(&this->probeTo, &pointA, &pointB, 0.5f);
		} else if (!reversed && first) {
			D3DVECTOR push = this->normal;
			vProd(&push, &push, 10.0f);
			vAdd(&this->probeTo, &push);
		} else if (second) {
			D3DVECTOR push = this->normal;
			vProd(&push, &push, -10.0f);
			vAdd(&this->probeTo, &push);
		}
	}
}

// Address: 0x000E4540
// Status: matching
// Finds the contact with the greatest distance among the hits of the stage and
// of the objects; returns 1 if it is one of the objects.
int CSearchLight::FindFarthestContact(SegmentHits * hits, void * * best) {
	float farthest = 0.0f;
	int object = 0;
	*best = NULL;
	if (hits->stageCnt > 0) {
		for (UINT i = 0; i < hits->stageCnt; i++) {
			if (farthest < hits->stage[i].distance) {
				farthest = hits->stage[i].distance;
				*best = &hits->stage[i];
			}
		}
	}
	if (hits->objectCnt > 0) {
		for (UINT i = 0; i < hits->objectCnt; i++) {
			if (farthest < hits->object[i].distance) {
				object = 1;
				farthest = hits->object[i].distance;
				*best = &hits->object[i];
			}
		}
	}
	return object;
}

// Address: 0x000E4E10
// Status: matching
// Makes the machine of the group and one member for each record, hands the
// owner the sound callback and links the members into a path.
void __cdecl MakeSearchLight(CMissionObject * owner, PathRecords * record) {
	PathRecord * entry = record->records;
	CMissionMember * prev = NULL;
	CLightBeams * machine = new CLightBeams;
	owner->walker = machine;
	machine->owner = owner;
	owner->m_ActFlag = eACTFLAG_OPAQUE3;
	owner->callback = PlaySearchLightSound;
	for (UINT i = 0; i < record->count; i++, entry++) {
		CSearchLight * member = new CSearchLight(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_SORTED3), entry);
		member->AddToOwner(prev, owner, i);
		prev = member;
	}
}

// Address: 0x00258470
SearchLightState g_searchLightStates[] = {
	&CSearchLight::Sweep, &CSearchLight::EnterAimAtPlayer, &CSearchLight::ShootAtPlayer,
	&CSearchLight::EnterSweep, &CSearchLight::EnterFinished, &CSearchLight::StayFinished,
};

// Address: 0x0018BF30
// Status: matching
// Symbol: _$E1

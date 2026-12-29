/* JSRF Decompilation: JSRF/Actor/CFireKaijin.cpp
Object 0x000D7CF0-0x000DA1DF: the state machine CFireKaijin (vtable 0x001CE63C, 0x1D0
bytes) of a mission object that follows a list of points, the sound callback
that its factory 0x000D9390 stores in the owner, and the factory.


Order. This file is the object up to 0x000D97CF; the functions from
0x000D97D0 on are the next one (FireKaijinAnimation.cpp): slot 0 calls forward into
them without having waited. The scalar deleting destructor waits for the
destructor, defined behind the constructor, and the six state functions behind
it are defined ahead of ReactToBodyHit, which they call, so they wait too.
*/

#include <string.h>
#include "CFireKaijin.hpp"
#include "../Files/Files.hpp"


extern RouteState g_fireKaijinStates[12];

// The mark of the tag and the tag that the machine registers
// Address: 0x002171B8
static TagMarkSource g_fireKaijinTagMark = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.06456f, 0.015944f },
	{ 0.0f, 14.56456f, 0.015944f }
};

// Address: 0x00217260
static TagData g_fireKaijinTag = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 24.06456f, 0.015944f },
	&g_fireKaijinTagMark, 1,
	eTAGTYPE_SS, 0, NULL, NULL, NULL
};

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00217318
static ColliderSpherePart g_fireKaijinSphereParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_FIREKAIJIN },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_FIREKAIJIN }
};
// Address: 0x00217360
static ColliderSphere g_fireKaijinSphere = { g_fireKaijinSphereParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

// Address: 0x00217378
RouteState g_fireKaijinStates[12] = {
	&CFireKaijin::PlaceAtStart, &CFireKaijin::WalkToStop, &CFireKaijin::AimFlame, &CFireKaijin::SprayFlame,
	&CFireKaijin::LowerFlame, &CFireKaijin::GetUpLeft, &CFireKaijin::GetUpRight, &CFireKaijin::FlyRight,
	&CFireKaijin::LandRight, &CFireKaijin::FlyLeft, &CFireKaijin::LandLeft, &CFireKaijin::FadeOut
};

// The vectors that LocateNozzle transforms (the direction and the place of the nozzle)
// Address: 0x002173A8
static D3DVECTOR g_downNormal = { 0.0f, -1.0f, 0.0f };
// Address: 0x002173B4
static D3DVECTOR g_trailStartOffset = { 0.17f, -6.5f, -1.07f };

// Address: 0x000D7CF0
// Status: matching
// The sound for an event of the owner (the callback that MakeFireKaijin stores in
// it): the events 9, 10, 12, 14 and 16 pick one of a few at random. Every case sets
// the kind and the test is `kind != -1`, as PlayHayashiSound.
int __cdecl PlayFireKaijinSound(int event, D3DVECTOR * soundPosition) {
	D3DVECTOR * position = soundPosition;
	int group = g_missionGeometry->GetSoundGroup(10);
	int kind;
	switch (event) {
	case eENEMYSOUND_WALK:
		group = 0x22;
	case eENEMYSOUND_NOTICE:
		kind = 0;
		break;
	case eENEMYSOUND_WALKTWO:
		group = 0x22;
		kind = 1;
		break;
	case eENEMYSOUND_WALKMANY:
		group = 0x22;
		kind = 2;
		break;
	case eENEMYSOUND_RAISE:
		kind = 1 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case eENEMYSOUND_ATTACK:
		kind = 3 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case 14:
		kind = 5 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case eENEMYSOUND_REST:
		kind = 7;
		break;
	case 9:
		kind = 8 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case eENEMYSOUND_HIT:
		kind = 10 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case eENEMYSOUND_BEATEN:
		kind = 12;
		break;
	case eENEMYSOUND_SHOT:
		kind = 13;
		break;
	case 26:
		kind = 14;
		break;
	default:
		kind = -1;
		break;
	}
	if (kind != -1) {
		return g_missionPlayer->RequestSound(group, kind, position);
	}
	return -1;
}

// Address: 0x000D7EC0
// Status: matching
void CFireKaijin::Draw(unsigned phase) {
	TranslateCoord(&this->owner->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->viewSphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SORTED2:
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		PushMatrix();
		RotateY(this->owner->angles.y + 0x8000);
		this->visibility = g_missionGeometry->GetVisibility(model, &this->viewSphere, 100.0f, 500.0f, 700.0f);
		if (this->visibility == eVISIBILITY_HIDDEN) {
			PopMatrix();
			return;
		}
		if (this->visibility == eVISIBILITY_NEAR) {
			model->flags |= eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags |= eMODELFLAG_OUTLINED;
		} else if (this->visibility == eVISIBILITY_MIDDLE) {
			model->flags |= eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags |= eMODELFLAG_OUTLINED;
		} else {
			model->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
		}
		if (this->owner->flags & FLAG_LIES) {
			g_missionGeometry->DrawTagMarker(this->tag);
		}
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->alphaOverride = this->blink * model->alphaOverride;
		model->stage1VOffset = this->light;
		model->Draw(this->pose1, 0.0f);
		this->models[this->index]->alphaOverride = model->alphaOverride;
		this->models[this->index]->stage1VOffset = this->light;
		this->models[this->index]->DrawAt(model);
		PopMatrix();
		if (this->shadowModel != NULL && (this->visibility == eVISIBILITY_MIDDLE || this->visibility == eVISIBILITY_NEAR)) {
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
			RotateY(g_missionPlayer->lightAngle);
			this->shadowModel->Draw(0, 0);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	}
}

// Address: 0x000D8130
// Status: matching
void CFireKaijin::DrawFreezeCam(unsigned phase) {
	TranslateCoord(&this->owner->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->viewSphere.x, &this->models[0]->wholeMesh->sphere.x);
		this->owner->m_fZ = this->viewSphere.z;
		break;
	case eDRAWPHASE_SORTED2:
		CLayeredModel * model = (CLayeredModel *)this->models[0];
		PushMatrix();
		RotateY(this->owner->angles.y + 0x8000);
		this->visibility = g_missionGeometry->GetVisibility(model, &this->viewSphere, 100.0f, 500.0f, 700.0f);
		if (this->visibility == eVISIBILITY_HIDDEN) {
			PopMatrix();
			return;
		}
		if (this->visibility == eVISIBILITY_NEAR) {
			model->flags |= eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags |= eMODELFLAG_OUTLINED;
		} else if (this->visibility == eVISIBILITY_MIDDLE) {
			model->flags |= eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags |= eMODELFLAG_OUTLINED;
		} else {
			model->flags &= ~eMODELFLAG_OUTLINED;
			this->models[this->index]->flags &= ~eMODELFLAG_OUTLINED;
		}
		model->layerAlpha[0] = this->tagFraction;
		model->layerV[0] = this->tagOffset;
		model->alphaOverride = this->blink * model->alphaOverride;
		model->stage1VOffset = this->light;
		model->Draw(0, 0);
		this->models[this->index]->alphaOverride = model->alphaOverride;
		this->models[this->index]->stage1VOffset = this->light;
		this->models[this->index]->DrawAt(model);
		PopMatrix();
		if (this->shadowModel != NULL && (this->visibility == eVISIBILITY_MIDDLE || this->visibility == eVISIBILITY_NEAR)) {
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
			RotateY(g_missionPlayer->lightAngle);
			this->shadowModel->Draw(0, 0);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	}
}

// Address: 0x000D8350
// Status: matching
// State 8.
void CFireKaijin::LandRight() {
	if (this->animationState != ANIMATION_LAND_RIGHT) {
		this->state = STATE_GET_UP_RIGHT;
	}
}

// Address: 0x000D8370
// Status: matching
// State 10.
void CFireKaijin::LandLeft() {
	if (this->animationState != ANIMATION_LAND_LEFT) {
		this->state = STATE_GET_UP_LEFT;
	}
}

// Address: 0x000D8390
// Status: matching
// State 11: fades the model out and deletes the owner.
void CFireKaijin::FadeOut() {
	if (this->animationState == ANIMATION_HOLD_LAST_FRAME) {
		if (this->fadeLevel > 0.0f) {
			this->fadeLevel -= 0.0055555557f;
			if (this->fadeLevel < 0.0f) {
				this->fadeLevel = 0.0f;
			}
		}
		this->counter++;
		if (this->counter >= 4) {
			this->counter = 0;
			if (this->blinkCount & 1) {
				this->blink = this->fadeLevel;
			} else {
				this->blink = 0.0f;
			}
			this->blinkCount++;
			if (this->blinkCount >= 0x2D) {
				CActBase * owner = this->owner;
				if (owner != NULL) {
					owner->SetDelete(owner);
					owner->SetDeleteChild(owner->m_lpChild);
				}
				this->owner->flags |= eOBJECTFLAG_OVER;
			}
		}
	}
}

// Address: 0x000D8440
// Status: matching
// Finds the point nearest to the player among those the flame is aimed from (targetCount), and goes one point
// toward it, the shorter way along the list.
void CFireKaijin::ChooseNextPoint() {
	float best = 10000.0f;
	UINT nearest = 0;
	for (UINT i = 0; i < this->count; i++) {
		if (this->points[i].targetCount > 0) {
			float distance = DistanceXZ(&g_missionPlayer->playerPosition.x, &this->points[i].position.x);
			if (distance < best) {
				best = distance;
				nearest = i;
			}
		}
	}
	int b = this->current;
	if ((int)nearest != b) {
		int count = this->count;
		float forward = 0.0f;
		float back = 0.0f;
		int f = b;
		for (UINT i = 0; i < this->count; i++) {
			if (f != (int)nearest) {
				forward += this->points[f].length;
				f++;
				if (f >= count) {
					f = 0;
				}
			} else if (forward <= back) {
				this->step = 1;
				break;
			}
			if (b != (int)nearest) {
				b--;
				if (b < 0) {
					b = count - 1;
				}
				back += this->points[b].length;
			} else if (back <= forward) {
				this->step = -1;
				break;
			}
		}
		this->current = this->step + this->current;
	}
	this->nearest = nearest;
	this->owner->target = &this->points[this->current].position;
}

// Address: 0x000D8560
// Status: matching
// Turns the owner towards the point; TRUE when it faces it.
BOOL CFireKaijin::TurnToPoint() {
	this->angle = this->owner->angles.y;
	D3DVECTOR difference;
	vDiff(&difference, this->owner->target, &this->owner->position);
	Angles angles = this->owner->angles;
	g_missionGeometry->TurnTowards(&angles.x, &difference, 0x222);
	this->owner->angles.y = angles.y;
	return this->angle == angles.y;
}

// Address: 0x000D85E0
// Status: matching
// Walks towards the point, faster up to a limit; TRUE when it is near.
BOOL CFireKaijin::WalkToPoint() {
	float distance = DistanceXZ(&this->owner->target->x, &this->position.x);
	if (this->owner->speed < 1.8518518f) {
		this->owner->speed = this->owner->speed + 0.013888889f;
		if (this->owner->speed > 1.8518518f) {
			this->owner->speed = 1.8518518f;
		}
	}
	this->TurnToPoint();
	g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &this->owner->movement.x);
	vAddProd(&this->position, &this->owner->movement,this->owner->speed);
	this->position.y = this->owner->verticalSpeed + this->position.y;
	if (distance > 15.0f) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x000D8690
// Status: matching
// `steps` is declared at the top of the function: declared in the branch, the copy of
// the owner's position loads y and z ahead of the first store (as DropToGround).
// Queues the collision queries of a frame: a box around the step of the owner
// and a sphere around it.
void CFireKaijin::QueueQueries() {
	CMissionObject * owner = this->owner;
	D3DVECTOR steps[2];
	if (!(owner->flags & eOBJECTFLAG_INAIR) && owner->speed == 0.0f && owner->verticalSpeed == 0.0f) {
		this->floor.results.objectResultCnt = 0;
		this->floor.results.stageResultCnt = 0;
		this->around.results.objectResultCnt = 0;
		this->around.results.stageResultCnt = 0;
	} else {
		steps[0] = owner->position;
		steps[0].y += 3.0f;
		steps[1] = this->position;
		steps[1].y -= 1.0f;
		g_collisionManager.PointsBounds(&this->floor.bounds, steps, 2);
		g_collisionManager.addQuery(&this->floor, -1);
	}
	if (this->owner->playerDistance < 80.0f && !(this->owner->flags & FLAG_THROWN)) {
		g_collisionManager.TransformSphereCollider(this->sphereQuery.collider, &g_fireKaijinSphere);
		g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		return;
	}
	if (this->owner->playerDistance < 100.0f) {
		g_collisionManager.TransformSphereCollider(this->sphereQuery.collider, &g_fireKaijinSphere);
	}
	this->sphereQuery.results = NULL;
}

// Address: 0x000D87E0
// Status: matching
// `from` is declared at the top of the function: declared where it is first used, the
// copy of the owner's position into the probe loads y ahead of the first store (as in
// PlaceOnFloor of CRouteWalker)\.
// Drops the owner onto the ground below it (or lets it fall).
void CFireKaijin::DropToGround() {
	D3DVECTOR from;
	CMissionObject * owner = this->owner;
	if (!(owner->flags & eOBJECTFLAG_INAIR) && owner->speed == 0.0f && owner->verticalSpeed == 0.0f) {
		return;
	}
	BOOL onGround = FALSE;
	if (this->floor.results.stageResultCnt > 0 || this->floor.results.objectResultCnt > 0) {
		from = owner->position;
		from.y += 3.0f;
		D3DVECTOR to = this->position;
		to.y -= 1.0f;
		SegmentHits probe;
		if (g_collisionManager.TraceSegment(&this->floor.results, &from, &to, &probe, 0xFFFF, -1)) {
			void * hit;
			if (g_collisionManager.NearestContact(&probe, &hit) == 0) {
				this->position = ((SegmentStageHit *)hit)->point;
				this->groundNormal = ((SegmentStageHit *)hit)->normal;
			} else {
				this->position = ((SegmentObjectHit *)hit)->point;
				this->groundNormal = ((SegmentObjectHit *)hit)->normal;
			}
			onGround = TRUE;
		}
	}
	if (onGround) {
		vDiff(&this->owner->movement,&this->position, &this->owner->position);
		if (!(this->owner->flags & FLAG_THROWN)) {
			this->owner->verticalSpeed = this->owner->movement.y;
		}
		this->owner->flags &= ~eOBJECTFLAG_INAIR;
	} else {
		if (this->owner->verticalSpeed > 0.0f) {
			this->owner->verticalSpeed = 0.0f;
		}
		this->owner->verticalSpeed -= 0.055555556f;
		if (this->owner->verticalSpeed < -1.3888888f) {
			this->owner->verticalSpeed = -1.3888888f;
		}
		this->owner->flags |= eOBJECTFLAG_INAIR;
	}
	this->owner->position = this->position;
}

// Address: 0x000D89D0
// Status: matching
void CFireKaijin::LocateNozzle(D3DVECTOR * out1, D3DVECTOR * out2) {
	PushIdentityMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	this->models[0]->Animate(this->pose1, 0.0f);
	this->models[0]->LoadMeshMatrix(0xF);
	TransformVertex(&out1->x, &g_trailStartOffset.x);
	TransformNormal(&out2->x, &g_downNormal.x);
	PopMatrix();
}

// Address: 0x000D8A40
// Status: matching
CFireKaijin::CFireKaijin(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_FIREKAIJIN, 0, 0);
	this->models = file->models;
	this->animations = file->animations;
	this->index = 1;
	this->viewSphere = this->models[0]->wholeMesh->sphere;
	this->state = STATE_PLACE_AT_START;
	this->lastAnimationState = ANIMATION_STAND;
	this->animationState = ANIMATION_STAND;
	this->animationPhase = eANIMATIONPHASE_START;
	this->frame_walk = 0;
	this->frame_animation = 0;
	this->frame_overlay1 = 0;
	this->frame_blend = 0;
	this->animation = this->animations[0x10];
	this->overlay1 = 0;
	this->blend = 0;
	this->overlay2 = 0;
	this->frame_overlay2 = 0;
	this->flameAction = -1;
	this->pose1 = NewAnimation(this->animations[0], 1);
	this->pose2 = NewAnimation(this->animations[0], 1);
	this->pose3 = NewAnimation(this->animations[0], 1);
	PoseTreeAtTime(this->models[0]->meshes, this->pose1, 0, this->animation, 0.0f);
	memset(&this->floor, 0, sizeof(this->floor));
	this->floor.mask = 0x41B;
	memset(&this->around, 0, sizeof(this->around));
	this->around.mask = 0x824;
	this->sphereRadius = 3.0f;
	this->sphereQuery.collider = g_collisionManager.createColliderSphere(&g_fireKaijinSphere);
	this->sphereQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->sphereQuery.results = NULL;
	if (owner->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_fireKaijinTag, -1, -1, TRUE, 6.0f, 2, owner->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
		this->point = g_pointRegistry.AddPoint(1, FALSE, -1, -1);
	} else {
		this->tag = -1;
		this->point = -1;
	}
	this->releasePoint = 0;
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	EnemyFile * shadowModel = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0);
	if (shadowModel != NULL) {
		this->shadowModel = shadowModel->models[0];
	} else {
		this->shadowModel = NULL;
	}
	this->handle = -1;
}

// Address: 0x000D8CA0
// Status: matching
CFireKaijin::~CFireKaijin() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->DeleteEffect(this->effectHandle);
	}
	this->owner->StopSoundHandle(&this->handle);
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->sphereQuery.collider != NULL) {
		g_collisionManager.freeCollider(this->sphereQuery.collider);
	}
	FreeAnimation(this->pose1);
	FreeAnimation(this->pose2);
	FreeAnimation(this->pose3);
}

// Address: 0x000D8D80
// Status: matching
void CFireKaijin::Update() {
	(this->*g_fireKaijinStates[this->state])();
	this->UpdateAnimation();
	this->lastOwnerPosition = this->owner->position;
	this->angle = this->owner->angles.y;
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	this->QueueQueries();
	if (this->tag != -1) {
		UINT flags = this->owner->flags;
		if (!(flags & eOBJECTFLAG_WAITS)) {
			if ((flags & FLAG_LIES) && this->owner->playerDistance < 100.0f) {
				g_lpTagManager.SetTagActive(this->tag, TRUE);
				g_missionGeometry->RefreshTagPosition(this->tag);
			} else {
				g_lpTagManager.SetTagActive(this->tag, FALSE);
			}
		}
	}
	PopMatrix();
	if (this->animationState == ANIMATION_WALK) {
		if (this->owner->IsSoundHandlePlaying(this->handle)) {
			this->owner->MoveSoundHandle(this->handle, &this->owner->position);
		} else {
			this->handle = this->owner->RunCallback(eENEMYSOUND_WALK, &this->owner->position);
		}
	} else {
		this->owner->StopSoundHandle(&this->handle);
	}
}

// Address: 0x000D8E90
// Status: matching
void CFireKaijin::LateUpdate() {
	this->DropToGround();
	if (!(this->owner->flags & eOBJECTFLAG_BEATEN)) {
		if (g_missionGeometry->UpdateTag(&this->tag, &this->tagOffset, &this->tagFraction)) {
			this->owner->flags |= eOBJECTFLAG_BEATEN;
			this->owner->flags &= ~(FLAG_THROWN | FLAG_LIES);
			this->state = STATE_FADE_OUT;
		this->animationState = ANIMATION_TAGGED;
			this->owner->CountDefeated(1);
			CFlameJet * action = (CFlameJet *)g_lpActMan->GetAction((eACTID)this->flameAction);
			if (action != NULL) {
				action->Stop();
				this->flameAction = -1;
			}
			this->releasePoint = 1;
			CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (effects != NULL) {
				effects->DeleteEffect(this->effectHandle);
			}
			this->owner->RunCallback(eENEMYSOUND_BEATEN, &this->owner->position);
		} else {
			AddMapObject(this->owner->kind, &this->owner->position);
		}
		if (this->point != -1) {
			PushMatrix();
			TranslateCoord(&this->owner->position.x);
			this->models[0]->Animate(this->pose1, 0.0f);
			this->models[0]->LoadMeshMatrix(9);
			D3DVECTOR vertex;
			TransformVertex(&vertex.x, NULL);
			PopMatrix();
			g_pointRegistry.SetPointPosition(this->point, &vertex);
		}
		if (this->flameOn == 0) {
			D3DVECTOR a;
			D3DVECTOR b;
			this->LocateNozzle(&a, &b);
			CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (effects != NULL) {
				effects->SetPosition(this->effectHandle, &a);
				effects->SetDirection(this->effectHandle, &b);
			}
		}
	}
}

// Address: 0x000D9040
// Status: matching
// State 0: puts the owner at its start and finds the first point.
void CFireKaijin::PlaceAtStart() {
	this->position = this->owner->home;
	this->owner->position = this->owner->home;
	this->owner->verticalSpeed = 0.0f;
	this->owner->speed = 0.0f;
	this->owner->angles = this->owner->homeAngles;
	this->owner->timer = 0;
	this->owner->flags = 0;
	this->pickupSpawned = 0;
	this->counter = 0;
	this->state = STATE_WALK_TO_STOP;
	this->lastAnimationState = ANIMATION_STAND;
	this->animationState = ANIMATION_STAND;
	this->releasePoint = 0;
	this->blinkCount = 0;
	this->blink = 1.0f;
	this->fadeLevel = 1.0f;
	this->current = 0;
	this->ChooseNextPoint();
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		this->effectHandle = effects->CreateEffect(eEFFECT_FIREKAIJIN, NULL, NULL);
	}
	this->flameOn = 0;
	this->light = g_lightStack.LightValue(&this->owner->position, -1);
}

// Address: 0x000D9140
// Status: matching
// State 7.
void CFireKaijin::FlyRight() {
	CMissionObject * owner = this->owner;
	this->position.y = owner->verticalSpeed + this->position.y;
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_RIGHT;
		this->animationState = ANIMATION_LAND_RIGHT;
		owner->flags |= FLAG_LIES;
		this->owner->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->owner->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000D91B0
// Status: matching
// State 9.
void CFireKaijin::FlyLeft() {
	CMissionObject * owner = this->owner;
	this->position.y = owner->verticalSpeed + this->position.y;
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_LEFT;
		this->animationState = ANIMATION_LAND_LEFT;
		owner->flags |= FLAG_LIES;
		this->owner->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->owner->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000D9430
// Status: matching
// State 1: walks to the nearest point and stops there.
void CFireKaijin::WalkToStop() {
	int previous;
	if (this->WalkToPoint()) {
		previous = this->current;
		this->ChooseNextPoint();
		if (previous == (int)this->nearest) {
			this->state = STATE_AIM_FLAME;
			this->targetIndex = 0;
			this->animationState = ANIMATION_RAISE;
			this->owner->speed = 0;
			D3DVECTOR point = this->owner->position;
			point.y += 8.6f;
			D3DVECTOR difference;
			vDiff(&difference, this->owner->target, &point);
			this->aimPitch = ATan(difference.y, FSqrt(difference.x * difference.x + difference.z * difference.z));
			this->owner->RunCallback(eENEMYSOUND_RAISE, &this->owner->position);
		}
	}
	this->ReactToBodyHit();
}

// Address: 0x000D9500
// Status: matching
// State 2: turns towards the place of the stop; when it faces it, makes the
// effect (and the sounds) and goes on to state 3.
void CFireKaijin::AimFlame() {
	this->owner->target = &this->points[this->nearest].targets[this->targetIndex];
	if (this->TurnToPoint() && this->animationPhase == eANIMATIONPHASE_OVER) {
		D3DVECTOR a;
		D3DVECTOR b;
		this->state = STATE_SPRAY_FLAME;
		this->animationState = ANIMATION_SPRAY;
		this->counter = 0;
		this->LocateNozzle(&a, &b);
		CActBase * old = g_lpActMan->GetAction((eACTID)this->flameAction);
		if (old != NULL) {
			old->SetDelete(old);
			old->SetDeleteChild(old->m_lpChild);
		}
		this->flameAction = MakeFlameJet(&a, &b);
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->SetEmissionStopped(this->effectHandle, 1);
		}
		this->flameOn = 1;
		this->owner->RunCallback(eENEMYSOUND_ATTACK, &this->owner->position);
		this->owner->RunCallback(eENEMYSOUND_SHOT, &a);
	}
	this->ReactToBodyHit();
}

// Address: 0x000D9610
// Status: matching
// State 3.
void CFireKaijin::SprayFlame() {
	CFlameJet * action = (CFlameJet *)g_lpActMan->GetAction((eACTID)this->flameAction);
	if (action != NULL) {
		D3DVECTOR a;
		D3DVECTOR b;
		this->LocateNozzle(&a, &b);
		action->SetNextEffect(&a, &b);
		this->ReactToBodyHit();
		return;
	}
	if (this->flameOn != 0) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->SetEmissionStopped(this->effectHandle, 0);
		}
		this->flameOn = 0;
	}
	this->counter++;
	if (this->counter > 0) {
		this->state = STATE_LOWER_FLAME;
		this->animationState = ANIMATION_LOWER;
		this->counter = 0;
	}
	this->flameAction = -1;
	this->ReactToBodyHit();
}

// Address: 0x000D96D0
// Status: matching
// State 4.
void CFireKaijin::LowerFlame() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->targetIndex++;
		if (this->targetIndex < this->points[this->nearest].targetCount) {
			this->state = STATE_AIM_FLAME;
			return;
		}
		this->state = STATE_WALK_TO_STOP;
		this->animationState = ANIMATION_STAND;
		this->ChooseNextPoint();
		this->ReactToBodyHit();
	}
}

// Address: 0x000D9730
// Status: matching
// State 5.
void CFireKaijin::GetUpLeft() {
	this->owner->flags &= ~FLAG_THROWN;
	CMissionObject * owner = this->owner;
	this->position.y = owner->verticalSpeed + this->position.y;
	if (this->animationState != ANIMATION_GET_UP_LEFT) {
		this->state = STATE_WALK_TO_STOP;
		this->animationState = ANIMATION_STAND;
		owner->flags &= ~FLAG_LIES;
	}
	this->ReactToBodyHit();
}

// Address: 0x000D9780
// Status: matching
// State 6.
void CFireKaijin::GetUpRight() {
	this->owner->flags &= ~FLAG_THROWN;
	CMissionObject * owner = this->owner;
	this->position.y = owner->verticalSpeed + this->position.y;
	if (this->animationState != ANIMATION_GET_UP_RIGHT) {
		this->state = STATE_WALK_TO_STOP;
		this->animationState = ANIMATION_STAND;
		owner->flags &= ~FLAG_LIES;
	}
	this->ReactToBodyHit();
}
// Address: 0x000D9220
// Status: matching
// The side of the fall is the sign of cross.y.
// When the player touches the body: a slow player pushes the owner aside, a fast one starts the state of a fall.
void CFireKaijin::ReactToBodyHit() {
	ColliderResult * contact = this->sphereQuery.results;
	if (contact == NULL) {
		return;
	}
	do {
		if (contact->otherType == eCOLLIDERTYPE_PLAYER) {
			goto found;
		}
		contact = contact->next;
	} while (contact != NULL);
	return;
found:
	g_missionGeometry->ReflectContact(&this->direction, contact, 0.0f, 1.0f);
	BOOL push = TRUE;
	if (!(this->direction.x == 0.0f && this->direction.z == 0.0f)) {
		this->direction.y = 0.0f;
		vNormalized(&this->direction, &this->direction);
		push = !(g_missionPlayer->playerSpeed > 1.3888888f);
	}
	if (push) {
		vProd(&this->direction, &contact->normal, -contact->depth);
		this->position.x = this->direction.x + this->position.x;
		this->position.z = this->direction.z + this->position.z;
		this->owner->flags |= eOBJECTFLAG_INAIR;
		return;
	}
	this->owner->speed = 0.0f;
	D3DVECTOR cross;
	vVecProd(&cross, &this->owner->movement, &this->direction);
	int state;
	if (cross.y >= 0.0f) {
		this->owner->verticalSpeed = 0.9259259f;
		state = 7;
	} else {
		this->owner->verticalSpeed = 0.9259259f;
		state = 9;
	}
	this->state = state;
	this->animationState = state;
	this->owner->flags &= ~FLAG_LIES;
	this->owner->flags |= FLAG_THROWN;
	CFlameJet * action = (CFlameJet *)g_lpActMan->GetAction((eACTID)this->flameAction);
	if (action != NULL) {
		action->Stop();
		this->flameAction = -1;
	}
	this->owner->RunCallback(eENEMYSOUND_HIT, &this->owner->position);
}

// Address: 0x000D9390
// Status: matching
void __cdecl MakeFireKaijin(CMissionObject * owner, MissionRecord * record) {
	CFireKaijin * machine = new CFireKaijin(owner);
	owner->m_ActFlag = (eACTFLAG)(owner->m_ActFlag | eACTFLAG_SORTED2);
	machine->owner = owner;
	machine->points = (RoutePoint *)record->data;
	machine->count = record->count;
	owner->walker = machine;
	owner->callback = PlayFireKaijinSound;
}

// Address: 0x000D9410
// Status: matching
// CFireKaijin::`scalar_deleting_destructor', generated with the vtable.

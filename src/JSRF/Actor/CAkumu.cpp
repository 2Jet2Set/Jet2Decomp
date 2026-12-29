/* JSRF Decompilation: JSRF/Actor/CAkumu.cpp
Object 0x000CD8B0-0x000CFA8D: the state machine CAkumu (vtable
0x001CE3A0) of a mission object that is drawn from a model, with the callback
that the factory 0x000CF9C0 installs in the mission object (0x000CD8B0, first
in the object).

The whole object is written. The constructor 0x000CE9D0 and the destructor
0x000CEC70 are the first vtable-storing functions of the class; the scalar
deleting destructor 0x000CFA70 is the compiler's. 0x000CED90 calls 0x000D0A80,
PoseModel, which the next object defines with the animation states.
*/

#include "CAkumu.hpp"
#include "../Files/Files.hpp"

// Address: 0x000CD8B0
// Status: matching
// What the mission object asks of the sounds by the kind of the request.
int __cdecl PlayAkumuSound(int kind, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(0x13);
	int variant = -1;
	switch (kind) {
	case eENEMYSOUND_NOTICE:
		variant = (int)(g_missionPlayer->random->get() * 2.0f);
		break;
	case eENEMYSOUND_TRAILSTART:
		variant = 2;
		break;
	case eENEMYSOUND_BLASTSTART:
		variant = 3;
		break;
	case eENEMYSOUND_BLAST:
		variant = 4;
		break;
	case eENEMYSOUND_TRAIL:
	case eENEMYSOUND_PUNCH:
		variant = 5;
		break;
	case 14:
		variant = 6;
		break;
	case eENEMYSOUND_REST:
		variant = 7;
		break;
	case eENEMYSOUND_RAMMEDONCE:
		variant = 8;
		break;
	case eENEMYSOUND_RAMMEDTWICE:
		variant = 9;
		break;
	case eENEMYSOUND_TAGGED1:
		variant = 10;
		break;
	case eENEMYSOUND_TAGGED2:
		variant = 11;
		break;
	case 73:
		variant = 12;
		break;
	case eENEMYSOUND_BEATEN:
		variant = 13;
		break;
	}
	if (variant != -1) {
		return g_missionPlayer->RequestSound(group, variant, position);
	}
	return -1;
}

// Address: 0x000CDAC0
// Status: matching
// Slot 1: checks the tag, plays the voice at a tenth, four tenths and seven tenths of it, and moves the point and the effect of the head.
void CAkumu::LateUpdate() {
	if (this->owner->flags & FLAG_PAINTED) {
		return;
	}
	if (g_missionGeometry->UpdateTag(&this->tag, &this->tagOffset, &this->tagFraction)) {
		this->owner->flags |= FLAG_PAINTED;
		this->state = STATE_TAGGED;
		this->counter = 0;
		this->owner->CountDefeated(1);
		this->releasePoint = 1;
	} else {
		AddMapObject(this->owner->kind, &this->owner->position);
		if (this->tagFraction > 0.7f && this->tagStage < 3) {
			this->tagStage++;
			this->soundHandle = this->owner->RunCallback(eENEMYSOUND_TAGGED1, &this->owner->position);
		} else if (this->tagFraction > 0.4f && this->tagStage < 2) {
			this->tagStage++;
			this->owner->RunCallback(eENEMYSOUND_TAGGED2, &this->owner->position);
		} else if (this->tagFraction > 0.1f && this->tagStage < 1) {
			this->tagStage++;
			this->owner->RunCallback(eENEMYSOUND_TAGGED1, &this->owner->position);
		}
	}
	if (this->point != -1) {
		PushMatrix();
		TranslateCoord(&this->owner->position.x);
		RotateY(this->owner->angles.y + 0x8000);
		ProportionalScale(2.0f);
		this->models[0]->Animate(this->pose1, 0.0f);
		this->models[0]->LoadMeshMatrix(9);
		D3DVECTOR place;
		TransformVertex(&place.x, NULL);
		PopMatrix();
		g_pointRegistry.SetPointPosition(this->point, &place);
	}
	if (this->headEffect >= 0) {
		D3DVECTOR direction;
		D3DVECTOR place;
		direction.x = 0.0f;
		direction.y = 0.0f;
		direction.z = -1.0f;
		PushMatrix();
		this->models[0]->LoadMeshMatrix(8);
		TransformVertex(&place.x, &g_headOffset.x);
		TransformNormal(&direction.x, &direction.x);
		PopMatrix();
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			manager->SetPosition(this->headEffect, &place);
			manager->SetDirection(this->headEffect, &direction);
		}
	}
}

// Address: 0x000CDCF0
// Status: matching
// Slot 2: draws the model and its parts; the argument is the pass (0 for the
// body, 0x11 and 0x12 for the one part that the others draw after).
void CAkumu::Draw(unsigned phase) {
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	ProportionalScale(2.0f);
	if (phase != eDRAWPHASE_OPAQUE1) {
		if (phase > eDRAWPHASE_SHADOWDECR1 && phase <= eDRAWPHASE_SHADOWDECR2) {
			CModel * model;
			if (this->hits == 0) {
				model = this->models[0];
			} else if (this->hits == 1) {
				model = this->models[1];
			} else {
				model = this->models[2];
			}
			this->models[3]->DrawAt(model);
		}
	} else {
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		CModel * model;
		if (this->hits == 0) {
			model = this->models[0];
		} else if (this->hits == 1) {
			model = this->models[1];
		} else {
			model = this->models[2];
			((CLayeredModel *)model)->layerAlpha[0] = this->tagFraction;
			((CLayeredModel *)model)->layerV[0] = this->tagOffset;
		}
		model->stage1VOffset = this->light;
		model->Draw(this->pose1, 0.0f);
		this->face->stage1VOffset = this->light;
		this->face->DrawAt(model);
		if (this->state != STATE_PUNCH) {
			this->models[8]->stage1VOffset = this->light;
			this->models[9]->stage1VOffset = this->light;
			this->models[8]->DrawAt(model);
			this->models[9]->DrawAt(model);
		} else {
			this->models[10]->stage1VOffset = this->light;
			this->models[11]->stage1VOffset = this->light;
			this->models[10]->DrawAt(model);
			this->models[11]->DrawAt(model);
		}
		if (this->hits >= 2) {
			model->LoadMeshMatrix(8);
			g_missionGeometry->DrawTagMarker(this->tag);
		}
		PopMatrix();
		this->cloth1->DrawModel();
		this->cloth2->DrawModel();
		PushMatrix();
	}
}

// Address: 0x000CDE90
// Status: matching
// Slot 3: as slot 2, for the pass that the sounds and the tag do not need.
void CAkumu::DrawFreezeCam(unsigned phase) {
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	ProportionalScale(2.0f);
	if (phase != eDRAWPHASE_OPAQUE1) {
		if (phase > eDRAWPHASE_SHADOWDECR1 && phase <= eDRAWPHASE_SHADOWDECR2) {
			this->models[3]->DrawAt(this->models[0]);
		}
	} else {
		CModel * model;
		if (this->hits == 0) {
			model = this->models[0];
		} else if (this->hits == 1) {
			model = this->models[1];
		} else {
			model = this->models[2];
			((CLayeredModel *)model)->layerAlpha[0] = this->tagFraction;
			((CLayeredModel *)model)->layerV[0] = this->tagOffset;
		}
		model->stage1VOffset = this->light;
		model->Draw(0, 0);
		this->face->stage1VOffset = this->light;
		this->face->DrawAt(model);
		if (this->state != STATE_PUNCH) {
			this->models[8]->stage1VOffset = this->light;
			this->models[9]->stage1VOffset = this->light;
			this->models[8]->DrawAt(model);
			this->models[9]->DrawAt(model);
		} else {
			this->models[10]->stage1VOffset = this->light;
			this->models[11]->stage1VOffset = this->light;
			this->models[10]->DrawAt(model);
			this->models[11]->DrawAt(model);
		}
		PopMatrix();
		this->cloth1->DrawModel();
		this->cloth2->DrawModel();
		PushMatrix();
	}
}

// Address: 0x000CDFC0
// Status: matching
// State 0: starts the state machine.
void CAkumu::Start() {
	this->owner->speed = 0;
	this->owner->timer = 0;
	this->owner->flags = 0;
	this->counter = 0;
	this->state = STATE_WAIT_FOR_PLAYER;
	this->releasePoint = 0;
	this->hits = 0;
	this->headEffect = -1;
	this->light = g_lightStack.LightValue(&this->owner->position, -1);
}

// Address: 0x000CE010
// Status: matching
// State 6: places the two effects on the hands, goes to state 4 when the animation has ended.
void CAkumu::Punch() {
	D3DVECTOR place;
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	ProportionalScale(2.0f);
	this->models[0]->Animate(this->pose1, 0.0f);
	this->models[0]->LoadMeshMatrix(0xF);
	TranslateY(-5.0f);
	TransformVertex(&place.x, NULL);
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager) {
		manager->SetPosition(this->handEffectA, &place);
	}
	this->models[0]->LoadMeshMatrix(0x13);
	TranslateY(-5.0f);
	TransformVertex(&place.x, NULL);
	manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager) {
		manager->SetPosition(this->handEffectB, &place);
	}
	PopMatrix();
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_CHASE_PLAYER;
		this->animationState = ANIMATION_WALK;
	}
}

// Address: 0x000CE110
// Status: matching
// State 13: counts the frames of the effect and stops it; goes to state 14 when
// the action named by the field at 0x128 is gone.
void CAkumu::FireBlast() {
	if (this->hits > 0) {
		this->counter++;
		if (this->counter > 0xB4) {
			this->hits = 0;
			if (this->headEffect >= 0) {
				CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (manager) {
					manager->DeleteEffect(this->headEffect);
				}
				this->headEffect = -1;
			}
		}
	}
	if (g_lpActMan->GetAction(this->blastId) == NULL) {
		this->state = STATE_REST;
		this->animationState = ANIMATION_REST;
		this->counter = 0;
	}
}

// Address: 0x000CE1A0
// Status: matching
// State 19: waits 120 frames, then goes to state 16.
void CAkumu::LieForward() {
	if (++this->counter > 0x78) {
		this->state = STATE_GET_UP_FORWARD;
		this->animationState = ANIMATION_GET_UP_FORWARD;
		this->owner->flags &= ~FLAG_THROWN;
		this->counter = 0;
	}
}

// Address: 0x000CE1E0
// Status: matching
// State 22: waits 120 frames, then goes to state 15.
void CAkumu::LieBackward() {
	if (++this->counter > 0x78) {
		this->state = STATE_GET_UP_BACKWARD;
		this->animationState = ANIMATION_GET_UP_BACKWARD;
		this->owner->flags &= ~FLAG_THROWN;
		this->counter = 0;
	}
}

// Address: 0x000CE220
// Status: matching
// States 21 and 24 (the table has this address twice): goes to state 19 when the animation has ended.
void CAkumu::LandForward() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_FORWARD;
		this->counter = 0;
	}
}

// Address: 0x000CE240
// Status: matching
// States 18 and 26 (the table has this address twice): goes to state 22 when the animation has ended.
void CAkumu::LandBackward() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_BACKWARD;
		this->counter = 0;
	}
}

// Address: 0x000CE260
// Status: matching
// State 27: stops the effect and goes to state 28.
void CAkumu::Tagged() {
	this->state = STATE_VANISH;
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager) {
		manager->DeleteEffect(this->headEffect);
	}
	this->headEffect = -1;
}

// Address: 0x000CE2A0
// Status: matching
// State 28: after 60 frames marks the owner beaten and gone.
void CAkumu::Vanish() {
	if (!(this->owner->flags & eOBJECTFLAG_BEATEN)) {
		if (++this->counter > 0x3C) {
			this->owner->flags |= eOBJECTFLAG_BEATEN | eOBJECTFLAG_OVER;
		}
	}
}

// Address: 0x000CE2D0
// Status: matching
// What the object does when the player has touched it: turns the touch into
// a direction (state 0x11, 0x14, 0x17 or 0x19 by the normal of the contact),
// starts the effect and the sound of the hit, and returns TRUE; FALSE when
// nothing touched it or the player has no boost.
BOOL CAkumu::ReactToBoostTouch() {
	if (this->body.results != NULL) {
		CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
		if (player != NULL && player->boostTimer > 0) {
			this->hits++;
			this->owner->flags |= FLAG_THROWN;
			vNegate(&this->pushDirection, &this->body.results->normal);
			g_missionGeometry->NudgeDirection(&g_missionPlayer->moveVector, &this->pushDirection);
			D3DVECTOR * normal = &this->body.results->normal;
			D3DVECTOR forward;
			D3DVECTOR place;
			forward.x = 0.0f;
			forward.y = 0.0f;
			forward.z = 1.0f;
			PushIdentityMatrix();
			RotateY(this->owner->angles.y);
			TransformNormal(&forward.x, &forward.x);
			PopMatrix();
			float dot = vDot(&forward, normal);
			if (dot >= 0.707f) {
				this->state = STATE_FLY_BACKWARD;
				this->animationState = ANIMATION_FLY_BACKWARD;
			} else if (dot <= -0.707f) {
				this->state = STATE_FLY_FORWARD;
				this->animationState = ANIMATION_FLY_FORWARD;
			} else {
				vVecProd(&forward, normal, &forward);
				if (forward.y >= 0.0f) {
					this->state = STATE_FLY_RIGHT;
					this->animationState = ANIMATION_FLY_RIGHT;
				} else {
					this->state = STATE_FLY_LEFT;
					this->animationState = ANIMATION_FLY_LEFT;
				}
			}
			this->owner->speed = 2.3148148f;
			this->owner->verticalSpeed = 0.9259259f;
			PushMatrix();
			TranslateCoord(&this->owner->position.x);
			ProportionalScale(2.0f);
			this->models[0]->Animate(this->pose1, 0.0f);
			this->models[0]->LoadMeshMatrix(8);
			TransformVertex(&place.x, &g_headOffset.x);
			PopMatrix();
			CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (manager) {
				manager->CreateEffect(eEFFECT_AKUMUHIT, &place, NULL);
			}
			if (this->hits == 1) {
				if (this->headEffect >= 0) {
					manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
					if (manager) {
						manager->DeleteEffect(this->headEffect);
					}
				}
				manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (manager) {
					this->headEffect = manager->CreateEffect(eEFFECT_AKUMUHITONCE, &place, NULL);
				}
				this->owner->RunCallback(eENEMYSOUND_RAMMEDONCE, &place);
				return TRUE;
			}
			if (this->hits == 2) {
				if (this->headEffect >= 0) {
					manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
					if (manager) {
						manager->DeleteEffect(this->headEffect);
					}
				}
				manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (manager) {
					this->headEffect = manager->CreateEffect(eEFFECT_AKUMUHITTWICE, &place, NULL);
				}
				this->owner->RunCallback(eENEMYSOUND_RAMMEDTWICE, &place);
			}
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x000CE5A0
// Status: matching
// Sets the colliders of the body (and of the hands in states 5 and 6) from the
// model and offers them to the collision manager; the body's mask depends on
// whether the player has a boost.
void CAkumu::UpdateColliders() {
	UINT flags = this->owner->flags;
	if ((flags & FLAG_NOTICED) && !(flags & FLAG_THROWN)) {
		CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
		// The boost test in a local puts the no-boost block first, as in the original.
		int hasBoost = player != NULL && player->boostTimer > 0;
		if (!hasBoost) {
			this->body.mask1 = 1 << eCOLLIDERTYPE_SLAM;
			this->body.collider->parts[0].type = eCOLLIDERTYPE_SLAM;
			this->body.collider->parts[1].type = eCOLLIDERTYPE_SLAM;
		} else {
			this->body.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
			this->body.collider->parts[0].type = eCOLLIDERTYPE_ENEMY;
			this->body.collider->parts[1].type = eCOLLIDERTYPE_ENEMY;
		}
		g_collisionManager.TransformSphereCollider(this->body.collider, &g_bodySphere);
		g_collisionManager.addColliderSphereQuery(&this->body);
		if (this->state == STATE_PUNCH || this->state == STATE_WIND_UP_PUNCH) {
			PushMatrix();
			this->models[0]->LoadMeshMatrix(0xF);
			g_collisionManager.TransformSphereCollider(this->handL.collider, &g_handSphere);
			this->models[0]->LoadMeshMatrix(0x13);
			g_collisionManager.TransformSphereCollider(this->handR.collider, &g_handSphere);
			PopMatrix();
			if (this->state == STATE_PUNCH) {
				g_collisionManager.addColliderSphereQuery(&this->handL);
				g_collisionManager.addColliderSphereQuery(&this->handR);
			}
		}
	} else {
		this->body.results = NULL;
	}
}

// Address: 0x000CE6F0
// Status: matching
// Turns the object toward the point, by at most 0x222 per frame.
void CAkumu::TurnToward(D3DVECTOR * target) {
	D3DVECTOR direction;
	int angles[3];
	vDiff(&direction, target, &this->owner->position);
	g_missionGeometry->TurnTowards(angles, &direction, 0x8000);
	this->owner->angles.y = g_missionGeometry->MoveAngleTowards(this->owner->angles.y, angles[1], 0x222);
	g_missionGeometry->AngleDifference(angles[1], this->angle);
}

// Address: 0x000CE770
// Status: matching
// Moves the object toward the point, speeding up to 1.5277778, and returns
// the distance that is left; it never leaves the player more than 200 units
// from where it was made.
float CAkumu::MoveTowardPoint(D3DVECTOR * target) {
	D3DVECTOR forward;
	D3DVECTOR next;
	forward.x = 0.0f;
	forward.y = 0.0f;
	forward.z = 1.0f;
	next = this->owner->position;
	this->owner->speed += 0.027777778f;
	if (this->owner->speed > 1.5277778f) {
		this->owner->speed = 1.5277778f;
	}
	this->TurnToward(target);
	PushIdentityMatrix();
	RotateY(this->owner->angles.y);
	TransformNormal(&forward.x, &forward.x);
	PopMatrix();
	vAddProd(&next, &forward, this->owner->speed);
	vDiff(&forward, &next, &this->owner->home);
	if (vNormalizedEx(&forward, &forward) > 200.0f) {
		this->owner->position = this->owner->home;
		vAddProd(&this->owner->position, &forward, 200.0f);
	} else {
		this->owner->position = next;
	}
	return DistanceXZ((float *)target, (float *)&this->owner->position);
}

// Address: 0x000CE8B0
// Status: matching
// Moves the object by its speed and its fall, never below the height at which
// it was made, and keeps it within 200 units of that place.
void CAkumu::StepWithFall() {
	D3DVECTOR target = this->owner->position;
	D3DVECTOR direction;
	target.x += this->pushDirection.x * this->owner->speed;
	target.y += this->owner->verticalSpeed;
	target.z += this->pushDirection.z * this->owner->speed;
	if (target.y > this->owner->home.y) {
		this->owner->verticalSpeed -= 0.027777778f;
		this->owner->flags |= eOBJECTFLAG_INAIR;
	} else {
		target.y = this->owner->home.y;
		this->owner->flags &= ~eOBJECTFLAG_INAIR;
	}
	vDiff(&direction, &target, &this->owner->home);
	direction.y = 0.0f;
	if (vNormalizedEx(&direction, &direction) > 200.0f) {
		this->owner->position = this->owner->home;
		vAddProd(&this->owner->position, &direction, 200.0f);
		this->owner->position.y = target.y;
	} else {
		this->owner->position = target;
	}
}

// Address: 0x000CE9D0
// Status: matching
// Takes the models of its file, makes the two cloths from the models 12 and 13, the two motions, the three
// colliders, the tag and the point of the sounds.
CAkumu::CAkumu(CMissionObject * owner) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_AKUMU, 0, 0);
	this->models = file->models;
	this->face = this->models[4];
	CShadowModel * shadow = (CShadowModel *)this->models[3];
	shadow->shadowLength = 100.0f;
	shadow->shadowOffset = 1.0f;
	this->cloth1 = new CClothGrid(this->models[12]);
	this->cloth1->MakeGrid();
	this->cloth1->gravity = 0;
	this->cloth1->velocityScale = 0.6f;
	this->cloth1->anchorPull = 0.08f;
	this->cloth1->windStrength = 0;
	this->cloth1->wobbleStrength = 0;
	this->cloth2 = new CClothGrid(this->models[13]);
	this->cloth2->MakeGrid();
	this->cloth2->gravity = 0;
	this->cloth2->velocityScale = 0.6f;
	this->cloth2->anchorPull = 0.04f;
	this->cloth2->windStrength = 0;
	this->cloth2->wobbleStrength = 0;
	this->animations = file->animations;
	this->state = STATE_START;
	this->previousAnimationState = 0;
	this->animationState = ANIMATION_STAND;
	this->animationPhase = eANIMATIONPHASE_START;
	this->approachFrame = 0;
	this->frame = 0;
	this->overlayFrame = 0;
	this->blendFrame = 0;
	Motion ** animations = this->animations;
	this->currentAnimation = animations[0];
	this->overlay = 0;
	this->blend = 0;
	this->usePose2 = 1;
	this->sequenceIndex = 0;
	this->pose1 = NewAnimation(animations[0], 1);
	this->pose2 = NewAnimation(this->animations[0], 1);
	PoseTreeAtTime(this->models[0]->meshes, this->pose1, 0, this->currentAnimation, 0.0f);
	this->body.collider = g_collisionManager.createColliderSphere(&g_bodySphere);
	this->body.mask1 = 1 << eCOLLIDERTYPE_SLAM;
	this->body.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->body.results = NULL;
	this->handL.collider = g_collisionManager.createColliderSphere(&g_handSphere);
	this->handL.mask1 = 1 << eCOLLIDERTYPE_SLAM;
	this->handL.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->handL.results = NULL;
	this->handR.collider = g_collisionManager.createColliderSphere(&g_handSphere);
	this->handR.mask1 = 1 << eCOLLIDERTYPE_SLAM;
	this->handR.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->handR.results = NULL;
	this->tag = g_lpTagManager.AddTag(&g_akumuTag, -1, -1, 1, 7.0f, 2, owner->m_ActID, -1);
	g_lpTagManager.SetTagActive(this->tag, 0);
	this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, 0, -1, -1);
	this->releasePoint = 0;
	this->tagFraction = 0;
	this->tagOffset = 0;
	this->trailId = -1;
	this->soundHandle = -1;
	this->tagStage = 0;
}

// Address: 0x002163D8
static TagMarkSource g_akumuTagMark = {
	{ {
		{ -30.0f, -18.226965f, -39.858143f },
		{ -30.0f, 21.773045f, -39.858143f },
		{ 30.0f, 21.773045f, -39.858143f },
		{ 30.0f, -18.226965f, -39.858143f },
		{ -30.0f, -18.226965f, 0.141845f },
		{ 30.0f, -18.226965f, -39.858143f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f }
	} },
	{ 0.0f, 12.080169f, -2.320136f },
	{ 0.0f, 3.680262f, -5.760337f }
};

// Address: 0x00216480
TagData g_akumuTag = {
	{ {
		{ -30.0f, -18.226965f, -39.858143f },
		{ -30.0f, 21.773045f, -39.858143f },
		{ 30.0f, 21.773045f, -39.858143f },
		{ 30.0f, -18.226965f, -39.858143f },
		{ -30.0f, -18.226965f, 0.141845f },
		{ 30.0f, -18.226965f, -39.858143f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f }
	} },
	{ 0.0f, 12.080169f, -2.320136f },
	&g_akumuTagMark, 1,
	eTAGTYPE_SS, 0, NULL, NULL, NULL
};

// Address: 0x00216538
ColliderSpherePart g_bodySphereParts[2] = {
	{ { 0.0f, 28.0f, 0.0f, 8.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_SLAM, eENEMY_AKUMU },
	{ { 0.0f, 8.0f, 0.0f, 8.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_SLAM, eENEMY_AKUMU }
};

extern ColliderSpherePart g_bodySphereParts[2];
// Address: 0x00216580
ColliderSphere g_bodySphere = { g_bodySphereParts, 2, { { 0.0f, 18.0f, 0.0f, 18.0f } } };

// Address: 0x00216598
ColliderSpherePart g_handSphereParts[1] = {
	{ { 0.0f, -5.0f, 0.0f, 5.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_SLAM, eENEMY_AKUMU }
};

extern ColliderSpherePart g_handSphereParts[1];
// Address: 0x002165BC
ColliderSphere g_handSphere = { g_handSphereParts, 1, { { 0.0f, -5.0f, 0.0f, 5.0f } } };

// Address: 0x002165D4
D3DVECTOR g_headOffset = { 0.0f, 0.16f, -3.15f };

extern D3DVECTOR g_beamOffset;
// Address: 0x002165E0
D3DVECTOR g_beamOffset = { -0.002f, 0.506f, -0.9143f };

// The states by their number (the field at 0x08). The table lists the address
// of 0x000CE220 and of 0x000CE240 twice: the linker folded the identical
// bodies of two states each.
// Address: 0x002165F0
AkumuState g_akumuStates[29] = {
	&CAkumu::Start, &CAkumu::WaitForPlayer, &CAkumu::ReturnHome, &CAkumu::Pause,
	&CAkumu::ChasePlayer, &CAkumu::WindUpPunch, &CAkumu::Punch, &CAkumu::StartTrail,
	&CAkumu::ChargeTrail, &CAkumu::FireTrail, &CAkumu::EndTrail, &CAkumu::StartBlast,
	&CAkumu::ChargeBlast, &CAkumu::FireBlast, &CAkumu::Rest, &CAkumu::GetUpBackward,
	&CAkumu::GetUpForward, &CAkumu::FlyBackward, &CAkumu::LandBackward, &CAkumu::LieForward,
	&CAkumu::FlyForward, &CAkumu::LandForward, &CAkumu::LieBackward, &CAkumu::FlyRight,
	&CAkumu::LandForward, &CAkumu::FlyLeft, &CAkumu::LandBackward, &CAkumu::Tagged,
	&CAkumu::Vanish
};

// Address: 0x000CEC70
// Status: matching
// Stops the sound and the effect, takes the point, the tag and the colliders
// back and deletes the models.
CAkumu::~CAkumu() {
	this->owner->StopSoundHandle(&this->soundHandle);
	if (this->headEffect >= 0) {
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			manager->DeleteEffect(this->headEffect);
		}
	}
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->handR.collider) {
		g_collisionManager.freeCollider(this->handR.collider);
	}
	if (this->handL.collider) {
		g_collisionManager.freeCollider(this->handL.collider);
	}
	if (this->body.collider) {
		g_collisionManager.freeCollider(this->body.collider);
	}
	FreeAnimation(this->pose1);
	FreeAnimation(this->pose2);
	delete this->cloth2;
	delete this->cloth1;
}

// Address: 0x000CED90
// Status: matching
// Slot 0, once per frame: plays the voice when the player comes up to its height, runs the state, steps the cloth, sets the colliders and the tag.
void CAkumu::Update() {
	if (this->owner->position.y - 15.0f < g_missionPlayer->playerPosition.y) {
		if (!(this->owner->flags & FLAG_NOTICED)) {
			this->owner->RunCallback(eENEMYSOUND_NOTICE, &this->owner->position);
			this->owner->flags |= FLAG_NOTICED;
		}
	} else {
		this->owner->flags &= ~FLAG_NOTICED;
	}
	this->ownerPosition = this->owner->position;
	this->angle = this->owner->angles.y;
	(this->*g_akumuStates[this->state])();
	this->timer--;
	this->PoseModel();
	PushIdentityMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	ProportionalScale(2.0f);
	CModel * model = this->models[0];
	model->Animate(this->pose1, 0.0f);
	PushMatrix();
	model->LoadMeshMatrix(0xA);
	this->cloth1->StepNodes();
	model->LoadMeshMatrix(1);
	D3DVECTOR4 sphere;
	TransformVertex(&sphere.x, &g_clothPoint1.x);
	sphere.w = 3.1603f;
	this->cloth2->AddSphere(&sphere);
	model->LoadMeshMatrix(2);
	TransformVertex(&sphere.x, &g_clothPoint2.x);
	sphere.w = 3.4805f;
	this->cloth2->AddSphere(&sphere);
	model->LoadMeshMatrix(9);
	this->cloth2->StepNodes();
	PopMatrix();
	if (!(this->owner->flags & FLAG_PAINTED)) {
		this->UpdateColliders();
		if (this->tag != -1) {
			if (this->hits >= 2) {
				model->LoadMeshMatrix(8);
				g_lpTagManager.SetTagActive(this->tag, 1);
				g_missionGeometry->RefreshTagPosition(this->tag);
				PopMatrix();
				return;
			}
			g_lpTagManager.SetTagActive(this->tag, 0);
		}
	}
	PopMatrix();
}

// Address: 0x000CEF60
// Status: matching
// State 1: once the object is seen, goes to the state that the animation
// of its kind starts with.
void CAkumu::WaitForPlayer() {
	if (this->owner->flags & FLAG_NOTICED) {
		this->animationState = g_sequenceAnimations[this->sequenceIndex];
		this->timer = g_sequenceTimers[this->sequenceIndex];
		this->state = g_sequenceStates[this->sequenceIndex];
	}
}

// Address: 0x000CEFA0
// Status: matching
// State 2: as state 1; until it is seen the object goes toward its place and
// goes to state 1 when it is within 10 units of it.
void CAkumu::ReturnHome() {
	if (this->owner->flags & FLAG_NOTICED) {
		this->animationState = g_sequenceAnimations[this->sequenceIndex];
		this->timer = g_sequenceTimers[this->sequenceIndex];
		this->state = g_sequenceStates[this->sequenceIndex];
		return;
	}
	if (this->MoveTowardPoint(&this->owner->home) < 10.0f) {
		this->state = STATE_WAIT_FOR_PLAYER;
		this->animationState = ANIMATION_STAND;
	}
}

// Address: 0x000CF010
// Status: matching
// State 3: waits 120 frames, then goes to state 1.
void CAkumu::Pause() {
	if (++this->counter > 0x78) {
		this->state = STATE_WAIT_FOR_PLAYER;
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF030
// Status: matching
// State 4: when the timer has run out goes to state 3 with the next
// animation; otherwise goes toward the player and attacks (state 5) when it
// is within 10 units or faces the player within 30.
void CAkumu::ChasePlayer() {
	if (this->timer <= 0) {
		this->sequenceIndex++;
		this->state = STATE_PAUSE;
		this->animationState = ANIMATION_STAND;
		this->counter = 0;
		this->ReactToBoostTouch();
		return;
	}
	if (this->owner->flags & FLAG_NOTICED) {
		float distance = this->MoveTowardPoint(&g_missionPlayer->playerPosition);
		if (distance < 30.0f) {
			if (distance > 10.0f) {
				D3DVECTOR forward;
				D3DVECTOR toPlayer;
				forward.x = 0.0f;
				forward.y = 0.0f;
				forward.z = 1.0f;
				vDiff(&toPlayer, &g_missionPlayer->playerPosition, &this->owner->position);
				vNormalized(&toPlayer, &toPlayer);
				PushIdentityMatrix();
				RotateY(this->owner->angles.y);
				TransformNormal(&forward.x, &forward.x);
				PopMatrix();
				if (!(vDot(&toPlayer, &forward) > 0.8f)) {
					this->ReactToBoostTouch();
					return;
				}
			}
			this->state = STATE_WIND_UP_PUNCH;
			this->animationState = ANIMATION_STAND;
			this->counter = 0;
		}
	} else {
		this->state = STATE_RETURN_HOME;
		this->animationState = ANIMATION_WALK;
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF170
// Status: matching
// State 5: after 30 frames starts the attack: the effects on the hands and
// the sound, and goes to state 6.
void CAkumu::WindUpPunch() {
	if (++this->counter > 30.0f) {
		D3DVECTOR place;
		this->state = STATE_PUNCH;
		this->animationState = ANIMATION_PUNCH;
		PushMatrix();
		TranslateCoord(&this->owner->position.x);
		RotateY(this->owner->angles.y + 0x8000);
		ProportionalScale(2.0f);
		this->models[0]->Animate(this->pose1, 0.0f);
		this->models[0]->LoadMeshMatrix(0xF);
		TranslateY(-5.0f);
		TransformVertex(&place.x, NULL);
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			this->handEffectA = manager->CreateEffect(eEFFECT_AKUMUPUNCH, &place, NULL);
		}
		this->models[0]->LoadMeshMatrix(0x13);
		TranslateY(-5.0f);
		TransformVertex(&place.x, NULL);
		manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			this->handEffectB = manager->CreateEffect(eEFFECT_AKUMUPUNCH, &place, NULL);
		}
		PopMatrix();
		this->owner->RunCallback(eENEMYSOUND_PUNCH, &this->owner->position);
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF2A0
// Status: matching
// State 7: when the animation has ended goes to state 8, starts its effect and
// its sound.
void CAkumu::StartTrail() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		D3DVECTOR place;
		this->state = STATE_CHARGE_TRAIL;
		this->animationState = ANIMATION_CHARGE_TRAIL;
		this->counter = 0;
		PushIdentityMatrix();
		TranslateCoord(&this->owner->position.x);
		RotateY(this->owner->angles.y + 0x8000);
		ProportionalScale(2.0f);
		this->models[0]->Animate(this->pose1, 0.0f);
		this->models[0]->LoadMeshMatrix(0xB);
		TransformVertex(&place.x, &g_beamOffset.x);
		PopMatrix();
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			this->handEffectA = manager->CreateEffect(eEFFECT_AKUMUCHARGE, &place, NULL);
		}
		this->owner->RunCallback(eENEMYSOUND_TRAILSTART, &place);
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF370
// Status: matching
// State 8: when the animation has ended replaces the action of the trail by a new
// one and goes to state 9; otherwise keeps the effect on the model.
void CAkumu::ChargeTrail() {
	D3DVECTOR place;
	PushIdentityMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	ProportionalScale(2.0f);
	this->models[0]->Animate(this->pose1, 0.0f);
	this->models[0]->LoadMeshMatrix(0xB);
	TransformVertex(&place.x, &g_beamOffset.x);
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_FIRE_TRAIL;
		this->animationState = ANIMATION_FIRE_TRAIL;
		CActBase * action = g_lpActMan->GetAction((eACTID)this->trailId);
		if (action) {
			action->SetDelete(action);
			action->SetDeleteChild(action->m_lpChild);
		}
		this->trailId = MakeHomingTrail(this->owner, &place);
		CHomingTrail * trail = (CHomingTrail *)g_lpActMan->GetAction((eACTID)this->trailId);
		if (trail) {
			trail->SetEndpoints(&place, &g_missionPlayer->olderPositionCopy);
		}
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			this->handEffectA = manager->CreateEffect(eEFFECT_AKUMUTRAIL, &place, NULL);
		}
		this->owner->RunCallback(eENEMYSOUND_TRAIL, &this->owner->position);
	} else {
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			manager->SetPosition(this->handEffectA, &place);
		}
		this->ReactToBoostTouch();
	}
	PopMatrix();
}

// Address: 0x000CF4E0
// Status: matching
// State 9: while nothing has touched the object follows the trail to the
// player and goes to state 10 when it has ended; when something has touched
// it takes the trail and the effect away.
void CAkumu::FireTrail() {
	if (!this->ReactToBoostTouch()) {
		D3DVECTOR place;
		PushIdentityMatrix();
		TranslateCoord(&this->owner->position.x);
		RotateY(this->owner->angles.y + 0x8000);
		ProportionalScale(2.0f);
		this->models[0]->Animate(this->pose1, 0.0f);
		this->models[0]->LoadMeshMatrix(0xB);
		TransformVertex(&place.x, &g_beamOffset.x);
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			manager->SetPosition(this->handEffectA, &place);
		}
		PopMatrix();
		CHomingTrail * trail = (CHomingTrail *)g_lpActMan->GetAction((eACTID)this->trailId);
		if (trail) {
			trail->SetEndpoints(&place, &g_missionPlayer->playerPosition);
			if (!trail->IsNotEnded()) {
				trail->SetDelete(trail);
				trail->SetDeleteChild(trail->m_lpChild);
				this->trailId = -1;
				this->state = STATE_END_TRAIL;
				this->animationState = ANIMATION_END_TRAIL;
			}
		}
	} else {
		CHomingTrail * trail = (CHomingTrail *)g_lpActMan->GetAction((eACTID)this->trailId);
		if (trail) {
			trail->RequestStop();
			this->trailId = -1;
		}
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager) {
			manager->DeleteEffect(this->handEffectA);
		}
	}
}

// Address: 0x000CF640
// Status: matching
// State 10: when the animation has ended takes the next animation and goes to
// state 3 (state 2 when the object is not seen).
void CAkumu::EndTrail() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->sequenceIndex++;
		this->counter = 0;
		if (this->owner->flags & FLAG_NOTICED) {
			this->state = STATE_PAUSE;
			this->animationState = ANIMATION_STAND;
		} else {
			this->state = STATE_RETURN_HOME;
			this->animationState = ANIMATION_WALK;
		}
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF690
// Status: matching
// State 11: when the animation has ended goes to state 12 and starts its sound.
void CAkumu::StartBlast() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_CHARGE_BLAST;
		this->animationState = ANIMATION_CHARGE_BLAST;
		this->counter = 0;
		this->owner->RunCallback(eENEMYSOUND_BLASTSTART, &this->owner->position);
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF6D0
// Status: matching
// State 12: when the animation has ended goes to state 13, makes the effect on
// the model and starts its sound.
void CAkumu::ChargeBlast() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		D3DVECTOR place;
		this->state = STATE_FIRE_BLAST;
		this->animationState = ANIMATION_FIRE_BLAST;
		PushIdentityMatrix();
		TranslateCoord(&this->owner->position.x);
		RotateY(this->owner->angles.y + 0x8000);
		ProportionalScale(2.0f);
		this->models[0]->Animate(this->pose1, 0.0f);
		this->models[0]->LoadMeshMatrix(8);
		TransformVertex(&place.x, NULL);
		PopMatrix();
		this->blastId = (eACTID)MakeExpandingBlast(this->owner, &place);
		this->owner->RunCallback(eENEMYSOUND_BLAST, &this->owner->position);
	} else {
		this->ReactToBoostTouch();
	}
}

// Address: 0x000CF790
// Status: matching
// State 14: waits 120 frames, then takes the first animation again.
void CAkumu::Rest() {
	if (++this->counter > 0x78) {
		this->sequenceIndex = 0;
		this->counter = 0;
		if (this->owner->flags & FLAG_NOTICED) {
			this->state = STATE_PAUSE;
			this->animationState = ANIMATION_STAND;
		} else {
			this->state = STATE_RETURN_HOME;
			this->animationState = ANIMATION_WALK;
		}
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF7E0
// Status: matching
// State 15: falls; leaves the state for the one
// of the animation of the kind when the object is seen (state 2 when not).
void CAkumu::GetUpBackward() {
	this->position.y = this->owner->verticalSpeed + this->position.y;
	if (this->animationState != ANIMATION_GET_UP_BACKWARD) {
		this->owner->flags &= ~FLAG_THROWN;
		if (this->owner->flags & FLAG_NOTICED) {
			this->animationState = g_sequenceAnimations[this->sequenceIndex];
			this->timer = g_sequenceTimers[this->sequenceIndex];
			this->state = g_sequenceStates[this->sequenceIndex];
		} else {
			this->state = STATE_RETURN_HOME;
			this->animationState = ANIMATION_WALK;
		}
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF850
// Status: matching
// State 16: as state 15, for the animation 0xC.
void CAkumu::GetUpForward() {
	this->position.y = this->owner->verticalSpeed + this->position.y;
	if (this->animationState != ANIMATION_GET_UP_FORWARD) {
		this->owner->flags &= ~FLAG_THROWN;
		if (this->owner->flags & FLAG_NOTICED) {
			this->animationState = g_sequenceAnimations[this->sequenceIndex];
			this->timer = g_sequenceTimers[this->sequenceIndex];
			this->state = g_sequenceStates[this->sequenceIndex];
		} else {
			this->state = STATE_RETURN_HOME;
			this->animationState = ANIMATION_WALK;
		}
	}
	this->ReactToBoostTouch();
}

// Address: 0x000CF8C0
// Status: matching
// State 17: falls; goes to state 18 when it is on the ground and the animation has ended.
void CAkumu::FlyBackward() {
	this->StepWithFall();
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_BACKWARD;
		this->animationState = ANIMATION_LAND_BACKWARD;
		this->owner->speed = 0;
	}
}

// Address: 0x000CF900
// Status: matching
// State 20: as state 17, goes to state 21.
void CAkumu::FlyForward() {
	this->StepWithFall();
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_FORWARD;
		this->animationState = ANIMATION_LAND_FORWARD;
		this->owner->speed = 0;
	}
}

// Address: 0x000CF940
// Status: matching
// State 23: as state 17, goes to state 24.
void CAkumu::FlyRight() {
	this->StepWithFall();
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_RIGHT;
		this->animationState = ANIMATION_LAND_RIGHT;
		this->owner->speed = 0;
	}
}

// Address: 0x000CF980
// Status: matching
// State 25: as state 17, goes to state 26.
void CAkumu::FlyLeft() {
	this->StepWithFall();
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->owner->flags & eOBJECTFLAG_INAIR)) {
		this->state = STATE_LAND_LEFT;
		this->animationState = ANIMATION_LAND_LEFT;
		this->owner->speed = 0;
	}
}

// Address: 0x000CF9C0
// Status: matching
// Makes the state machine for a mission object of this kind and puts the
// place and the heading of the record into the object.
void __cdecl MakeAkumu(CMissionObject * object, MissionRecord * record) {
	CAkumu * machine = new CAkumu(object);
	object->m_ActFlag = (eACTFLAG)(object->m_ActFlag | eACTFLAG_OPAQUE1 | eACTFLAG_SHADOW2);
	machine->owner = object;
	MissionRecordData * data = record->data;
	object->home = data->position;
	object->position = data->position;
	object->angles.y = data->targetAngles.x;
	object->walker = machine;
	object->callback = PlayAkumuSound;
}

// Address: 0x000CFA70
// Status: matching
// CAkumu::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00216664
int g_sequenceStates[5] = {
	CAkumu::STATE_CHASE_PLAYER,
	CAkumu::STATE_START_TRAIL,
	CAkumu::STATE_START_TRAIL,
	CAkumu::STATE_CHASE_PLAYER,
	CAkumu::STATE_START_BLAST
};

// Address: 0x00216678
int g_sequenceTimers[5] = { 0x4b0, 0, 0, 0x12c, 0 };

// Address: 0x0021668C
int g_sequenceAnimations[5] = {
	CAkumu::ANIMATION_WALK,
	CAkumu::ANIMATION_START_TRAIL,
	CAkumu::ANIMATION_START_TRAIL,
	CAkumu::ANIMATION_WALK,
	CAkumu::ANIMATION_START_BLAST
};

// Address: 0x002166A0
D3DVECTOR g_clothPoint2 = { -0.002f, 2.026f, -0.0081f };

// Address: 0x002166AC
D3DVECTOR g_clothPoint1 = { -0.002f, 0.3996f, -0.6527f };

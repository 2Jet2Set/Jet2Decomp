/* JSRF Decompilation: JSRF/Actor/CSquadEnemy.cpp
Object 0x000C7240-0x000C941F: the class CSquadEnemy (vtable 0x001CE1C8, 77 slots), an enemy of the mission that
keeps its place in a formation, dives at the player and clings to them: its constructor, destructor, Exec and draw functions and the states
of slots 16 to 46. It derives from CActBase and from CMissionMember (vtable 0x001CE1B8) at offset
0x44; its second vtable 0x001CE1C0 (slots 0x000C6090, 0x000C9EB0) is the member's, stored over 0x001CE1B8 by the
constructor. The rest of the class is the next object (SquadEnemyMotion): Airborne calls forward into it.

Order. Constructor, destructor, Exec0Default, the other Exec and draw functions, the states in the order of the
vtable (slots 36 and 38 each right behind the slot whose body it repeats), then the functions they call. The
destructor and whatever calls nothing behind it come out first; the
constructor waits for the node's constructor, which the compiler writes, and heads the rest with the scalar
deleting destructor behind it; ten states wait for the functions at the end of the file, six of them only for
the inline step along the direction; Exec0Default waits a pass more, for BounceOffBarricade.

Identical bodies the linker folds: slot 17 into CArmed's override 0x000D47F0 (CArmed),
slots 27 and 38 into 0x000C7CD0, 32 and 36 into 0x000C7DB0. Slot 15 is folded into 0x000B3DE0 like the other classes.
*/

#include <string.h>
#include "CSquadEnemy.hpp"
#include "CRouteWalker.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

static void moveAhead(CSquadEnemy * enemy);

// Address: 0x002162D0
// The vectors that the draw of Exec0Default transforms into 0x108, 0x114 and 0x120
static D3DVECTOR g_footOffsets[3] = { { -3.0f, 0.0f, -8.0f }, { 3.0f, 0.0f, -8.0f }, { 0.0f, 0.0f, 8.0f } };

// Address: 0x000C8680
// Status: matching
CSquadEnemy::CSquadEnemy(CActBase * lpParent, eACTID ActID, eACTFLAG Flags)
	: CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_SORTED2);
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0);
	if (file != NULL) {
		this->shadowModel = file->models[0];
	} else {
		this->shadowModel = NULL;
	}
	this->flags = 0;
	memset(&this->queries[0], 0, sizeof(CollisionQuery));
	this->queries[0].mask = eSURFACEMASK_ENEMYFLOORS;
	memset(&this->queries[1], 0, sizeof(CollisionQuery));
	this->queries[1].mask = eSURFACEMASK_ENEMYWALLS;
	memset(&this->queries[2], 0, sizeof(CollisionQuery));
	this->tag = -1;
	this->point = -1;
	this->bodyQuery.results = NULL;
	this->tagFraction = 0.0f;
	this->tagOffset = 0.0f;
	this->queries[5].mask = eSURFACEMASK_ENEMYFLOORS;
	this->queries[4].mask = eSURFACEMASK_ENEMYFLOORS;
	this->queries[3].mask = eSURFACEMASK_ENEMYFLOORS;
	this->bodyQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->bodyQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY) | (1 << eCOLLIDERTYPE_KNOCKEDENEMY) | (1 << eCOLLIDERTYPE_BARRICADE);
	this->queries[2].mask = eSURFACEMASK_ENEMYWALLS;
}

// Address: 0x000C7240
// Status: matching
CSquadEnemy::~CSquadEnemy() {
	if (this->slot >= 0) {
		CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
		if (player != NULL) {
			player->holdSlots[this->slot] = 0;
		}
	}
	if (this->point != -1) {
		g_pointRegistry.RemovePoint(this->point);
	}
	if (this->tag != -1) {
		g_lpTagManager.RemoveTag(this->tag);
	}
	if (this->bodyQuery.collider != NULL) {
		g_collisionManager.freeCollider(this->bodyQuery.collider);
	}
	FreeAnimation(this->pose1);
	FreeAnimation(this->pose2);
	FreeAnimation(this->blendPose);
}

// Address: 0x000C87B0
// Status: matching
// CSquadEnemy::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C9280
// Status: matching
void CSquadEnemy::Exec0Default() {
	this->distance = vDist(&this->position, &g_missionPlayer->playerPosition);
	(this->*this->states[this->state])();
	this->UpdateAnimation();
	if (this->animation_state != ANIMATION_LIE_AFTER_DIVE) {
		this->PostAnimation();
	}
	if (this->slot >= 0 && this->state != STATE_CLING_TO_PLAYER) {
		this->slot = -1;
	}
	if (!(this->flags & eMEMBERFLAG_BEATEN)) {
		this->BounceOffBarricade();
		PushMatrix();
		TranslateCoord(&this->nextPosition.x);
		RotateY(this->angles.y + 0x8000);
		if (this->state != STATE_CLING_TO_PLAYER) {
			if (this->flags & eMEMBERFLAG_DIVES) {
				RotateX(this->angles.x);
				RotateZ(this->angles.z);
				TransformVertex(&this->feet[0].x, &g_footOffsets[0].x);
				TransformVertex(&this->feet[1].x, &g_footOffsets[1].x);
				TransformVertex(&this->feet[2].x, &g_footOffsets[2].x);
			}
			this->model->Animate(this->pose1, 0.0f);
			this->UpdateCollisionQueries();
		} else {
			RotateX(this->angles.x);
			RotateZ(this->angles.z);
			this->model->Animate(this->pose1, 0.0f);
			this->AddSweepQuery();
		}
		int tag = this->tag;
		if (tag != -1 && !(this->flags & (eMEMBERFLAG_ARMOURED | eMEMBERFLAG_WAITS))) {
			if ((this->flags & eMEMBERFLAG_LIES) && this->distance < 100.0f) {
				g_lpTagManager.SetTagActive(tag, 1);
				g_missionGeometry->RefreshTagPosition(this->tag);
				PopMatrix();
				return;
			}
			g_lpTagManager.SetTagActive(tag, 0);
		}
		PopMatrix();
	}
}

// Address: 0x000C7330
// Status: matching
void CSquadEnemy::Exec1Default() {
	if (this->flags & eMEMBERFLAG_BEATEN) {
		return;
	}
	if (this->state != STATE_CLING_TO_PLAYER) {
		this->MoveToNextPosition();
	} else {
		this->ResolveSweptSphere();
	}
	if (this->owner->flags & eOBJECTFLAG_TAGGABLE) {
		if (g_missionGeometry->UpdateTag(&this->tag, &this->tagOffset, &this->tagFraction)) {
			this->flags = (this->flags & ~(eMEMBERFLAG_GETSUP | eMEMBERFLAG_THROWN | eMEMBERFLAG_LIES)) | eMEMBERFLAG_BEATEN;
			this->state = STATE_TAGGED;
			this->animation_state = ANIMATION_TAGGED;
			if (this->slot >= 0) {
				CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
				if (player != NULL) {
					player->holdSlots[this->slot] = 0;
				}
				this->slot = -1;
			}
			this->owner->RunCallback(eENEMYSOUND_BEATEN, &this->position);
			this->releasePoint = 1;
		} else {
			AddMapObject(this->owner->kind, &this->position);
		}
	}
	if (this->point != -1) {
		D3DVECTOR vertex = { 0.0f };
		PushMatrix();
		TranslateCoord(&this->position.x);
		this->model->Animate(this->pose1, 0.0f);
		this->model->LoadMeshMatrix(9);
		TransformVertex(&vertex.x, &vertex.x);
		PopMatrix();
		g_pointRegistry.SetPointPosition(this->point, &vertex);
	}
}

// Address: 0x000C74B0
// Status: matching
// Phase 7 takes the depth; 8 draws the member with its tag, the marker and the shadow.
void CSquadEnemy::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->sphere.x, &this->model->wholeMesh->sphere.x);
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SORTED2:
		if (this->releasePoint != 0) {
			g_missionGeometry->ReleasePoint(&this->point);
			this->releasePoint = 0;
			this->point = -1;
		}
		g_missionGeometry->UpdatePointSprite(this->point);
		if (this->flags & eMEMBERFLAG_HIDDEN) {
			this->visibility = eVISIBILITY_HIDDEN;
			return;
		}
		PushMatrix();
		RotateY(this->angles.y + 0x8000);
		if ((this->flags & eMEMBERFLAG_DIVES) || this->state == STATE_CLING_TO_PLAYER) {
			RotateX(this->angles.x);
			RotateZ(this->angles.z);
		}
		this->visibility = g_missionGeometry->GetVisibility(this->model, &this->sphere,
			this->walker->params->nearLimit, this->walker->params->fadeDistance, this->walker->params->goneDistance);
		if (this->visibility == eVISIBILITY_HIDDEN) {
			this->flags |= eMEMBERFLAG_OUTOFVIEW;
			PopMatrix();
			return;
		}
		this->flags &= ~eMEMBERFLAG_OUTOFVIEW;
		if (this->owner->kind != eMISSIONOBJECTKIND_KEIKAN2) {
			if (this->visibility == eVISIBILITY_NEAR) {
				SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
			} else if (this->visibility == eVISIBILITY_MIDDLE) {
				SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
			} else {
				SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, FALSE);
			}
		}
		if ((this->flags & eMEMBERFLAG_LIES) && !(this->flags & eMEMBERFLAG_ARMOURED)) {
			g_missionGeometry->DrawTagMarker(this->tag);
		}
		this->model->alphaOverride = this->blink * this->model->alphaOverride;
		this->model->stage1VOffset = this->light;
		CLayeredModel * model = this->model;
		if (!(this->flags & eMEMBERFLAG_ARMOURED)) {
			model->layerAlpha[0] = this->tagFraction;
			model->layerV[0] = this->tagOffset;
			model->Draw(this->pose1, 0.0f);
		} else {
			model->Draw(this->pose1, 0.0f);
		}
		PopMatrix();
		if (this->shadowModel != NULL && (this->visibility == eVISIBILITY_NEAR || this->visibility == eVISIBILITY_MIDDLE)
			&& !(this->flags & eMEMBERFLAG_DIVES) && this->state != STATE_CLING_TO_PLAYER) {
			RotateY(g_missionPlayer->lightAngle);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
			this->shadowModel->Draw(0, 0);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	}
}

// Address: 0x000C7720
// Status: matching
void CSquadEnemy::DrawListFreezeCam(unsigned phase) {
	TranslateCoord(&this->position.x);
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		TransformVertex(&this->sphere.x, &this->model->wholeMesh->sphere.x);
		this->m_fZ = this->sphere.z;
		break;
	case eDRAWPHASE_SORTED2:
		PushMatrix();
		RotateY(this->angles.y + 0x8000);
		if ((this->flags & eMEMBERFLAG_DIVES) || this->state == STATE_CLING_TO_PLAYER) {
			RotateX(this->angles.x);
			RotateZ(this->angles.z);
		}
		this->visibility = g_missionGeometry->GetVisibility(this->model, &this->sphere,
			this->walker->params->nearLimit, this->walker->params->fadeDistance, this->walker->params->goneDistance);
		if (this->visibility == eVISIBILITY_HIDDEN) {
			PopMatrix();
			return;
		}
		if (this->visibility == eVISIBILITY_NEAR) {
			SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
		} else if (this->visibility == eVISIBILITY_MIDDLE) {
			SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
		} else {
			SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, FALSE);
		}
		this->model->alphaOverride = this->blink * this->model->alphaOverride;
		this->model->stage1VOffset = this->light;
		AdvanceMotionFrame(this->animations[15], &this->frame, 0.5f, FALSE);
		CLayeredModel * model = this->model;
		if (!(this->flags & eMEMBERFLAG_ARMOURED)) {
			model->layerAlpha[0] = this->tagFraction;
			model->layerV[0] = this->tagOffset;
			model->Draw(this->animations[15], this->frame);
		} else {
			model->Draw(this->animations[15], this->frame);
		}
		PopMatrix();
		if (this->shadowModel != NULL && (this->visibility == eVISIBILITY_NEAR || this->visibility == eVISIBILITY_MIDDLE)
			&& !(this->flags & eMEMBERFLAG_DIVES) && this->state != STATE_CLING_TO_PLAYER) {
			RotateY(g_missionPlayer->lightAngle);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
			this->shadowModel->Draw(0, 0);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		}
		break;
	}
}

// Address: 0x000C7910
// Status: matching
void CSquadEnemy::Reset() {
	this->FaceTarget();
	this->lastPosition = this->origin;
	this->nextPosition = this->origin;
	this->position = this->origin;
	this->fallStartY = this->position.y;
	this->queries[0].results.objectResultCnt = 0;
	this->queries[0].results.stageResultCnt = 0;
	this->animationPhase = eANIMATIONPHASE_START;
	this->blendAnimation = NULL;
	this->overlay = 0;
	this->frame = 0.0f;
	this->overlayFrame = 0.0f;
	this->blendFrame = 0.0f;
	this->secondFrame = 0.0f;
	this->angles.z = 0;
	this->angles.x = 0;
	this->state = STATE_WAIT_FOR_PLAYER;
	this->animation_state = this->lastAnimationState = ANIMATION_IDLE;
	this->arriveDistance = this->walker->params->arriveDistance;
	this->turnSpeed = 0;
	this->fall = 0.0f;
	this->speed = 0.0f;
	this->footFall[2] = 0.0f;
	this->footFall[1] = 0.0f;
	this->footFall[0] = 0.0f;
	this->pickupSpawned = 0;
	this->counter = 0;
	this->turnTimer = 0;
	this->barricadeHits = 0;
	this->slot = -1;
	memset(&this->direction, 0, sizeof(D3DVECTOR));
	memset(&this->motion, 0, sizeof(D3DVECTOR));
	this->releasePoint = 0;
	this->blinkCount = 0;
	this->fadeLevel = this->blink = 1.0f;
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Folded with CArmed's copy (0x000D47F0), which the linker keeps.
void CSquadEnemy::WaitForPlayer() {
	if (!(this->flags & eMEMBERFLAG_HIDDEN)) {
		if (this->point != -1) {
			g_pointRegistry.SetPointEnabled(this->point, 1);
		}
	}
	if (this->flags & eMEMBERFLAG_LEAVES) {
		this->state = STATE_KEEP_FORMATION;
		this->animation_state = ANIMATION_WALK;
		return;
	}
	if (!(this->flags & eMEMBERFLAG_WAITS)) {
		this->state = STATE_WAIT_FOR_ANIM_END;
		this->animation_state = ANIMATION_NOTICE;
		return;
	}
	this->HandleContacts();
}

// Address: 0x000C7A70
// Status: matching
void CSquadEnemy::WaitForAnimEnd() {
	if ((float)(this->animation->frames - 1) <= this->frame) {
		this->state = STATE_KEEP_FORMATION;
		this->animation_state = ANIMATION_STAND;
	}
	this->HandleContacts();
}

// Address: 0x000C7AB0
// Status: matching
void CSquadEnemy::KeepFormation() {
	this->WalkToPlace();
	if (this->speed == 0.0f && this->fall == 0.0f) {
		if (++this->stillFrames > 0x3C) {
			this->flags |= eMEMBERFLAG_INAIR;
			this->stillFrames = 0;
		}
	} else {
		this->stillFrames = 0;
	}
	if (this->flags & eMEMBERFLAG_ATTACKS) {
		this->state = STATE_START_DIVE;
		this->flags &= 0xF7FFFFFF;
		return;
	}
	this->HandleContacts();
}

// Address: 0x000C7B30
// Status: matching
void CSquadEnemy::StartDive() {
	this->AimDive();
	this->animation_state = ANIMATION_DIVE;
	this->state = STATE_AIRBORNE;
	this->flags = (this->flags & ~eMEMBERFLAG_INPLACE) | eMEMBERFLAG_DIVES;
	this->counter = 0;
	this->soundHandle = this->owner->RunCallback(eENEMYSOUND_ATTACK, &this->position);
	this->MoveForward();
}

// Address: 0x000C87D0
// Status: matching
// Flies on and grabs the player it touches; once it has come down it lies (state 6).
void CSquadEnemy::Airborne() {
	this->owner->MoveSoundHandle(this->soundHandle, &this->position);
	this->MoveForward();
	this->MarkPlayerContact();
	if (this->flags & eMEMBERFLAG_TOUCHED) {
		if (this->TryGrabPlayer()) {
			return;
		}
	}
	if (this->verticalSpeed < 0.0f) {
		if (!(this->flags & eMEMBERFLAG_INAIR)) {
			this->angles.x = 0;
			this->state = STATE_LIE_AFTER_DIVE;
			this->animation_state = ANIMATION_DIVE_LANDING;
			this->flags |= eMEMBERFLAG_LIES;
			this->speed = 0.0f;
			this->owner->RunCallback(eENEMYSOUND_DIVELANDING, &this->position);
		}
	} else {
		this->counter++;
	}
}

// Address: 0x000C7B90
// Status: matching
void CSquadEnemy::LieAfterDive() {
	if (this->flags & eMEMBERFLAG_CALLEDBACK) {
		this->state = STATE_GET_UP;
		this->animation_state = ANIMATION_GET_UP_AFTER_DIVE;
	}
}

// Address: 0x000C7BB0
// Status: matching
void CSquadEnemy::GetUp() {
	this->nextPosition.y = this->fall + this->nextPosition.y;
	if (!(this->flags & eMEMBERFLAG_LEAVES)) {
		if (this->MustStayDown()) {
			this->animation_state = ANIMATION_LIE_AFTER_DIVE;
			this->flags |= eMEMBERFLAG_DIVES;
			return;
		}
	}
	this->animation_state = ANIMATION_GET_UP_AFTER_DIVE;
	this->flags = (this->flags & ~eMEMBERFLAG_DIVES) | eMEMBERFLAG_GETSUP;
	if ((float)(this->animation->frames - 1) == this->frame) {
		this->state = STATE_RETURN_TO_PLACE;
		this->animation_state = ANIMATION_WALK;
		this->flags &= ~(eMEMBERFLAG_GETSUP | eMEMBERFLAG_LIES);
		this->counter = 0;
	}
}

// Address: 0x000C7C70
// Status: matching
void CSquadEnemy::ReturnToPlace() {
	float distance = this->WalkToPlace();
	if (distance <= this->walker->params->followDistance || this->counter++ > 600) {
		this->flags &= ~(eMEMBERFLAG_CALLEDBACK | eMEMBERFLAG_ATTACKS);
		this->state = STATE_KEEP_FORMATION;
		this->counter = 0;
	}
}

// Address: 0x000C8870
// Status: matching
void CSquadEnemy::FlyForwardSoft() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LIE_FORWARD;
		this->counter = 0;
		this->speed = 0.0f;
	}
}

// Address: 0x000C88E0
// Status: matching
void CSquadEnemy::FlyForwardHard() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->flags & eMEMBERFLAG_INAIR)) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LAND_FORWARD;
		this->animation_state = ANIMATION_LAND_FORWARD;
		this->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000C7CD0
// Status: matching
void CSquadEnemy::LandForward() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_FORWARD;
		this->counter = 0;
	}
}

// Slot 38: the body of slot 27, written behind it; the linker keeps one copy.
inline void CSquadEnemy::LandLeft() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_FORWARD;
		this->counter = 0;
	}
}

// Address: 0x000C7CF0
// Status: matching
void CSquadEnemy::LieForward() {
	if (++this->counter > this->walker->params->stateFrames) {
		UINT flags = this->flags | eMEMBERFLAG_GETSUP;
		this->state = STATE_GET_UP_FORWARD;
		this->animation_state = ANIMATION_GET_UP_FORWARD;
		this->flags = flags;
		this->counter = 0;
	}
}

// Address: 0x000C7D40
// Status: matching
void CSquadEnemy::GetUpForward() {
	this->nextPosition.y = this->fall + this->nextPosition.y;
	if (this->animation_state != ANIMATION_GET_UP_FORWARD) {
		this->flags &= ~(eMEMBERFLAG_GETSUP | eMEMBERFLAG_THROWN | eMEMBERFLAG_LIES);
		if (this->flags & eMEMBERFLAG_WAITS) {
			this->state = STATE_WAIT_FOR_PLAYER;
			this->animation_state = ANIMATION_IDLE;
		} else {
			this->state = STATE_KEEP_FORMATION;
			this->animation_state = ANIMATION_STAND;
		}
	}
	this->HandleContacts();
}

// Address: 0x000C8980
// Status: matching
void CSquadEnemy::FlyBackwardSoft() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LIE_BACKWARD;
		this->counter = 0;
		this->speed = 0.0f;
	}
}

// Address: 0x000C89F0
// Status: matching
void CSquadEnemy::FlyBackwardHard() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->flags & eMEMBERFLAG_INAIR)) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LAND_BACKWARD;
		this->animation_state = ANIMATION_LAND_BACKWARD;
		this->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000C7DB0
// Status: matching
void CSquadEnemy::LandBackward() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_BACKWARD;
		this->counter = 0;
	}
}

// Slot 36: the body of slot 32, written behind it; the linker keeps one copy.
inline void CSquadEnemy::LandRight() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_BACKWARD;
		this->counter = 0;
	}
}

// Address: 0x000C7DD0
// Status: matching
void CSquadEnemy::LieBackward() {
	if (++this->counter > this->walker->params->stateFrames) {
		UINT flags = this->flags | eMEMBERFLAG_GETSUP;
		this->state = STATE_GET_UP_BACKWARD;
		this->animation_state = ANIMATION_GET_UP_BACKWARD;
		this->flags = flags;
		this->counter = 0;
	}
}

// Address: 0x000C7E20
// Status: matching
void CSquadEnemy::GetUpBackward() {
	this->nextPosition.y = this->fall + this->nextPosition.y;
	if (this->animation_state != ANIMATION_GET_UP_BACKWARD) {
		this->flags &= ~(eMEMBERFLAG_GETSUP | eMEMBERFLAG_THROWN | eMEMBERFLAG_LIES);
		if (this->flags & eMEMBERFLAG_WAITS) {
			this->state = STATE_WAIT_FOR_PLAYER;
			this->animation_state = ANIMATION_IDLE;
		} else {
			this->state = STATE_KEEP_FORMATION;
			this->animation_state = ANIMATION_STAND;
		}
	}
	this->HandleContacts();
}

// Address: 0x000C8A90
// Status: matching
void CSquadEnemy::FlyRight() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->flags & eMEMBERFLAG_INAIR)) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LAND_RIGHT;
		this->animation_state = ANIMATION_LAND_RIGHT;
		this->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000C8B30
// Status: matching
void CSquadEnemy::FlyLeft() {
	moveAhead(this);
	if (this->animationPhase == eANIMATIONPHASE_OVER && !(this->flags & eMEMBERFLAG_INAIR)) {
		this->flags |= eMEMBERFLAG_LIES;
		this->state = STATE_LAND_LEFT;
		this->animation_state = ANIMATION_LAND_LEFT;
		this->speed = 0.0f;
		if (this->pickupSpawned == 0) {
			SpawnPickupPair(&this->position, &this->direction);
			this->pickupSpawned = 1;
		}
	}
}

// Address: 0x000C7E90
// Status: matching
void CSquadEnemy::ClingToPlayer() {
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	if (player != NULL) {
		this->nextPosition = player->holdPositions[this->slot];
	}
	if (this->animation_state == ANIMATION_GRAB) {
		float s = 1.0f - this->blendWeight;
		this->nextPosition.x = this->position.x * this->blendWeight + s * this->nextPosition.x;
		this->nextPosition.y = this->position.y * this->blendWeight + s * this->nextPosition.y;
		this->nextPosition.z = this->position.z * this->blendWeight + s * this->nextPosition.z;
		return;
	}
	this->draggedDistance = g_missionPlayer->moveLength + this->draggedDistance;
	if (g_missionPlayer->moveLength > 0.0f) {
		Angles angles = this->angles;
		g_missionGeometry->TurnTowards(&angles.x, &g_missionPlayer->moveVector, 0x38E);
		this->angles.x = angles.x;
		this->angles.y = angles.y;
	} else {
		this->angles.x = g_missionGeometry->MoveAngleTowards(this->angles.x, 0, 0x38E);
	}
	if (g_missionPlayer->prevMovement != 2 && g_missionPlayer->playerMovement == 2) {
		this->jumpsLeft--;
	}
	if (!(this->draggedDistance > 400.0f) && g_missionGeometry->IsPlayerReachable() && !(this->flags & eMEMBERFLAG_LEAVES) && this->jumpsLeft > 0) {
		return;
	}
	{
		D3DVECTOR vertex = { 0.0f };
		PushMatrix();
		TranslateCoord(&this->nextPosition.x);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->model->Animate(this->pose1, 0.0f);
		if (this->slot == 0) {
			this->model->LoadMeshMatrix(4);
			TransformVertex(&this->nextPosition.x, &vertex.x);
			this->state = STATE_DROP_BACKWARD;
		} else {
			this->model->LoadMeshMatrix(8);
			TransformVertex(&this->nextPosition.x, &vertex.x);
			this->state = STATE_DROP_FORWARD;
		}
		PopMatrix();
	}
	if (player != NULL) {
		player->holdSlots[this->slot] = 0;
		if (player->boostTimer > 0) {
			this->flags |= eMEMBERFLAG_STAYSDOWN;
		}
	}
	this->slot = -1;
	this->flags = (this->flags & ~(eMEMBERFLAG_CLINGS | eMEMBERFLAG_TOUCHED | eMEMBERFLAG_ATTACKS)) | eMEMBERFLAG_THROWN;
	this->fall = -0.01f;
	g_pointRegistry.SetPointEnabled(this->point, 1);
	this->queries[1].mask &= ~eSURFACEMASK_ENEMYFLOORS;
}

// Address: 0x000C8140
// Status: matching
void CSquadEnemy::DropForward() {
	int s = this->animation_state;
	this->nextPosition.y = this->fall + this->nextPosition.y;
	if (s == ANIMATION_GRAB || s == ANIMATION_HOLD) {
		this->animation_state = ANIMATION_DROP_FORWARD;
	} else if (s != ANIMATION_DIVE && !(this->flags & eMEMBERFLAG_INAIR)) {
		if (this->flags & eMEMBERFLAG_STAYSDOWN) {
			this->state = STATE_LIE_FORWARD;
			this->counter = 0;
			this->flags &= ~eMEMBERFLAG_STAYSDOWN;
		} else {
			this->state = STATE_GET_UP_FORWARD;
			this->animation_state = ANIMATION_GET_UP_FORWARD;
		}
		this->flags |= eMEMBERFLAG_LIES;
	}
}

// Address: 0x000C81C0
// Status: matching
void CSquadEnemy::DropBackward() {
	int s = this->animation_state;
	this->nextPosition.y = this->fall + this->nextPosition.y;
	if (s == ANIMATION_GRAB || s == ANIMATION_HOLD) {
		this->animation_state = ANIMATION_DROP_BACKWARD;
	} else if (s != ANIMATION_DIVE && !(this->flags & eMEMBERFLAG_INAIR)) {
		if (this->flags & eMEMBERFLAG_STAYSDOWN) {
			this->state = STATE_LIE_BACKWARD;
			this->counter = 0;
			this->flags &= ~eMEMBERFLAG_STAYSDOWN;
		} else {
			this->state = STATE_GET_UP_BACKWARD;
			this->animation_state = ANIMATION_GET_UP_BACKWARD;
		}
		this->flags |= eMEMBERFLAG_LIES;
	}
}

// Address: 0x000C8240
// Status: matching
void CSquadEnemy::Tagged() {
	if (this->animation_state == ANIMATION_HOLD_LAST_FRAME) {
		this->state = STATE_VANISH;
		this->counter = 0;
		D3DVECTOR vertex;
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->model->Animate(this->pose1, 0.0f);
		this->model->LoadMeshMatrix(8);
		TransformVertex(&vertex.x, NULL);
		PopMatrix();
		vertex.y = this->position.y + 1.0f;
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL) {
			manager->CreateEffect(eEFFECT_BEATENENEMY, &vertex, NULL);
		}
	}
}

// Address: 0x000C8BD0
// Status: matching
void CSquadEnemy::StartFatalFall() {
	this->AdvanceNextPosition();
	this->state = STATE_FATAL_FALL;
	if ((UINT)this->animation_state >= ANIMATION_FLY_BACKWARD_SOFT && (UINT)this->animation_state <= ANIMATION_LAND_RIGHT) {
		this->animation_state = ANIMATION_FALL_BACKWARD;
		return;
	}
	this->animation_state = ANIMATION_FALL_FORWARD;
}

// Address: 0x000C8C10
// Status: matching
void CSquadEnemy::FatalFall() {
	this->AdvanceNextPosition();
	if (!(this->flags & eMEMBERFLAG_INAIR) || this->fallStartY - this->position.y > 200.0f) {
		this->flags |= eMEMBERFLAG_BEATEN;
		this->state = STATE_VANISH;
		this->animationPhase = eANIMATIONPHASE_OVER;
		this->counter = 0;
		this->speed = 0.0f;
		this->fall = 0.0f;
		D3DVECTOR vertex;
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateY(this->angles.y + 0x8000);
		RotateX(this->angles.x);
		RotateZ(this->angles.z);
		this->model->Animate(this->pose1, 0.0f);
		this->model->LoadMeshMatrix(8);
		TransformVertex(&vertex.x, NULL);
		PopMatrix();
		vertex.y = this->position.y + 1.0f;
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL) {
			manager->CreateEffect(eEFFECT_BEATENENEMY, &vertex, NULL);
		}
		g_lpTagManager.RemoveTag(this->tag);
		this->tag = -1;
		this->releasePoint = 1;
	}
}

// Address: 0x000C8300
// Status: matching
// Blinks and fades out for 180 frames, then leaves the squad.
void CSquadEnemy::Vanish() {
	if (this->fadeLevel > 0.0f) {
		this->fadeLevel -= 1.0f / 180.0f;
		if (this->fadeLevel < 0.0f) {
			this->fadeLevel = 0.0f;
		}
	}
	if (++this->counter >= 4) {
		this->counter = 0;
		if (this->blinkCount & 1) {
			this->blink = this->fadeLevel;
		} else {
			this->blink = 0.0f;
		}
		this->blinkCount++;
		if ((UINT)this->blinkCount >= 0x2D) {
			this->RemoveFromOwner();
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			this->flags |= eMEMBERFLAG_OVER;
		}
	}
}

// Address: 0x000C8D30
// Status: matching
void CSquadEnemy::BounceOffBarricade() {
	ColliderResult * hit = this->bodyQuery.results;
	if (hit == NULL) {
		return;
	}
	for (; hit != NULL; hit = hit->next) {
		if (hit->otherType == eCOLLIDERTYPE_BARRICADE) {
			goto found;
		}
	}
	return;
found:
	D3DVECTOR * direction = &this->direction;
	D3DVECTOR forward;
	D3DVECTOR cross;
	vNegate(direction, &hit->normal);
	this->direction.y = 0.0f;
	if (this->direction.x == 0.0f && this->direction.z == 0.0f) {
		vNegate(direction, &hit->selfVelocity);
	} else {
		vNormalized(direction, direction);
	}
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
	float dot = vDot(direction, &forward);
	this->speed = 1.3888888f;
	if (dot > 0.7f) {
		this->BounceForward();
	} else if (dot < -0.7f) {
		this->BounceBackward();
	} else {
		vVecProd(&cross, &forward, direction);
		if (cross.y >= 0.0f) {
			this->BounceRight();
		} else {
			this->BounceLeft();
		}
	}
	this->speed = 1.3888888f;
	if (hit->depth < 0.0f || hit->depth > this->bodyQuery.collider->parts->sphere.w) {
		hit->depth = this->bodyQuery.collider->parts->sphere.w;
	}
	vAddProd(&this->nextPosition, direction, hit->depth + 1.0f);
	this->flags = (this->flags & ~(eMEMBERFLAG_CLINGS | eMEMBERFLAG_DIVES | eMEMBERFLAG_GETSUP | eMEMBERFLAG_LIES |
		eMEMBERFLAG_TOUCHED | eMEMBERFLAG_ATTACKS)) | eMEMBERFLAG_BOUNCED | eMEMBERFLAG_THROWN;
	this->queries[1].mask &= ~eSURFACEMASK_ENEMYFLOORS;
	if (this->slot >= 0) {
		CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
		if (player != NULL) {
			player->holdSlots[this->slot] = 0;
		}
		this->slot = -1;
	}
	this->owner->RunCallback(eENEMYSOUND_HIT, &this->position);
	if ((UINT)++this->barricadeHits >= 10) {
		this->state = STATE_START_FATAL_FALL;
		this->flags |= eMEMBERFLAG_FATALFALL;
	}
}

// Address: 0x000C8F30
// Status: matching
void CSquadEnemy::HandleContacts() {
	float speed = 0.0f;
	BOOL bounce = FALSE;
	D3DVECTOR forward;
	D3DVECTOR cross;
	for (ColliderResult * hit = this->bodyQuery.results; hit != NULL; hit = hit->next) {
		if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
			CMissionObject * owner = this->owner;
			if (owner->flags & eOBJECTFLAG_WAITS) {
				owner->flags |= eOBJECTFLAG_WAKES;
			}
			g_missionGeometry->ReflectContact(&this->direction, hit, 0.1f, 1.0f);
			if (this->direction.x != 0.0f || this->direction.z != 0.0f) {
				this->direction.y = 0.0f;
				vNormalized(&this->direction, &this->direction);
				speed = g_missionPlayer->playerSpeed;
				if (speed > 25.0f / 18.0f) {
					bounce = TRUE;
					break;
				}
			}
			if (this->TryGrabPlayer()) {
				break;
			}
			vProd(&this->direction, &hit->normal, -hit->depth);
			this->flags |= eMEMBERFLAG_INAIR;
			this->nextPosition.x = this->nextPosition.x + this->direction.x;
			this->nextPosition.z = this->direction.z + this->nextPosition.z;
			break;
		}
		if (hit->otherType == eCOLLIDERTYPE_ENEMY) {
			vProd(&this->direction, &hit->normal, hit->depth * -0.5f);
			this->nextPosition.x = this->nextPosition.x + this->direction.x;
			this->nextPosition.z = this->direction.z + this->nextPosition.z;
		} else if (hit->otherType == eCOLLIDERTYPE_KNOCKEDENEMY) {
			g_missionGeometry->ReflectContact(&this->direction, hit, 0.5f, 0.5f);
			if (this->direction.x != 0.0f || this->direction.y != 0.0f || this->direction.z != 0.0f) {
				speed = vNormalizedEx(&this->direction, &this->direction);
			}
			bounce = TRUE;
			break;
		}
	}
	if (bounce) {
		g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
		float dot = vDot(&this->direction, &forward);
		this->speed = speed;
		if (dot > 0.7f) {
			this->BounceForward();
		} else if (dot < -0.7f) {
			this->BounceBackward();
		} else {
			vVecProd(&cross, &forward, &this->direction);
			if (cross.y >= 0.0f) {
				this->BounceRight();
			} else {
				this->BounceLeft();
			}
		}
		if (this->speed > 2.3148148f) {
			this->speed = 2.3148148f;
		}
		g_missionGeometry->NudgeDirection(&g_missionPlayer->moveVector, &this->direction);
		this->flags = (this->flags & ~(eMEMBERFLAG_CLINGS | eMEMBERFLAG_GETSUP | eMEMBERFLAG_LIES | eMEMBERFLAG_INPLACE)) |
			eMEMBERFLAG_BOUNCED | eMEMBERFLAG_THROWN;
		this->queries[1].mask &= ~eSURFACEMASK_ENEMYFLOORS;
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		this->model->Animate(this->pose1, 0.0f);
		this->model->LoadMeshMatrix(8);
		TransformVertex(&forward.x, NULL);
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL) {
			manager->CreateEffect(eEFFECT_KNOCKEDENEMY, &forward, NULL);
		}
		this->model->LoadMeshMatrix(0xB);
		TransformVertex(&forward.x, NULL);
		this->owner->RunCallback(eENEMYSOUND_HIT, &forward);
		PopMatrix();
		return;
	}
	this->flags &= ~eMEMBERFLAG_BOUNCED;
}

// Address: 0x000C83A0
// Status: matching
void CSquadEnemy::BounceForward() {
	if (this->speed < 25.0f / 18.0f) {
		this->fall = 0.46296296f;
		this->state = STATE_FLY_FORWARD_SOFT;
		this->animation_state = ANIMATION_FLY_FORWARD_SOFT;
		this->speed = this->speed * 1.5f;
	} else {
		this->fall = 0.9259259f;
		this->state = STATE_FLY_FORWARD_HARD;
		this->animation_state = ANIMATION_FLY_FORWARD_HARD;
		this->speed = this->speed + this->speed;
	}
}

// Address: 0x000C8400
// Status: matching
void CSquadEnemy::BounceBackward() {
	if (this->speed < 25.0f / 18.0f) {
		this->fall = 0.46296296f;
		this->state = STATE_FLY_BACKWARD_SOFT;
		this->animation_state = ANIMATION_FLY_BACKWARD_SOFT;
		this->speed = this->speed * 1.5f;
	} else {
		this->fall = 0.9259259f;
		this->state = STATE_FLY_BACKWARD_HARD;
		this->animation_state = ANIMATION_FLY_BACKWARD_HARD;
		this->speed = this->speed + this->speed;
	}
}

inline void CSquadEnemy::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000C8460
// Status: matching
void CSquadEnemy::BounceRight() {
	this->animation_state = ANIMATION_FLY_RIGHT;
	this->state = STATE_FLY_RIGHT;
	if (this->speed < 25.0f / 18.0f) {
		this->fall = 0.46296296f;
		this->speed = this->speed * 1.5f;
	} else {
		this->fall = 0.9259259f;
		this->speed = this->speed + this->speed;
	}
}

// Address: 0x000C84B0
// Status: matching
void CSquadEnemy::BounceLeft() {
	this->animation_state = ANIMATION_FLY_LEFT;
	this->state = STATE_FLY_LEFT;
	if (this->speed < 25.0f / 18.0f) {
		this->fall = 0.46296296f;
		this->speed = this->speed * 1.5f;
	} else {
		this->fall = 0.9259259f;
		this->speed = this->speed + this->speed;
	}
}

// Address: 0x000C8500
// Status: matching
BOOL CSquadEnemy::TryGrabPlayer() {
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	if (player != NULL && g_missionGeometry->IsPlayerReachable()) {
		for (UINT i = 0; i < 3; i++) {
			if (player->holdSlots[i] == 0) {
				player->holdSlots[i] = 1;
				this->flags = (this->flags & ~(eMEMBERFLAG_DIVES | eMEMBERFLAG_GETSUP | eMEMBERFLAG_THROWN | eMEMBERFLAG_LIES |
					eMEMBERFLAG_INPLACE | eMEMBERFLAG_TOUCHED | eMEMBERFLAG_ATTACKS)) | eMEMBERFLAG_CLINGS;
				this->state = STATE_CLING_TO_PLAYER;
				this->animation_state = ANIMATION_GRAB;
				this->draggedDistance = 0.0f;
				this->slot = i;
				this->jumpsLeft = 10;
				this->fall = 0.0f;
				this->speed = 0.0f;
				g_pointRegistry.SetPointEnabled(this->point, 0);
				this->queries[1].mask |= eSURFACEMASK_ENEMYFLOORS;
				vCopy(&this->sweepTo, &this->position);
				this->sweepTo.y += this->sweepTo.w;
				return TRUE;
			}
		}
	}
	return FALSE;
}

// A step along the direction
static inline void moveAhead(CSquadEnemy * enemy) {
	enemy->nextPosition.x = enemy->direction.x * enemy->speed + enemy->nextPosition.x;
	enemy->nextPosition.y = enemy->fall + enemy->nextPosition.y;
	enemy->nextPosition.z = enemy->direction.z * enemy->speed + enemy->nextPosition.z;
}

// Address: 0x000C8600
// Status: matching
void CSquadEnemy::AdvanceNextPosition() {
	if (this->flags & eMEMBERFLAG_THROWN) {
		moveAhead(this);
		return;
	}
	this->nextPosition.x = this->motion.x * this->speed + this->nextPosition.x;
	this->nextPosition.y = this->fall + this->nextPosition.y;
	this->nextPosition.z = this->motion.z * this->speed + this->nextPosition.z;
}

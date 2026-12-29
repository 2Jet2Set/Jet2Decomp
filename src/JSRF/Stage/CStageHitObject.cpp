/* JSRF Decompilation: JSRF/Stage/CStageHitObject.cpp
Object 0x000B8230-0x000B99CC: the action CStageHitObject (vtable 0x001CD998).
*/

#include "CStageHitObject.hpp"
#include "CStageChildObject.hpp" // CStageChildObject, the action made for each child (SetParent)
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x000B8230
// Status: matching
// Copies the placement and the record it selects, and makes the models,
// motions and the collider (a sphere, or a box when the record has one). It
// then makes the actions the record lists as children. Without a placement
// the action deletes itself; without a model it goes to state 7.
CStageHitObject::CStageHitObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement)
	: CActBase(lpParent, ActID, Flags) {
	if (placement == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	} else {
		this->placement = *placement;
		UINT file = placement->id >> 10;
		if (file < 5) {
			this->fileIndex = file + 1;
		} else {
			this->fileIndex = 0;
		}
		UINT entry = placement->id - (file << 10);
		StageHitRecord * table = (StageHitRecord *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_RECORDS, 6);
		this->data = table[entry];
		this->inView = 1;
		this->regionVisible = 0;
		this->visible = 1;
		this->model = NULL;
		this->model2 = NULL;
		this->shown = NULL;
		this->unused_0x74 = 0;
		this->collider.parts = NULL;
		this->box.parts = NULL;
		this->unused_0x78 = -1;
		this->motions[0] = NULL;
		this->motions[1] = NULL;
		this->blend = NULL;
		this->region = -1;
		this->lightValue = 0.0f;
		PushIdentityMatrix();
		TranslateCoord(&this->placement.position.x);
		RotateCoord(this->placement.angles, 0);
		TranslateCoord(&this->data.offset.x);
		D3DVECTOR4 here;
		GetTranslate(&here.x);
		GetRotationCoord(this->baseAngles, 0);
		PopMatrix();
		this->position.x = here.x;
		this->position.y = here.y;
		this->position.z = here.z;
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->angles[0] = 0;
		this->angles[1] = 0;
		this->angles[2] = 0;
		this->scale[2] = this->placement.scale[2];
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->lift = 0.0f;
		this->state = STATE_SET_UP;
		this->stateFrames = 0;
		this->flags = 0;
		this->alpha = 0xFF;
		this->radius = 0.0f;
		this->childCount = 0;
		this->soundHandle = -1;
		this->model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.modelKey);
		if (this->data.model2Key != -1) {
			this->model2 = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.model2Key);
		} else {
			this->flags |= FLAG_ONE_MODEL;
		}
		this->shown = this->model;
		if (this->model != NULL) {
			this->radius = this->model->meshes->sphere.w;
		} else {
			this->state = STATE_GONE;
		}
		this->frame = 0.0f;
		if (this->data.motionKey != -1) {
			this->motions[0] = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MOTION, this->data.motionKey);
		}
		this->motion = this->motions[0];
		if (this->data.motion2Key != -1) {
			this->motions[1] = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MOTION, this->data.motion2Key);
		}
		if (this->data.motionKey != -1 && this->data.motion2Key != -1) {
			// The second argument is a member of the model that is not declared
			this->blend = NewAnimation(this->motions[0], this->shown->matrixCount);
		}
		this->collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
		this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
		this->collider.parts->subtype = 0;
		this->collider.parts->sphere.w = this->radius;
		this->collider.partCnt = 1;
		if (this->data.boxKey != -1) {
			this->boxTemplate = (ColliderBoxPart *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_BOXPART, this->data.boxKey);
			this->box.parts = (ColliderBoxPart *)operator new(sizeof(ColliderBoxPart));
			this->box.parts->type = eCOLLIDERTYPE_OBJECT;
			this->box.parts->subtype = 0;
			this->box.partCnt = 1;
		}
		for (int i = 0; i < 16; i++) {
			this->childActions[i] = (eACTID)0;
		}
		CStageObjectManager * act = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
		if (act != NULL) {
			StageObjectSpawn spawn;
			spawn.placement = *placement;
			spawn.kind = 0x17;
			for (int k = 0; k < 16; k++) {
				if (this->data.children[k] != -1) {
					spawn.placement.id = this->data.children[k];
					this->childActions[k] = act->SpawnFromRecord(&spawn, 0, -1, -1);
					CStageChildObject * child = (CStageChildObject *)g_lpActMan->GetAction(this->childActions[k]);
					child->SetParent(this->m_ActID);
					this->childCount++;
				}
			}
		}
	}
}

// Address: 0x000B9940
// Status: matching
// CStageHitObject::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000B9960
// Status: matching
void CStageHitObject::Exec0Default() {
	if (!(this->data.flags & RECORD_FIXED)) {
		this->UpdateKnocked();
	} else {
		this->UpdateFixed();
	}
}

// Address: 0x000B9980
// Status: matching
void CStageHitObject::Exec1Default() {
	if ((this->data.flags & RECORD_PASSES) && this->state == STATE_FLY && this->inView == 0) {
		this->state = STATE_GONE;
	}
	if (!(this->data.flags & RECORD_FIXED)) {
		this->ResolveContact();
	} else {
		this->BreakOnContact();
	}
	this->regionVisible = 0;
	this->inView = 0;
	this->visible = 0;
}

// Slots 4 to 6 and 12 to 15: bodies that the linker folded into other objects.
inline void CStageHitObject::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageHitObject::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageHitObject::Exec0Event() {
	this->Exec0Default();
}

inline void CStageHitObject::Exec1Event() {
	this->Exec1Default();
}

inline void CStageHitObject::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Address: 0x000B8610
// Status: matching
// Deletes the actions it made, then frees the colliders and the blend motion.
CStageHitObject::~CStageHitObject() {
	for (int k = 0; k < 16; k++) {
		if (this->childActions[k] != 0) {
			CActBase * child = g_lpActMan->GetAction(this->childActions[k]);
			if (child != NULL) {
				child->SetDelete(child);
				child->SetDeleteChild(child->m_lpChild);
			}
		}
	}
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
	if (this->box.parts != NULL) {
		delete this->box.parts;
	}
	if (this->blend != NULL) {
		FreeAnimation(this->blend);
	}
}

// Address: 0x000B86E0
// Status: matching
// Pass 2 places the object and records its depth (the nearest corner of its
// box, or its origin) and whether it is visible; pass 3 draws the model with
// the matrix stored then, alpha blended while it fades.
void CStageHitObject::DrawListDefault(unsigned phase) {
	BOOL blend = g_alphaBlendEnabled;
	if (this->region == -1 || !g_stageRegions.IsVisible(this->region)) {
		return;
	}
	this->regionVisible = 1;
	if (this->state == STATE_GONE) {
		return;
	}
	switch (phase) {
	case eDRAWPHASE_SORTED1:
		if (!(this->data.flags & RECORD_NO_FADE) && (this->visibility == eMODELVISIBILITY_FAR || this->visibility == eMODELVISIBILITY_HIDDEN)) {
			break;
		}
		if (this->shown == NULL) {
			break;
		}
		if (this->flags & FLAG_GONE) {
			break;
		}
		if (!(this->data.flags & RECORD_NO_FADE) && (this->visibility == eMODELVISIBILITY_FADES || this->alpha < 0xFF)) {
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			if (this->alpha < 0xFF) {
				this->shown->alphaOverride = (float)this->alpha * 0.003921569f;
			} else {
				this->shown->alphaOverride = DepthFade(this->depth);
			}
		}
		if (this->alpha >= 0xFF) {
			if (this->data.flags & RECORD_BLENDED) {
				if (g_alphaBlendEnabled != TRUE) {
					g_alphaBlendEnabled = TRUE;
					g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
				}
			} else if (g_alphaBlendEnabled != FALSE) {
				g_alphaBlendEnabled = FALSE;
				g_pMGameGLInterface->setAlphaBlendEnabled(FALSE);
			}
		}
		PushMatrix();
		LoadMatrix(this->matrix);
		if (this->data.flags & RECORD_NO_CULLING) {
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
		}
		this->shown->stage1VOffset = this->lightValue;
		this->shown->Draw(this->motion, this->frame);
		if (this->data.flags & RECORD_NO_CULLING) {
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
		}
		PopMatrix();
		if (!(this->data.flags & RECORD_NO_FADE) && (this->visibility == eMODELVISIBILITY_FADES || this->alpha < 0xFF)) {
			this->shown->alphaOverride = -1.0f;
		}
		if (g_alphaBlendEnabled != blend) {
			g_alphaBlendEnabled = blend;
			g_pMGameGLInterface->setAlphaBlendEnabled(blend);
		}
		break;
	case eDRAWPHASE_DEPTH1: {
		PushMatrix();
		TranslateCoord(&this->position.x);
		if (!(this->data.flags & RECORD_NO_LIFT)) {
			TranslateY(this->lift * -1.0f);
		}
		RotateCoord(this->baseAngles, 0);
		RotateCoord(this->angles, 0);
		ScaleCoord(this->scale);
		float depth;
		D3DVECTOR corner[8];
		if (this->alpha < 0xFF && !(this->data.flags & RECORD_DEPTH_OF_CENTRE)) {
			for (int i = 0; i < 8; i++) {
				TransformVertex(&corner[i].x, &this->data.corners[i].x);
				if (i == 0) {
					depth = corner[0].z;
				} else if (corner[i].z > 0.0f && corner[i].z < depth) {
					depth = corner[i].z;
				}
			}
		} else {
			corner[0].x = 0.0f;
			corner[0].y = 0.0f;
			corner[0].z = 0.0f;
			TransformVertex(&corner[0].x, &corner[0].x);
			depth = corner[0].z;
		}
		this->visibility = GetModelVisibility(this->shown, &this->depth);
		if ((this->data.flags & RECORD_PASSES) && (this->state != STATE_FLY || this->visibility == eMODELVISIBILITY_FULL || this->visibility == eMODELVISIBILITY_FADES)) {
			this->inView = 1;
		}
		if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN) {
			this->visible = 1;
		}
		this->m_fZ = depth;
		StoreMatrix(this->matrix);
		PopMatrix();
		break;
	}
	}
}

// Address: 0x000B8A60
// Status: matching
// The update of an object that can be knocked away. States: 1 stands, 3 flies and turns to rest, 4 blends to its
// second motion, 5 plays that, 6 fades out, 7 gone. An object without a second motion fades at once.
void CStageHitObject::UpdateKnocked() {
	BOOL ok = TRUE;
	int spin;
	switch (this->state) {
	case STATE_SET_UP: {
		this->state = STATE_REST;
		D3DVECTOR * v = &this->position;
		this->previous.x = this->position.x;
		this->previous.y = this->position.y;
		this->previous.z = this->position.z;
		this->lastPosition.x = this->position.x;
		this->lastPosition.y = this->position.y;
		this->lastPosition.z = this->position.z;
		this->angles[0] = 0;
		this->angles[1] = 0;
		this->angles[2] = 0;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->shown = this->model;
		this->stateFrames = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		this->alpha = 0xFF;
		this->query.mask = 0xF;
		this->collider.parts->sphere.x = this->previous.x;
		this->collider.parts->sphere.y = this->previous.y;
		this->collider.parts->sphere.z = this->previous.z;
		this->collider.parts->velocity = this->velocity;
		this->sphereQuery.collider = &this->collider;
		this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
		this->sphereQuery.mask1 = 0x800;
		if (this->data.boxKey != -1) {
			PushMatrix();
			TranslateCoord(&v->x);
			RotateCoord(this->baseAngles, 0);
			RotateCoord(this->angles, 0);
			ScaleCoord(this->scale);
			for (int i = 0; i < 8; i++) {
				TransformVertex(&this->box.parts->corners[i].x, &this->boxTemplate->corners[i].x);
			}
			PopMatrix();
			this->box.parts->velocity = this->velocity;
			this->boxQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->boxQuery.mask1 = 1 << eCOLLIDERTYPE_OBJECT;
			this->boxQuery.collider = &this->box;
		}
		this->region = g_stageRegions.FindRegion(v, this->region);
		this->lightValue = g_stageRegions.GetLightValue(v, this->region);
	}
		// fall through
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			if (this->data.boxKey == -1) {
				g_collisionManager.SphereColliderBounds(&this->collider);
				g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
			} else {
				g_collisionManager.BoxColliderBounds(&this->box);
				g_collisionManager.addColliderBoxQuery(&this->boxQuery);
			}
		}
		break;
	case 2:
		break;
	case STATE_FLY:
		this->velocity.y = this->velocity.y - this->data.gravity;
		if (this->velocity.y < -this->radius) {
			this->velocity.y = -this->radius;
		}
		this->position.x = this->velocity.x + this->position.x;
		this->position.y = this->velocity.y + this->position.y;
		this->position.z = this->velocity.z + this->position.z;
		if (!(this->data.flags & RECORD_NO_TURN)) {
			ok = TRUE;
			if (FAbs(this->velocity.z) >= this->data.spinSpeedZ) {
				spin = rint(this->velocity.z);
				float rate = (float)spin * 5.0f;
				this->angles[0] = AddTurn(this->angles[0], (int)(rate * 182.04445f));
			} else {
				int turn = this->angles[0];
				int target = (int)(this->data.rest[0] * -182.04445f);
				int diff = -turn - target;
				if (diff > 0x38E) {
					this->angles[0] = AddTurn(turn, 0x38E);
					ok = FALSE;
				} else if (diff < -0x38E) {
					this->angles[0] = AddTurn(turn, -0x38E);
					ok = FALSE;
				} else {
					this->angles[0] = (int)(this->data.rest[0] * 182.04445f);
				}
			}
			if (FAbs(this->velocity.x) >= this->data.spinSpeedX) {
				spin = rint(this->velocity.x);
				float rate = (float)spin * -5.0f;
				this->angles[2] = AddTurn(this->angles[2], (int)(rate * 182.04445f));
			} else {
				int turn = this->angles[2];
				int target = (int)(this->data.rest[2] * -182.04445f);
				int diff = -turn - target;
				if (diff > 0x38E) {
					this->angles[2] = AddTurn(turn, 0x38E);
					ok = FALSE;
				} else if (diff < -0x38E) {
					this->angles[2] = AddTurn(turn, -0x38E);
					ok = FALSE;
				} else {
					this->angles[2] = (int)(this->data.rest[2] * 182.04445f);
				}
			}
			int turn = this->angles[1];
			int target = (int)(this->data.rest[1] * -182.04445f);
			int diff = -turn - target;
			if (diff > 0x38E) {
				this->angles[1] = turn + 0x38E;
				ok = FALSE;
			} else if (diff < -0x38E) {
				this->angles[1] = turn - 0x38E;
				ok = FALSE;
			} else {
				this->angles[1] = (int)(this->data.rest[1] * 182.04445f);
			}
		} else {
			this->flags |= FLAG_ON_STAGE;
		}
		if ((this->flags & FLAG_ON_STAGE) && ok == TRUE
			&& FAbs(this->previous.x - this->position.x) <= 0.001f
			&& FAbs(this->previous.y - this->position.y) <= 0.002f
			&& FAbs(this->previous.z - this->position.z) <= 0.001f) {
			this->velocity.x = 0.0f;
			this->velocity.y = 0.0f;
			this->velocity.z = 0.0f;
			if (this->motions[1] == NULL) {
				this->state = STATE_FADE_OUT;
			} else if (this->motions[0] == NULL) {
				this->motion = NULL;
				this->state = STATE_PLAY_SECOND;
			} else {
				this->blendStartFrame = this->frame;
				this->motion = this->blend;
				this->frame = 0.0f;
				this->blendWeight = 0.0f;
				PoseTreeBlend(this->shown->meshes, this->blend, 0, this->motions[0], this->blendStartFrame, this->motions[1], 0, 0.0f);
				this->state = STATE_BLEND;
			}
		} else {
			if (this->motions[0] != NULL) {
				this->frame += 1.0f;
				if (this->frame >= (float)this->motions[0]->frames - 1.0f) {
					this->frame = 0.0f;
				}
			}
			this->previous.x = this->position.x;
			this->previous.y = this->position.y;
			this->previous.z = this->position.z;
			if (!(this->data.flags & RECORD_PASSES)) {
				g_collisionManager.makeAABB(&this->query.bounds, &this->previous, 1, this->collider.parts->sphere.w);
				g_collisionManager.addQuery(&this->query, -1);
			}
			if (!(this->data.flags & RECORD_NO_LIFT)) {
				float extent[2];
				extent[0] = FAbs(Cos(this->angles[0]) * this->data.corners[0].y * 1.4f);
				extent[1] = FAbs(Sin(this->angles[2]) * this->data.corners[0].x * 1.4f);
				if (extent[0] > extent[1]) {
					this->lift = extent[0];
				} else {
					this->lift = extent[1];
				}
				this->lift = this->radius - FAbs(this->lift);
			}
		}
		break;
	case STATE_BLEND:
		PoseTreeBlend(this->shown->meshes, this->blend, 0, this->motions[0], this->blendStartFrame, this->motions[1], 0, this->blendWeight);
		this->blendWeight += 0.2f;
		if (this->blendWeight >= 1.0f) {
			this->motion = this->motions[1];
			this->state = STATE_PLAY_SECOND;
		}
		break;
	case STATE_PLAY_SECOND:
		this->frame += 1.0f;
		if (this->frame >= (float)this->motions[1]->frames - 1.0f) {
			this->frame = (float)this->motions[1]->frames - 1.0f;
			this->state = STATE_FADE_OUT;
		}
		break;
	case STATE_FADE_OUT:
		this->alpha -= 5;
		if (this->alpha < 0) {
			this->alpha = 0;
			this->state = STATE_GONE;
			this->flags |= FLAG_GONE;
		}
		break;
	}
	this->flags &= ~FLAG_ON_STAGE;
}

// Address: 0x000B9270
// Status: matching
void CStageHitObject::UpdateFixed() {
	switch (this->state) {
	case STATE_SET_UP: {
		this->previous.x = this->position.x;
		this->previous.y = this->position.y;
		this->previous.z = this->position.z;
		this->lastPosition.x = this->position.x;
		this->lastPosition.y = this->position.y;
		this->lastPosition.z = this->position.z;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->shown = this->model;
		D3DVECTOR * v = &this->position;
		this->angles[0] = 0;
		this->angles[1] = 0;
		this->angles[2] = 0;
		this->stateFrames = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		this->state = STATE_REST;
		this->alpha = 0xFF;
		this->query.mask = 0xF;
		this->collider.parts->sphere.x = this->previous.x;
		this->collider.parts->sphere.y = this->previous.y;
		this->collider.parts->sphere.z = this->previous.z;
		this->collider.parts->velocity = this->velocity;
		this->sphereQuery.collider = &this->collider;
		this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
		this->sphereQuery.mask1 = 0x800;
		if (this->data.boxKey != -1) {
			PushMatrix();
			TranslateCoord(&v->x);
			RotateCoord(this->baseAngles, 0);
			RotateCoord(this->angles, 0);
			ScaleCoord(this->scale);
			for (int i = 0; i < 8; i++) {
				TransformVertex(&this->box.parts->corners[i].x, &this->boxTemplate->corners[i].x);
			}
			PopMatrix();
			this->box.parts->velocity = this->velocity;
			this->boxQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->boxQuery.mask1 = 1 << eCOLLIDERTYPE_OBJECT;
			this->boxQuery.collider = &this->box;
		}
		this->region = g_stageRegions.FindRegion(v, this->region);
		this->lightValue = g_stageRegions.GetLightValue(v, this->region);
	}
		// fall through
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			if (this->data.boxKey == -1) {
				g_collisionManager.SphereColliderBounds(&this->collider);
				g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
			} else {
				g_collisionManager.BoxColliderBounds(&this->box);
				g_collisionManager.addColliderBoxQuery(&this->boxQuery);
			}
		}
		break;
	}
}

// Address: 0x000B94B0
// Status: matching
// In state 1 the first contact with a player sets the speed from its normal (at most 2.0) and starts state 3,
// where the object bounces off the stage it touches.
void CStageHitObject::ResolveContact() {
	switch (this->state) {
	case STATE_FLY: {
		if (this->data.flags & RECORD_PASSES) {
			this->inView = 0;
			this->regionVisible = 0;
			return;
		}
		if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
			CollisionPlane plane;
			D3DVECTOR in;
			D3DVECTOR out;
			void * found;
			if (g_collisionManager.TraceSphere(&this->query.results, &this->previous, this->collider.parts->sphere.w, &this->contacts, 0xFFFF, -1)) {
				if (!PickContact(&this->contacts, &found)) {
					SegmentStageHit * contact = (SegmentStageHit *)found;
					MakePlane((float *)&plane, (float *)&contact->vertices[0], (float *)&contact->vertices[1], (float *)&contact->vertices[2]);
					if (vDot(&plane.normal, &this->velocity) < 0.0f) {
						in.x = contact->point.x + this->velocity.x;
						in.y = contact->point.y + this->velocity.y;
						in.z = contact->point.z + this->velocity.z;
						DistanceToPlane((float *)&out, (float *)&in, (float *)&plane);
						this->velocity.x = ((out.x - in.x) * 1.5f + in.x) - contact->point.x;
						this->velocity.y = (((out.y - in.y) * (1.5f - this->data.gravity)) + in.y) - contact->point.y;
						this->velocity.z = ((out.z - in.z) * 1.5f + in.z) - contact->point.z;
					}
					this->position.x = contact->offset.x + this->position.x;
					this->position.y = contact->offset.y + this->position.y;
					this->position.z = contact->offset.z + this->position.z;
				}
				this->flags |= FLAG_ON_STAGE;
				this->velocity.x -= this->velocity.x * this->data.friction;
				this->velocity.z -= this->velocity.z * this->data.friction;
			}
		}
		this->lastPosition = this->previous;
		break;
	}
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			ColliderResult * hit;
			if (this->data.boxKey == -1) {
				hit = this->sphereQuery.results;
			} else {
				hit = this->boxQuery.results;
			}
			if (hit != NULL) {
				for (; hit != NULL; hit = hit->next) {
					if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
						break;
					}
				}
				if (hit == NULL) {
					return;
				}
				float n = vNorm(&hit->otherVelocity) * 0.7f;
				this->velocity.x = n * hit->normal.x * -2.0f;
				if (this->velocity.x >= 2.0f) {
					this->velocity.x = 2.0f;
				}
				this->velocity.y = FAbs(n * hit->normal.y * 1.5f);
				if (this->velocity.y >= 2.0f) {
					this->velocity.y = 2.0f;
				}
				this->velocity.z = n * hit->normal.z * -2.0f;
				if (this->velocity.z >= 2.0f) {
					this->velocity.z = 2.0f;
				}
				this->flags |= FLAG_HIT;
				if (!(this->flags & FLAG_ONE_MODEL)) {
					this->shown = this->model2;
				}
				if (this->data.soundCue != -1) {
					this->soundHandle = PlayObjectSound(this->fileIndex, 0, this->data.soundCue, &this->position, this->soundHandle);
				}
				this->state = STATE_FLY;
			}
		}
		break;
	}
}

// Address: 0x000B97E0
// Status: matching
void CStageHitObject::BreakOnContact() {
	switch (this->state) {
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			ColliderResult * hit;
			if (this->data.boxKey == -1) {
				hit = this->sphereQuery.results;
			} else {
				hit = this->boxQuery.results;
			}
			if (hit != NULL) {
				for (; hit != NULL; hit = hit->next) {
					if (hit->otherType == eCOLLIDERTYPE_PLAYER || hit->otherType == eCOLLIDERTYPE_ENEMY) {
						break;
					}
				}
				if (hit == NULL) {
					return;
				}
				float n = vNorm(&hit->otherVelocity) * 0.7f;
				if (n > 0.01f) {
					this->velocity.x = n * hit->otherVelocity.x;
					this->velocity.y = n * hit->otherVelocity.y;
					this->velocity.z = n * hit->otherVelocity.z;
					float * v = &this->velocity.x;
					for (int i = 0; i < 3; i++) {
						if (v[i] > 1.5f) {
							v[i] = 1.5f;
						} else if (v[i] < -1.5f) {
							v[i] = -1.5f;
						}
					}
					this->flags |= FLAG_HIT;
					if (!(this->flags & FLAG_ONE_MODEL)) {
						this->shown = this->model2;
					}
					if (this->data.flags & RECORD_VANISHES) {
						this->state = STATE_GONE;
					} else {
						this->state = STATE_FLY;
					}
					if (this->data.soundCue != -1) {
						this->soundHandle = PlayObjectSound(this->fileIndex, 0, this->data.soundCue, &this->position, this->soundHandle);
					}
				}
			}
		}
		break;
	}
}

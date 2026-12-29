/* JSRF Decompilation: JSRF/Actor/CStageCarObject.cpp
CStageCarObject, a parked car of the stage.
*/

#include "CStageCarObject.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"

// Address: 0x000BB4C0
// Status: matching
// Without a placement or a model the action deletes itself.
CStageCarObject::CStageCarObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement, int stageID, int unused, int unused2)
	: CActBase(lpParent, ActID, Flags) {
	this->stageID = stageID;
	this->model = NULL;
	this->motion = NULL;
	this->collisionFile = NULL;
	this->collider.parts = NULL;
	this->hasTag = 0;
	this->handle = -1;
	this->frame = 0.0f;
	if (placement == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	} else {
		this->placement = *placement;
		UINT file = placement->id >> 10;
		UINT fileIndex;
		if (file < 5) {
			fileIndex = file + 1;
		} else {
			fileIndex = 0;
		}
		UINT entry = placement->id - (file << 10);
		StageCarRecord * table = (StageCarRecord *)FileGet(eFILETYPE_CAROBJ, fileIndex, eCAROBJDATA_RECORDS, 2);
		this->data = table[entry];
		for (int i = 0; i < 3; i++) {
			this->angles[i] = 0;
			this->scale[i] = 1.0f;
		}
		this->position.x = 0.0f;
		this->position.y = 0.0f;
		this->position.z = 0.0f;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->state = STATE_SET_UP;
		this->counter = 0;
		this->flags = 0;
		this->alpha = 0xFF;
		this->soundHandle = -1;
		this->model = (CModel *)FileGet(eFILETYPE_CAROBJ, fileIndex, eCAROBJDATA_MODEL1, this->data.modelKey);
		if (this->model != NULL) {
			this->model->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
			if (this->data.radius == 0.0f) {
				this->radius = this->model->meshes->sphere.w;
			} else {
				this->radius = this->data.radius;
			}
			this->collisionFile = (CollisionTreeNode *)FileGet(eFILETYPE_CAROBJ, fileIndex, eCAROBJDATA_COLLISIONTREE, this->data.modelKey);
			if (this->collisionFile != NULL) {
				this->collision = g_collisionManager.MakeObject(this->collisionFile, -1);
				this->entry.collision = this->collision;
			}
			this->collider.parts = new ColliderSpherePart;
			this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
			this->collider.parts->subtype = 0;
			this->collider.parts->sphere.radius = this->data.radiusScale * this->radius;
			this->collider.partCnt = 1;
		} else {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	}
}

// Address: 0x000BB710
// Status: matching
CStageCarObject::~CStageCarObject() {
	if (this->collisionFile != NULL) {
		g_collisionManager.RemoveObject(this->collision);
	}
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
	if (this->hasTag != 0) {
		g_lpTagManager.RemoveTag(this->tagID);
	}
}

inline void CStageCarObject::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageCarObject::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageCarObject::Exec0Event() {
	this->Exec0Default();
}

inline void CStageCarObject::Exec1Event() {
	this->Exec1Default();
}

inline void CStageCarObject::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Address: 0x000BB7B0
// Status: matching
void CStageCarObject::Exec0Default() {
	switch (this->state) {
	case STATE_SET_UP:
		this->state = STATE_REST;
		this->position.x = this->placement.position.x;
		this->position.y = this->placement.position.y;
		this->position.z = this->placement.position.z;
		this->angles[0] = this->placement.angles[0];
		this->angles[1] = this->placement.angles[1];
		this->angles[2] = this->placement.angles[2];
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->scale[2] = this->placement.scale[2];
		this->previous.x = this->placement.position.x;
		this->previous.y = this->placement.position.y;
		this->previous.z = this->placement.position.z;
		this->startPosition.x = this->placement.position.x;
		this->startPosition.y = this->placement.position.y;
		this->startPosition.z = this->placement.position.z;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->alpha = 0xFF;
		this->counter = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		g_collisionManager.SphereColliderBounds(&this->collider);
		this->collider.parts->sphere.centre.x = this->previous.x;
		this->collider.parts->sphere.centre.y = this->previous.y;
		this->collider.parts->sphere.centre.z = this->previous.z;
		this->collider.parts->velocity = this->velocity;
		this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
		this->sphereQuery.mask1 = 0x800;
		this->sphereQuery.collider = &this->collider;
		PushMatrix();
		IdentityMatrix();
		TranslateCoord(&this->position.x);
		RotateCoord(this->angles, 0);
		g_collisionManager.PoseObject(this->collision);
		g_collisionManager.PoseObject(this->collision);
		PopMatrix();
		this->handle = g_stageRegions.FindRegion(&this->position, this->handle);
	case STATE_REST:
		if (this->handle != -1 && g_stageRegions.IsVisible(this->handle)) {
			if (this->collision->riderCnt > 0) {
				this->flags |= FLAG_RIDDEN;   // a defect: set ahead of the test, so the sound never plays
				if (!(this->flags & FLAG_RIDDEN) && this->data.effect != -1) {
					this->soundHandle = PlayObjectSound(this->fileIndex, 0, this->data.effect, &this->position, this->soundHandle);
				}
			} else {
				this->flags &= ~FLAG_RIDDEN;
			}
			g_collisionManager.registerObjectCollisions(&this->entry);
		}
		break;
	case 3:
		g_collisionManager.registerObjectCollisions(&this->entry);
		break;
	case STATE_FADE_OUT:
		this->alpha -= 4;
		if (this->alpha < 0) {
			this->alpha = 0;
			this->state = STATE_SET_UP;
		}
		break;
	case STATE_DELETE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// The search of CSysTagManager::FindTag
inline CSysTagManagerChild * CSysTagManager::find(UINT id) {
	UINT idx = id & 0xFF;
	CSysTagManagerChild * tag = this->byID[idx];
	while (tag != NULL) {
		if (tag->id == id) {
			return tag;
		}
		tag = tag->nextByID;
	}
	return NULL;
}

// Address: 0x000BBA40
// Status: matching
// When the camera is within 200 the sign over the tag splits, one going to each of its marks.
void CStageCarObject::DrawListDefault(unsigned phase) {
	if (this->handle != -1 && g_stageRegions.IsVisible(this->handle)) {
		switch (phase) {
		case eDRAWPHASE_SORTED1: {
			PushMatrix();
			LoadMatrix(this->matrix);
			UINT j = 0;
			if (this->model != NULL) {
				this->model->Draw(this->motion, this->frame);
			}
			PopMatrix();
			if (this->hasTag != 0) {
				CSysTagManagerChild * tag = g_lpTagManager.find(this->tagID);
				if (tag->active != 0) {
					PushMatrix();
					float dist = vDist(&g_lpActMan->m_pCurrentDraw->cameraPosition, &this->tagPosition);
					if (dist < 200.0f) {
						this->fade = this->fade + (1.0f / 30.0f);
						if (this->fade > 1.0f) {
							this->fade = 1.0f;
						}
					} else {
						this->fade = this->fade - (1.0f / 30.0f);
						if (this->fade < 0.0f) {
							this->fade = 0.0f;
						}
					}
					if (this->fade > 0.0f) {
						for (j = 0; j < tag->GMarkCnt; j++) {
							if (((tag->frontTagState >> j * 3) & 7) == eMARK_UNPAINTED) {
								D3DVECTOR position;
								position.x = (tag->marks[j].position.x - this->tagPosition.x) * this->fade + this->tagPosition.x;
								position.y = (tag->marks[j].position.y - this->tagPosition.y) * this->fade + this->tagPosition.y;
								position.z = (tag->marks[j].position.z - this->tagPosition.z) * this->fade + this->tagPosition.z;
								PushMatrix();
								TranslateCoord(&position.x);
								this->tagModel->Draw(this->tagMotion, this->tagFrame);
								PopMatrix();
							}
						}
					} else {
						PushMatrix();
						TranslateCoord(&this->tagPosition.x);
						this->tagModel->Draw(this->tagMotion, this->tagFrame);
						PopMatrix();
					}
					PopMatrix();
				}
			}
			break;
		}
		case eDRAWPHASE_DEPTH1:
			PushMatrix();
			TranslateCoord(&this->position.x);
			RotateCoord(this->angles, 0);
			ScaleCoord(this->scale);
			StoreMatrix(this->matrix);
			this->visibility = GetModelVisibility(this->model, &this->depth);
			PopMatrix();
			this->m_fZ = this->depth;
			break;
		}
	}
}

// Address: 0x000BBCF0
// Status: matching
// CStageCarObject::`scalar_deleting_destructor', generated with the vtable.

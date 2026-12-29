/* JSRF Decompilation: JSRF/Stage/CStageParentObject.cpp
CStageParentObject, a stage object that places a list of others around itself.
*/

#include <string.h>
#include "CStageParentObject.hpp"
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"

// Address: 0x000AF090
// Status: matching
// Places the object, makes its model and collider, and makes the objects of the record's list around it, one
// action for each of their three kinds. Without a placement or a model the action deletes itself.
CStageParentObject::CStageParentObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement)
	: CActBase(lpParent, ActID, Flags) {
	this->regionVisible = 0;
	this->visible = 1;
	this->model = NULL;
	this->boxCollider.parts = NULL;
	this->collider.parts = NULL;
	this->madeActionIDs = NULL;
	this->regionHandle = -1;
	this->lightValue = 0.0f;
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
		ParentRecord * table = (ParentRecord *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_RECORDS, eSTAGEOBJRECORDS_PARENT);
		this->data = table[entry];
		PushIdentityMatrix();
		TranslateCoord(&this->placement.position.x);
		RotateCoord(this->placement.angles, 0);
		TranslateCoord(&this->data.offset.x);
		D3DVECTOR4 position;
		GetTranslate(&position.x);
		GetRotationCoord(this->angles, 0);
		PopMatrix();
		this->position.x = position.x;
		this->position.y = position.y;
		this->position.z = position.z;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->state = STATE_SET_UP;
		this->stateFrames = 0;
		this->unused_0x44 = 0;
		this->alpha = 0xFF;
		this->soundHandle = -1;
		this->model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.modelKey);
		if (this->model != NULL) {
			this->radius = this->model->meshes->sphere.w;
			if (this->data.boxKey != -1) {
				this->boxTemplate = (ColliderBoxPart *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_BOXPART, this->data.boxKey);
				this->boxCollider.parts = (ColliderBoxPart *)operator new(sizeof(ColliderBoxPart));
				this->boxCollider.parts->type = eCOLLIDERTYPE_OBJECT;
				this->boxCollider.parts->subtype = 0;
				this->boxCollider.partCnt = 1;
			} else {
				this->collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
				this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
				this->collider.parts->subtype = 0;
				this->collider.parts->sphere.w = this->radius;
				this->collider.partCnt = 1;
			}
			StageObjectPlacement * fallingPlacements = NULL;
			StageObjectPlacement * tumblingPlacements = NULL;
			StageObjectPlacement * bouncingPlacements = NULL;
			this->fallingID = eACTID_NOTINDEXED;
			this->tumblingID = eACTID_NOTINDEXED;
			this->bouncingID = eACTID_NOTINDEXED;
			this->fallingCount = 0;
			this->tumblingCount = 0;
			this->bouncingCount = 0;
			this->madeActionIDs = (DWORD *)operator new(3 * sizeof(DWORD));
			memset(this->madeActionIDs, 0, 3 * sizeof(DWORD));
			CActBase * mission = g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
			this->entries = (ChildEntry *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_PATHORCHILDREN, this->data.entriesKey);
			UINT i;
			for (i = 0; i < this->data.entryCount; i++) {
				switch (this->entries[i].kind) {
				case 0:
					this->fallingCount++;
					break;
				case 2:
					this->tumblingCount++;
					break;
				case 7:
					this->bouncingCount++;
					break;
				}
			}
			if (this->fallingCount > 0) {
				fallingPlacements = (StageObjectPlacement *)operator new(this->fallingCount * sizeof(StageObjectPlacement));
			}
			if (this->tumblingCount > 0) {
				tumblingPlacements = (StageObjectPlacement *)operator new(this->tumblingCount * sizeof(StageObjectPlacement));
			}
			if (this->bouncingCount > 0) {
				bouncingPlacements = (StageObjectPlacement *)operator new(this->bouncingCount * sizeof(StageObjectPlacement));
			}
			if (mission != NULL) {
				this->fallingCount = 0;
				this->tumblingCount = 0;
				this->bouncingCount = 0;
				for (i = 0; i < this->data.entryCount; i++) {
					StageObjectSpawn spawn;
					float degrees;
					spawn.kind = this->entries[i].kind;
					spawn.placement.id = this->entries[i].id;
					PushMatrix();
					TranslateCoord(&this->position.x);
					RotateCoord(this->angles, 0);
					Translate(this->data.childOffset.x, this->data.childOffset.y, -this->data.childOffset.z);
					degrees = -this->data.angles[0];
					RotateX((int)(degrees * 182.04445f));
					degrees = -this->data.angles[1];
					RotateY((int)(degrees * 182.04445f));
					degrees = this->data.angles[2];
					RotateZ((int)(degrees * 182.04445f));

					Translate(this->entries[i].offset.x, this->entries[i].offset.y, -this->entries[i].offset.z);
					degrees = -this->entries[i].angles[0];
					RotateX((int)(degrees * 182.04445f));
					degrees = -this->entries[i].angles[1];
					RotateY((int)(degrees * 182.04445f));
					degrees = this->entries[i].angles[2];
					RotateZ((int)(degrees * 182.04445f));
					GetTranslate(&position.x);
					spawn.placement.position.x = position.x;
					spawn.placement.position.y = position.y;
					spawn.placement.position.z = position.z;
					GetRotationCoord(spawn.placement.angles, 0);
					PopMatrix();
					spawn.placement.scale[0] = 1.0f;
					spawn.placement.scale[1] = 1.0f;
					spawn.placement.scale[2] = 1.0f;
					switch (this->entries[i].kind) {
					case eSTAGEOBJECT_FALLING:
						fallingPlacements[this->fallingCount] = spawn.placement;
						this->fallingCount++;
						break;
					case eSTAGEOBJECT_TUMBLING:
						tumblingPlacements[this->tumblingCount] = spawn.placement;
						this->tumblingCount++;
						break;
					case eSTAGEOBJECT_BOUNCING:
						bouncingPlacements[this->bouncingCount] = spawn.placement;
						this->bouncingCount++;
						break;
					}
				}
			}
			if (fallingPlacements != NULL) {
				this->fallingID = MakeStageObjects(this, eSTAGEOBJECT_FALLING, fallingPlacements, this->fallingCount);
				for (i = 0; i < this->fallingCount; i++) {
					CFallingStageObjects * objects = (CFallingStageObjects *)g_lpActMan->GetAction(this->fallingID);
					if (objects != NULL) {
						objects->SetObjectFlags(i, 0, CFallingStageObjects::RECORD_PART, TRUE);
					}
				}
				delete fallingPlacements;
			}
			if (tumblingPlacements != NULL) {
				this->tumblingID = MakeStageObjects(this, eSTAGEOBJECT_TUMBLING, tumblingPlacements, this->tumblingCount);
				for (i = 0; i < this->tumblingCount; i++) {
					CTumblingStageObjects * objects = (CTumblingStageObjects *)g_lpActMan->GetAction(this->tumblingID);
					if (objects != NULL) {
						objects->SetObjectFlags(i, 0, CTumblingStageObjects::RECORD_PART, TRUE);
					}
				}
				delete tumblingPlacements;
			}
			if (bouncingPlacements != NULL) {
				this->bouncingID = MakeStageObjects(this, eSTAGEOBJECT_BOUNCING, bouncingPlacements, this->bouncingCount);
				for (i = 0; i < this->bouncingCount; i++) {
					CBouncingStageObjects * objects = (CBouncingStageObjects *)g_lpActMan->GetAction(this->bouncingID);
					if (objects != NULL) {
						objects->SetObjectFlags(i, 0, CBouncingStageObjects::RECORD_PART, TRUE);
					}
				}
				delete bouncingPlacements;
			}
		} else {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	}
}

// Address: 0x000AF790
// Status: matching
// madeActionIDs is never filled in, so nothing is deleted by it.
CStageParentObject::~CStageParentObject() {
	if (this->boxCollider.parts != NULL) {
		delete this->boxCollider.parts;
	}
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
	if (this->madeActionIDs != NULL) {
		for (int i = 0; i < 3; i++) {
			eACTID id = (eACTID)this->madeActionIDs[i];
			if (id != 0) {
				CActBase * action = g_lpActMan->GetAction(id);
				if (action != NULL) {
					action->SetDelete(action);
					action->SetDeleteChild(action->m_lpChild);
				}
			}
		}
		delete this->madeActionIDs;
	}
}

inline void CStageParentObject::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

inline void CStageParentObject::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageParentObject::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000AF860
// Status: matching
// Queues the box or the sphere while the object is in sight.
void CStageParentObject::Exec0Default() {
	switch (this->state) {
	case STATE_SET_UP:
		this->state = STATE_REST;
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->scale[2] = this->placement.scale[2];
		this->sphereCenter.x = this->position.x;
		this->sphereCenter.y = this->position.y;
		this->sphereCenter.z = this->position.z;
		this->homePosition.x = this->position.x;
		this->homePosition.y = this->position.y;
		this->homePosition.z = this->position.z;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->alpha = 0xFF;
		this->stateFrames = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		if (this->data.boxKey != -1) {
			PushMatrix();
			TranslateCoord(&this->position.x);
			RotateCoord(this->angles, 0);
			ScaleCoord(this->scale);
			for (int i = 0; i < 8; i++) {
				TransformVertex(&this->boxCollider.parts->corners[i].x, &this->boxTemplate->corners[i].x);
			}
			PopMatrix();
			this->boxCollider.parts->velocity = this->velocity;
			this->boxQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->boxQuery.mask1 = 0x800;
			this->boxQuery.collider = &this->boxCollider;
		} else {
			g_collisionManager.SphereColliderBounds(&this->collider);
			this->collider.parts->sphere.x = this->sphereCenter.x;
			this->collider.parts->sphere.y = this->sphereCenter.y;
			this->collider.parts->sphere.z = this->sphereCenter.z;
			this->collider.parts->velocity = this->velocity;
			this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->sphereQuery.mask1 = 0x800;
			this->sphereQuery.collider = &this->collider;
		}
		this->regionHandle = g_stageRegions.FindRegion(&this->position, this->regionHandle);
		this->lightValue = g_stageRegions.GetLightValue(&this->position, this->regionHandle);
		// fall through
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			if (this->data.boxKey != -1) {
				g_collisionManager.BoxColliderBounds(&this->boxCollider);
				g_collisionManager.addColliderBoxQuery(&this->boxQuery);
			} else {
				g_collisionManager.SphereColliderBounds(&this->collider);
				g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
			}
		}
		break;
	}
}

inline void CStageParentObject::Exec0Event() {
	this->Exec0Default();
}

// Address: 0x000AFA90
// Status: matching
// When the player hits the object, throws the objects made around it the way it was hit, each turned by up to
// 22.5 degrees on every axis and 0 to 2.5 times as fast. The object itself is then gone.
void CStageParentObject::Exec1Default() {
	switch (this->state) {
	case STATE_REST:
	if (this->regionVisible != 0 && this->visible != 0) {
		ColliderResult * result;
		if (this->data.boxKey != -1) {
			result = this->boxQuery.results;
		} else {
			result = this->sphereQuery.results;
		}
		for (; result != NULL; result = result->next) {
			if (result->otherType == eCOLLIDERTYPE_PLAYER) {
				D3DVECTOR * normal = &result->otherVelocity;
				float length = vNorm(normal);
				if (length > 0.01f) {

					UINT index0 = 0;
					UINT index2 = 0;
					UINT index7 = 0;
					for (int i = 0; i < (int)this->data.entryCount; i++) {
						D3DVECTOR direction;
						float degrees;
						PushIdentityMatrix();
						degrees = (g_stageObjectRng.get() - 0.5f) * 45.0f;
						RotateX((int)(degrees * 182.04445f));
						degrees = (g_stageObjectRng.get() - 0.5f) * 45.0f;
						RotateY((int)(degrees * 182.04445f));
						degrees = (g_stageObjectRng.get() - 0.5f) * 45.0f;
						RotateZ((int)(degrees * 182.04445f));
						TransformNormal(&direction.x, &normal->x);
						PopMatrix();
						vProd(&direction, &direction, g_stageObjectRng.get() * 2.5f);
						switch (this->entries[i].kind) {
						case 7: {
							CBouncingStageObjects * objects = (CBouncingStageObjects *)g_lpActMan->GetAction(this->bouncingID);
							if (objects != NULL) {
								objects->SetObjectFlags(index7, 1, CBouncingStageObjects::FLAG_THROWN, TRUE);
								objects->ThrowObject(index7, 0, &direction);
								index7++;
							}
							break;
						}
						case 2: {
							CTumblingStageObjects * objects = (CTumblingStageObjects *)g_lpActMan->GetAction(this->tumblingID);
							if (objects != NULL) {
								objects->SetObjectFlags(index2, 1, CTumblingStageObjects::FLAG_THROWN, TRUE);
								objects->ThrowObject(index2, 0, &direction);
								index2++;
							}
							break;
						}
						case 0: {
							CFallingStageObjects * objects = (CFallingStageObjects *)g_lpActMan->GetAction(this->fallingID);
							if (objects != NULL) {
								objects->SetObjectFlags(index0, 1, CFallingStageObjects::FLAG_THROWN, TRUE);
								objects->ThrowObject(index0, 0, &direction);
							}
							index0++;
							break;
						}
						}
					}
					if (this->data.soundCue != -1) {
						this->soundHandle = PlayObjectSound(this->fileIndex, 0, this->data.soundCue, &this->position, this->soundHandle);
					}
					this->state = STATE_GONE;
				}
				break;
			}
		}
	}
	break;
	}
	this->regionVisible = 0;
	this->visible = 0;
}

// Address: 0x000AFD40
// Status: matching
// The sorted phases draw the model where the depth phase placed it.
void CStageParentObject::DrawListDefault(unsigned phase) {
	if (this->regionHandle == -1 || !g_stageRegions.IsVisible(this->regionHandle)) {
		return;
	}
	this->regionVisible = 1;
	if (this->state != STATE_GONE) {
		switch (phase) {
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_SORTED2:
			if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN && this->model != NULL) {
				this->model->stage1VOffset = this->lightValue;
				if (this->visibility == eMODELVISIBILITY_FADES) {
					this->model->alphaOverride = DepthFade(this->depth);
				}
				if (this->model->alphaOverride != 0.0f) {
					PushMatrix();
					LoadMatrix(this->matrix);
					this->model->Draw(0, 0);
					PopMatrix();
				}
				if (this->visibility == eMODELVISIBILITY_FADES) {
					this->model->alphaOverride = -1.0f;
				}
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			PushMatrix();
			TranslateCoord(&this->position.x);
			RotateCoord(this->angles, 0);
			ScaleCoord(this->scale);
			StoreMatrix(this->matrix);
			this->visibility = GetModelVisibility(this->model, &this->depth);
			if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN) {
				this->visible = 1;
			}
			PopMatrix();
			this->m_fZ = this->depth;
			break;
		}
	}
}

inline void CStageParentObject::Exec1Event() {
	this->Exec1Default();
}

// Address: 0x000AFEC0
// Status: matching
// CStageParentObject::`scalar_deleting_destructor', generated with the vtable.

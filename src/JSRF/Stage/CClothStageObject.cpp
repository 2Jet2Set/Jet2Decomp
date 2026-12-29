/* JSRF Decompilation: JSRF/Stage/CClothStageObject.cpp
Object 0x000ADE90-0x000AE6BD: the action CClothStageObject (vtable 0x001CD730).
The constructor, destructor and three methods are followed in the original by
the event slot 6 (0x000AE660, the surviving copy of an inline body that the
linker folded for many classes) and the scalar deleting destructor, both
emitted with the vtable.
*/

#include "CClothStageObject.hpp"
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"

// Slot 4: folded into the identical body at 0x000AECC0 (CSwingDoors)
void CClothStageObject::Exec0Event() {
	this->Exec0Default();
}

// Address: 0x000ADE90
// Status: matching
// Takes the placement and the record it selects, places the object by both, and makes its model, the
// CClothGrid and the collision sphere. Without a placement or a model the object deletes itself.
CClothStageObject::CClothStageObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement)
	: CActBase(lpParent, ActID, Flags) {
	this->regionVisible = 0;
	this->visible = 1;
	this->model = NULL;
	this->cloth = NULL;
	this->collider.parts = NULL;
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
		OneModelRecord * table = (OneModelRecord *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_RECORDS, 0x11);
		this->data = table[entry];
		PushIdentityMatrix();
		TranslateCoord(&this->placement.position.x);
		RotateCoord(this->placement.angles, 0);
		TranslateCoord(&this->data.modelOffset.x);
		RotateX((int)(this->data.angles[0] * 182.04445f));
		RotateY((int)(this->data.angles[1] * 182.04445f));
		RotateZ((int)(this->data.angles[2] * 182.04445f));
		D3DVECTOR4 position;
		GetTranslate(&position.x);
		GetRotationCoord(this->angles, 0);
		PopMatrix();
		this->position.x = position.x;
		this->position.y = position.y;
		this->position.z = position.z;
		this->state = 0;
		this->stateFrames = 0;
		this->unused_0x44 = 0;
		this->alpha = 0xFF;
		this->unused_0xEC = -1;
		this->model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.modelKey);
		if (this->model != NULL) {
			if (this->data.radius > 0.0f) {
				this->radius = this->data.radius;
			} else {
				this->radius = this->model->meshes->sphere.w;
			}
			this->cloth = new CClothGrid(this->model);
			if (this->cloth != NULL) {
				this->cloth->MakeGrid();
				this->cloth->gravity = this->data.gravity;
				this->cloth->velocityScale = this->data.velocityScale;
				this->cloth->anchorPull = this->data.anchorPull;
				this->cloth->windStrength = this->data.windStrength;
				this->cloth->winds[0][0] = this->data.firstWind[0];
				this->cloth->winds[0][1] = this->data.firstWind[1];
				this->cloth->winds[0][2] = this->data.firstWind[2];
				this->cloth->winds[0][3] = 0.0f;
				this->cloth->winds[1][0] = this->data.lastWind[0];
				this->cloth->winds[1][1] = this->data.lastWind[1];
				this->cloth->winds[1][2] = this->data.lastWind[2];
				this->cloth->winds[1][3] = 0.0f;
				this->cloth->wobbleStrength = this->data.wobbleStrength;
				this->cloth->PlaceNodesOnMeshes();
			}
			SET_MODEL_FLAG(this->model, eMODELFLAG_CULLED, FALSE);
			this->collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
			this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
			this->collider.parts->subtype = 0;
			this->collider.parts->sphere.w = this->radius;
			this->collider.partCnt = 1;
		} else {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	}
}

// Address: 0x000AE220
// Status: matching
CClothStageObject::~CClothStageObject() {
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
	if (this->cloth != NULL) {
		delete this->cloth;
	}
}

// Address: 0x000AE290
// Status: matching
// State 0 sets the object up at its position and goes on as state 1, which
// queues the collision sphere once its region and the object are visible
// (regionVisible, visible); state 10 deletes the action.
void CClothStageObject::Exec0Default() {
	switch (this->state) {
	case 0:
		this->state = 1;
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->scale[2] = this->placement.scale[2];
		this->spherePosition.x = this->position.x;
		this->spherePosition.y = this->position.y;
		this->spherePosition.z = this->position.z;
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
		g_collisionManager.SphereColliderBounds(&this->collider);
		this->collider.parts->sphere.x = this->spherePosition.x;
		this->collider.parts->sphere.y = this->data.sphereHeight + this->spherePosition.y;
		this->collider.parts->sphere.z = this->spherePosition.z;
		this->collider.parts->velocity = this->velocity;
		this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
		this->sphereQuery.mask1 = 0x800;
		this->sphereQuery.collider = &this->collider;
		this->regionHandle = g_stageRegions.FindRegion(&this->position, this->regionHandle);
		this->lightValue = g_stageRegions.GetLightValue(&this->position, this->regionHandle);
		// fall through
	case 1:
		if (this->regionVisible != 0 && this->visible != 0) {
			g_collisionManager.SphereColliderBounds(&this->collider);
			g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		}
		break;
	case 10:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000AE430
// Status: matching
// In state 8, or in state 1 once its region and the object are visible, hands the first
// contact of the sphere with the player (its point scaled by the radius, in model space) to
// the CClothGrid; then updates the CClothGrid at the object's
// position.
void CClothStageObject::Exec1Default() {
	switch (this->state) {
	case 1:
		if (this->regionVisible == 0 || this->visible == 0) {
			break;
		}
		// fall through
	case 8: {
		ColliderResult * result;
		for (result = this->sphereQuery.results; result != NULL; result = result->next) {
			if (result->otherType == eCOLLIDERTYPE_PLAYER) {
				D3DVECTOR point;
				D3DVECTOR contact;
				struct {
					D3DVECTOR point;
					float     depth;
				} record;
				vProd(&contact, (D3DVECTOR *)&result->normal.x, this->radius);
				PushMatrix();
				TranslateCoord(&this->collider.parts->sphere.x);
				RotateCoord(this->angles, 0);
				ScaleCoord(this->scale);
				TransformVertex(&point.x, &contact.x);
				record.point.x = point.x;
				record.point.y = point.y;
				record.point.z = point.z;
				record.depth = result->depth;
				if (this->cloth != NULL) {
					this->cloth->AddSphere(&record);
				}
				PopMatrix();
				break;
			}
		}
		break;
	}
	}
	if (this->cloth != NULL) {
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateCoord(this->angles, 0);
		ScaleCoord(this->scale);
		this->cloth->StepNodes();
		PopMatrix();
	}
	this->regionVisible = 0;
	this->visible = 0;
}

// Address: 0x000AE560
// Status: matching
// Pass 2 places the model and records whether it is visible; pass 3 draws
// the CClothGrid.
void CClothStageObject::DrawListDefault(unsigned phase) {
	if (this->regionHandle == -1 || !g_stageRegions.IsVisible(this->regionHandle)) {
		return;
	}
	this->regionVisible = 1;
	switch (phase) {
	case eDRAWPHASE_SORTED1:
		if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN && this->cloth != NULL) {
			if (this->model != NULL) {
				this->model->stage1VOffset = this->lightValue;
			}
			PushMatrix();
			this->cloth->DrawModel();
			PopMatrix();
		}
		break;
	case eDRAWPHASE_DEPTH1:
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateCoord(this->angles, 0);
		ScaleCoord(this->scale);
		this->visibility = GetModelVisibility(this->model, &this->depth);
		if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN) {
			this->visible = 1;
		}
		PopMatrix();
		this->m_fZ = this->depth;
		break;
	}
}

// Address: 0x000AE660
// Status: matching
// Symbol: ?DrawListEvent@CClothStageObject@@UAEXI@Z
// Slot 6: the surviving copy of the identical inline bodies of many classes
// (CFallingStageObjects, CTumblingStageObjects, CSwingDoors and others). Draws only without
// the action of eACTID 0xEB or while its member 0xA4 is set.
inline void CClothStageObject::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Address: 0x000AE6A0
// Status: matching
// CClothStageObject::`scalar_deleting_destructor', generated with the vtable.

// Slot 5: folded into the identical body at 0x000AEE80 (CSwingDoors)
inline void CClothStageObject::Exec1Event() {
	this->Exec1Default();
}

// Slots 12 and 15: the folded body at 0x000B3DE0 (CActBase::callDrawDefault)
inline void CClothStageObject::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CClothStageObject::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

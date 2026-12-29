/* JSRF Decompilation: JSRF/Actor/CSwingDoors.cpp
Object 0x000AE6C0-0x000AF08D: the action CSwingDoors (vtable 0x001CD770).
The original places the event slots 4 and 5 (0x000AECC0 and 0x000AEE80, the
surviving copies of inline bodies that the linker folded for many classes)
between the methods, and the scalar deleting destructor last.
*/

#include "CSwingDoors.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"

// Slot 6: folded into the identical body at 0x000AE660 (CClothStageObject)
void CSwingDoors::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Slots 12 and 15: the folded body at 0x000B3DE0 (CActBase::callDrawDefault)
void CSwingDoors::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

void CSwingDoors::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000AE6C0
// Status: matching
// Copies the placement and the record it selects, places the object by the two, and gets the two models,
// their motions and the collision sphere. Without a placement or either model it deletes itself.
CSwingDoors::CSwingDoors(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement)
	: CActBase(lpParent, ActID, Flags) {
	this->regionVisible = 0;
	this->visible = 1;
	this->models[0] = NULL;
	this->models[1] = NULL;
	this->motions[0] = NULL;
	this->motions[1] = NULL;
	this->regionHandle = -1;
	this->lightValue = 0.0f;
	this->frames[0] = 0.0f;
	this->frames[1] = 0.0f;
	if (placement == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	this->placement = *placement;
	UINT file = placement->id >> 10;
	if (file < 5) {
		this->fileIndex = file + 1;
	} else {
		this->fileIndex = 0;
	}
	UINT entry = placement->id - (file << 10);
	SwingDoorRecord * table = (SwingDoorRecord *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_RECORDS, eSTAGEOBJRECORDS_SWINGDOORS);
	this->data = table[entry];
	PushIdentityMatrix();
	TranslateCoord(&this->placement.position.x);
	RotateCoord(this->placement.angles, 0);
	TranslateCoord(&this->data.objectOffset.x);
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
	this->axisX = 0.0f;
	this->axisY = 0.0f;
	this->axisZ = 1.0f;
	this->touchSide = 1.0f;
	this->state = STATE_SET_UP;
	this->counter = 0;
	this->flags = 0;
	this->alpha = 0xFF;
	this->models[0] = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.model0Key);
	this->models[1] = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MODEL, this->data.model1Key);
	if (this->models[0] != NULL && this->models[1] != NULL) {
		if (this->data.radius == 0.0f) {
			this->radius = this->models[0]->meshes->sphere.w;
		} else {
			this->radius = this->data.radius;
		}
		this->motions[0] = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MOTION, this->data.motion0Key);
		this->motions[1] = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->fileIndex, eSTAGEOBJDATA_MOTION, this->data.motion1Key);
		this->collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
		this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
		this->collider.parts->subtype = 0;
		this->collider.parts->sphere.w = this->radius;
		this->collider.partCnt = 1;
		return;
	}
	this->SetDelete(this);
	this->SetDeleteChild(this->m_lpChild);
}

// Address: 0x000AE970
// Status: matching
CSwingDoors::~CSwingDoors() {
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
}

// Address: 0x000AE9D0
// Status: matching
// State 0 sets the object up and goes on as state 1, which queues the
// collision sphere once its region is visible. State 2 plays both motions
// forwards (bits 29 and 28 of flags mark the ends; then state 3), state 4
// plays them backwards to the start (then state 1); states 2 and 3 queue the
// sphere every frame. State 5 deletes the action.
void CSwingDoors::Exec0Default() {
	switch (this->state) {
	case STATE_SET_UP:
		this->state = STATE_SHUT;
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->scale[2] = this->placement.scale[2];
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->alpha = 0xFF;
		this->counter = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		if (this->collider.parts != NULL) {
			g_collisionManager.SphereColliderBounds(&this->collider);
			this->collider.parts->sphere.x = this->position.x;
			this->collider.parts->sphere.y = this->position.y;
			this->collider.parts->sphere.z = this->position.z;
			this->collider.parts->velocity = this->velocity;
			this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
			this->sphereQuery.mask1 = 0x800;
			this->sphereQuery.collider = &this->collider;
			g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		}
		this->regionHandle = g_stageRegions.FindRegion(&this->position, this->regionHandle);
		this->lightValue = g_stageRegions.GetLightValue(&this->position, this->regionHandle);
		// fall through
	case STATE_SHUT:
		if (this->regionVisible != 0 && this->collider.parts != NULL) {
			g_collisionManager.SphereColliderBounds(&this->collider);
			g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		}
		break;
	case STATE_OPEN_UP: {
		this->frames[0] += 1.0f;
		float frame = this->frames[1] + 1.0f;
		this->frames[1] = frame;
		float count = this->motions[0]->frames;
		if (this->frames[0] >= count) {
			this->flags |= FLAG_FIRST_DONE;
			this->frames[0] = count - 1.0f;
		}
		count = this->motions[1]->frames;
		if (frame >= count) {
			this->flags |= FLAG_SECOND_DONE;
			this->frames[1] = count - 1.0f;
		}
		if ((this->flags & FLAG_FIRST_DONE) && (this->flags & FLAG_SECOND_DONE)) {
			this->state = STATE_STAY_OPEN;
		}
		g_collisionManager.SphereColliderBounds(&this->collider);
		g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		break;
	}
	case STATE_STAY_OPEN:
		g_collisionManager.SphereColliderBounds(&this->collider);
		g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		break;
	case STATE_SHUT_AGAIN: {
		float frame = this->frames[0] -= 1.0f;
		this->frames[1] -= 1.0f;
		if (frame <= 0.0f) {
			this->frames[0] = 0.0f;
			this->flags |= FLAG_FIRST_DONE;
		}
		if (this->frames[1] <= 0.0f) {
			this->frames[1] = 0.0f;
			this->flags |= FLAG_SECOND_DONE;
		}
		if ((this->flags & FLAG_FIRST_DONE) && (this->flags & FLAG_SECOND_DONE)) {
			this->state = STATE_SHUT;
		}
		break;
	}
	case STATE_DELETE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000AECC0
// Status: matching
// Symbol: ?Exec0Event@CSwingDoors@@UAEXXZ
// Slot 4 (CActBase::callExec0Default): the surviving copy of the
// identical inline bodies of many classes.
inline void CSwingDoors::Exec0Event() {
	this->Exec0Default();
}

// Address: 0x000AECD0
// Status: matching
// State 1 (once its region is visible) starts the motions when the player or an enemy pushes the sphere harder than 0.1, on the side given by the contact and the
// object's heading. States 2 and 3 run on while touched and play the motions
// back (state 4) once nothing touches the object.
void CSwingDoors::Exec1Default() {
	D3DVECTOR xAxis;
	xAxis.x = 1.0f;
	xAxis.y = 0.0f;
	xAxis.z = 0.0f;
	ColliderResult * result;
	switch (this->state) {
	case STATE_SHUT:
		if (this->regionVisible == 0) {
			break;
		}
		for (result = this->sphereQuery.results; result != NULL; result = result->next) {
			if ((result->otherType == eCOLLIDERTYPE_PLAYER || result->otherType == eCOLLIDERTYPE_ENEMY) && vNorm(&result->otherVelocity) > 0.1f) {
				PushIdentityMatrix();
				RotateY(this->angles[1]);
				TransformVertex(&xAxis.x, &xAxis.x);
				if (xAxis.z * result->normal.x - xAxis.x * result->normal.z < 0.0f) {
					this->touchSide = -1.0f;
				} else {
					this->touchSide = 1.0f;
				}
				PopMatrix();
				this->state = STATE_OPEN_UP;
				this->flags = (this->flags & ~(FLAG_FIRST_DONE | FLAG_SECOND_DONE)) | FLAG_TOUCHED;
				PlayObjectSound(this->fileIndex, 0, 0x16, &this->position, -1);
				break;
			}
		}
		break;
	case STATE_OPEN_UP:
	case STATE_STAY_OPEN:
		for (result = this->sphereQuery.results; result != NULL; result = result->next) {
			if (result->otherType == eCOLLIDERTYPE_PLAYER || result->otherType == eCOLLIDERTYPE_ENEMY) {
				float force = vNorm(&result->otherVelocity);
				if (!(this->flags & FLAG_TOUCHED) && force > 0.01f) {
					this->state = STATE_OPEN_UP;
					this->flags |= FLAG_TOUCHED;
				} else {
					this->flags |= FLAG_TOUCHED;
				}
				goto done;
			}
		}
		this->state = STATE_SHUT_AGAIN;
		this->flags &= ~(FLAG_TOUCHED | FLAG_FIRST_DONE | FLAG_SECOND_DONE);
		PlayObjectSound(this->fileIndex, 0, 0x16, &this->position, -1);
		break;
	}
done:
	this->regionVisible = 0;
	this->visible = 0;
}

// Address: 0x000AEE80
// Status: matching
// Symbol: ?Exec1Event@CSwingDoors@@UAEXXZ
// Slot 5: the surviving copy of the identical inline bodies of many classes.
inline void CSwingDoors::Exec1Event() {
	this->Exec1Default();
}

// Address: 0x000AEE90
// Status: matching
// Pass 2 places the object, stores its matrix and records whether it is
// visible; pass 3 draws both models at their frames, mirrored along z (with
// the cull mode switched) when the object was touched from the other side.
void CSwingDoors::DrawListDefault(unsigned phase) {
	if (this->regionHandle == -1 || !g_stageRegions.IsVisible(this->regionHandle)) {
		return;
	}
	this->regionVisible = 1;
	switch (phase) {
	case eDRAWPHASE_SORTED1:
		PushMatrix();
		LoadMatrix(this->matrix);
		if (this->touchSide <= 0.0f) {
			g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
		}
		if (this->models[0] != NULL) {
			this->models[0]->stage1VOffset = this->lightValue;
			PushMatrix();
			TranslateCoord(&this->data.model0Offset.x);
			if (this->touchSide <= 0.0f) {
				ScaleZ(this->touchSide);
			}
			// Draw takes the motion and the frame (declared as two ints)
			this->models[0]->Draw(this->motions[0], this->frames[0]);
			PopMatrix();
		}
		if (this->models[1] != NULL) {
			this->models[1]->stage1VOffset = this->lightValue;
			PushMatrix();
			TranslateCoord(&this->data.model1Offset.x);
			if (this->touchSide <= 0.0f) {
				ScaleZ(this->touchSide);
			}
			this->models[1]->Draw(this->motions[1], this->frames[1]);
			PopMatrix();
		}
		if (this->touchSide <= 0.0f) {
			g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
		}
		PopMatrix();
		break;
	case eDRAWPHASE_DEPTH1:
		PushMatrix();
		TranslateCoord(&this->position.x);
		RotateCoord(this->angles, 0);
		ScaleCoord(this->scale);
		StoreMatrix(this->matrix);
		this->visibility = GetModelVisibility(this->models[0], &this->depth);
		if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN) {
			this->visible = 1;
		}
		PopMatrix();
		this->m_fZ = this->depth;
		break;
	}
}

// Address: 0x000AF070
// Status: matching
// CSwingDoors::`scalar_deleting_destructor', generated with the vtable.

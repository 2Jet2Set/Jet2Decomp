/* JSRF Decompilation: JSRF/Stage/CMotionStageObjects.cpp
Object 0x000B0A20 and on: the action CMotionStageObjects (vtable 0x001CD838). This
file has the constructor and the destructor (0x000B0A20-0x000B1289); the
methods (0x000B1290-0x000B2D3F) follow. Four of them are reached only through
the member-function tables of Exec0Default and Exec1Default, indexed by the kind
of the entry: 0x000B1770 (kinds 0 and 2) and 0x000B24D0 (kind 1) at 0x00215D48,
and 0x000B2270 (kind 0), 0x00011C80 (kind 1, Nop1Arg) and 0x000B2B60 (kind 2) at
0x00215D54. Each takes the index of the entry and switches on its state.
*/

#include <string.h>
#include "CMotionStageObjects.hpp"
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x000B0A20
// Status: matching
// Makes an object for every placement from the record it selects: the model
// and motions of its kind, a collision sphere (or a box when bit 21 of the
// flags is set) and the collision file. With bit 3 of the action flags and a
// record that IsSortedModel takes, the placement becomes an action of its own of this class instead. Without placements or memory the action deletes itself.
CMotionStageObjects::CMotionStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count)
	: CActBase(lpParent, ActID, Flags) {
	if (placements == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	} else {
		this->objects = NULL;
		this->count = count;
		this->objects = (MotionStageEntry *)operator new(count * sizeof(MotionStageEntry));
		if (this->objects == NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		} else {
			memset(this->objects, 0, count * sizeof(MotionStageEntry));
			for (UINT i = 0; i < count; i++) {
				this->objects[i].placement = placements[i];
				UINT file = placements[i].id >> 10;
				if (file < 5) {
					this->objects[i].fileIndex = file + 1;
				} else {
					this->objects[i].fileIndex = 0;
				}
				UINT entry = placements[i].id - (file << 10);
				MotionSetRecord * table = (MotionSetRecord *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_RECORDS, 4);
				this->objects[i].data = table[entry];
				if ((Flags & 8) && IsSortedModel(this->objects[i].data.modelKey)) {
					this->objects[i].active = 0;
					new CMotionStageObjects(this, eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i], 1);
				} else {
					this->objects[i].active = 1;
					this->objects[i].kind = 0;
					if (this->objects[i].data.flags & RECORD_TWO_MOTIONS) {
						this->objects[i].kind = 1;
					} else if (this->objects[i].data.flags & RECORD_BY_SIDE) {
						this->objects[i].kind = 2;
					}
					this->objects[i].regionVisible = 0;
					this->objects[i].inView = 1;
					this->objects[i].visible = 1;
					this->objects[i].model = NULL;
					this->objects[i].activeMotion = NULL;
					this->objects[i].motion = NULL;
					this->objects[i].motion2 = NULL;
					this->objects[i].blend = NULL;
					this->objects[i].collider.parts = NULL;
					this->objects[i].boxCollider.parts = NULL;
					this->objects[i].regionHandle = -1;
					this->objects[i].lightValue = 0;
					this->objects[i].frame = 0.0f;
					this->objects[i].frame2 = 0;
					PushIdentityMatrix();
					TranslateCoord(&this->objects[i].placement.position.x);
					RotateCoord(this->objects[i].placement.angles, 0);
					TranslateCoord(&this->objects[i].data.offset.x);
					RotateX((int)(this->objects[i].data.angles[0] * 182.04445f));
					RotateY((int)(this->objects[i].data.angles[1] * 182.04445f));
					RotateZ((int)(this->objects[i].data.angles[2] * 182.04445f));
					D3DVECTOR4 position;
					GetTranslate(&position.x);
					GetRotationCoord(this->objects[i].angles, 0);
					PopMatrix();
					this->objects[i].position.x = position.x;
					this->objects[i].position.y = position.y;
					this->objects[i].position.z = position.z;
					this->objects[i].turnAngle = 0;
					this->objects[i].velocity.x = 0.0f;
					this->objects[i].velocity.y = 0.0f;
					this->objects[i].velocity.z = 0.0f;
					this->objects[i].soundHandle = -1;
					this->objects[i].state = STATE_SET_UP;
					this->objects[i].stateFrames = 0;
					this->objects[i].stateFlags = 0;
					this->objects[i].alpha = 0xFF;
					if (this->objects[i].data.modelKey >= 0x812 && this->objects[i].data.modelKey <= 0x813) {
						this->objects[i].frameStep = 0.5f;
					} else {
						this->objects[i].frameStep = 1.0f;
					}
					this->objects[i].model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_MODEL, this->objects[i].data.modelKey);
					if (this->objects[i].model != NULL) {
						if (this->objects[i].data.radius == 0.0f) {
							this->objects[i].radius = this->objects[i].model->meshes->sphere.w;
						} else {
							this->objects[i].radius = this->objects[i].data.radius;
						}
					} else {
						this->objects[i].state = STATE_GONE;
					}
					this->objects[i].motion = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_MOTION, this->objects[i].data.motionKey);
					switch (this->objects[i].kind) {
					case 1:
						this->objects[i].motion2 = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_MOTION, this->objects[i].data.motionKey2);
						this->objects[i].blend = NewAnimation(this->objects[i].motion, 1);
						this->objects[i].activeMotion = this->objects[i].blend;
						break;
					case 2:
						this->objects[i].motion2 = (Motion *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_MOTION, this->objects[i].data.motionKey2);
						this->objects[i].activeMotion = this->objects[i].motion;
						break;
					default:
						this->objects[i].activeMotion = this->objects[i].motion;
						break;
					}
					if (this->objects[i].data.flags & RECORD_BOX) {
						this->objects[i].boxTemplate = (ColliderBoxPart *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_BOXPART, this->objects[i].data.boxKey);
						this->objects[i].boxCollider.parts = (ColliderBoxPart *)operator new(sizeof(ColliderBoxPart));
						this->objects[i].boxCollider.parts->type = eCOLLIDERTYPE_OBJECT;
						this->objects[i].boxCollider.parts->subtype = 0;
						this->objects[i].boxCollider.partCnt = 1;
					} else {
						this->objects[i].collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
						this->objects[i].collider.parts->type = eCOLLIDERTYPE_OBJECT;
						this->objects[i].collider.parts->subtype = 0;
						this->objects[i].collider.parts->sphere.w = this->objects[i].radius;
						this->objects[i].collider.partCnt = 1;
					}
					if (this->objects[i].data.collisionKey != -1) {
						this->objects[i].collisionFile = (CollisionTreeNode *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_COLLISIONTREE, this->objects[i].data.collisionKey);
						if (this->objects[i].collisionFile != NULL) {
							this->objects[i].collisionObject = g_collisionManager.MakeObject(this->objects[i].collisionFile, -1);
							this->objects[i].collisionEntry.collision = this->objects[i].collisionObject;
						}
					}
					this->objects[i].railCount = 0;
					this->objects[i].rails = NULL;
					PushMatrix();
					TranslateCoord(&this->objects[i].position.x);
					RotateCoord(this->objects[i].angles, 0);
					if (this->objects[i].data.modelKey == 0xC45) {
						this->objects[i].railCount = 8;
						this->objects[i].rails = (UINT *)operator new(this->objects[i].railCount * sizeof(UINT));
						for (UINT j = 0; j < this->objects[i].railCount; j++) {
							ObjectGrindPathFile * file = (ObjectGrindPathFile *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_PATHORCHILDREN, 0xC07 + j);
							this->objects[i].rails[j] = g_collisionManager.MakeRail(file, -1);
						}
					}
					PopMatrix();
				}
			}
		}
	}
}

// Folded into the identical body at 0x00011C80 (Nop1Arg)
void CMotionStageObjects::Nop1Arg(unsigned unused) {
}

// Address: 0x000B2D00
// Status: matching
// CMotionStageObjects::`scalar_deleting_destructor', generated with the vtable.

// Slots 4 to 6: folded into the identical bodies at 0x000AECC0, 0x000AEE80
// (CSwingDoors) and 0x000AE660 (CClothStageObject)
inline void CMotionStageObjects::Exec0Event() {
	this->Exec0Default();
}

inline void CMotionStageObjects::Exec1Event() {
	this->Exec1Default();
}

inline void CMotionStageObjects::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Slots 12 and 15: the folded body at 0x000B3DE0 (CActBase::callDrawDefault)
inline void CMotionStageObjects::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CMotionStageObjects::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000B2D20
// Status: matching
// Draws the entries in sight: phase 1 draws every one, phase 2 places them (the action takes the depth of the
// last) and phase 3 draws the ones placed.
void CMotionStageObjects::DrawListDefault(unsigned phase) {
	UINT i;
	for (i = 0; i < this->count; i++) {
		if (this->objects[i].active != 0 && this->objects[i].regionHandle != -1 && g_stageRegions.IsVisible(this->objects[i].regionHandle) != 0) {
			this->objects[i].regionVisible = 1;
			if (this->objects[i].state != STATE_GONE) {
				switch (phase) {
				case eDRAWPHASE_SORTED1:
					if (this->objects[i].turnAngle == 0) {
						this->DrawEntry(i);
					} else {
						this->DrawTurnedEntry(i);
					}
					break;
				case eDRAWPHASE_DEPTH1:
					if (this->objects[i].turnAngle == 0) {
						this->PlaceEntry(i);
					} else {
						this->PlaceTurnedEntry(i);
					}
					this->m_fZ = this->objects[i].depth;
					break;
				case eDRAWPHASE_BLENDED1:
					PushMatrix();
					TranslateCoord(&this->objects[i].position.x);
					RotateCoord(this->objects[i].angles, 0);
					ScaleCoord(this->objects[i].scale);
					this->objects[i].visibility = GetModelVisibility(this->objects[i].model, &this->objects[i].depth);
					if (this->objects[i].visibility == eMODELVISIBILITY_FULL || this->objects[i].visibility == eMODELVISIBILITY_FADES) {
						this->objects[i].visible = 1;
						if (this->objects[i].model != NULL) {
							if (this->objects[i].kind != 1 && this->objects[i].visibility == eMODELVISIBILITY_FADES) {
								this->objects[i].model->alphaOverride = DepthFade(this->objects[i].depth);
							}
							if (this->objects[i].model->alphaOverride != 0.0f) {
								this->objects[i].model->stage1VOffset = this->objects[i].lightValue;
								this->objects[i].model->Draw(this->objects[i].activeMotion, this->objects[i].frame);
							}
							if (this->objects[i].kind != 1 && this->objects[i].visibility == eMODELVISIBILITY_FADES) {
								this->objects[i].model->alphaOverride = -1.0f;
							}
						}
					}
					PopMatrix();
					break;
				}
			}
		}
	}
}

// Address: 0x000B1130
// Status: matching
// Frees what every object of its own made: the colliders, the collision
// object of the collision file, the blend motion and the collision handles.
CMotionStageObjects::~CMotionStageObjects() {
	if (this->objects != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			if (this->objects[i].active != 0) {
				if (this->objects[i].collider.parts != NULL) {
					delete this->objects[i].collider.parts;
				}
				if (this->objects[i].boxCollider.parts != NULL) {
					delete this->objects[i].boxCollider.parts;
				}
				if (this->objects[i].data.collisionKey != -1 && this->objects[i].collisionFile != NULL) {
					g_collisionManager.RemoveObject(this->objects[i].collisionObject);
				}
				if (this->objects[i].blend != NULL) {
					FreeAnimation(this->objects[i].blend);
				}
				if (this->objects[i].rails != NULL) {
					for (UINT j = 0; j < this->objects[i].railCount; j++) {
						g_collisionManager.RemoveRail(this->objects[i].rails[j]);
					}
					delete this->objects[i].rails;
				}
			}
		}
		delete this->objects;
	}
}

// Address: 0x000B1290
// Status: matching
// Calls the first update function of every entry in use, selected by its kind.
void CMotionStageObjects::Exec0Default() {
	for (UINT i = 0; i < this->count; i++) {
		if (this->objects[i].active != 0) {
			(this->*g_firstUpdateMethods[this->objects[i].kind])(i);
		}
	}
}

// Address: 0x000B12D0
// Status: matching
// Calls the second update function of every entry in use and clears the
// three flags of the draw list.
void CMotionStageObjects::Exec1Default() {
	for (UINT i = 0; i < this->count; i++) {
		if (this->objects[i].active != 0) {
			(this->*g_secondUpdateMethods[this->objects[i].kind])(i);
			this->objects[i].regionVisible = 0;
			this->objects[i].visible = 0;
			this->objects[i].inView = 0;
		}
	}
}

// Address: 0x000B1330
// Status: matching
// Draws an entry that is not the model of kind 1 with the arguments stored in
// it; the others fade through DepthFade.
void CMotionStageObjects::DrawEntry(UINT index) {
	int kind = this->objects[index].kind;
	if ((kind == 1 || (this->objects[index].visibility != eMODELVISIBILITY_FAR && this->objects[index].visibility != eMODELVISIBILITY_HIDDEN)) && this->objects[index].model != NULL) {
		if (kind != 1 && this->objects[index].visibility == eMODELVISIBILITY_FADES) {
			this->objects[index].model->alphaOverride = DepthFade(this->objects[index].depth);
		}
		if (this->objects[index].model->alphaOverride != 0.0f) {
			PushMatrix();
			LoadMatrix(this->objects[index].matrix);
			this->objects[index].model->stage1VOffset = this->objects[index].lightValue;
			switch (this->objects[index].kind) {
			case 1:
				this->objects[index].model->Draw(this->objects[index].activeMotion, 0.0f);
				break;
			default:
				this->objects[index].model->Draw(this->objects[index].activeMotion, this->objects[index].frame);
				break;
			}
			PopMatrix();
		}
		if (this->objects[index].kind != 1 && this->objects[index].visibility == eMODELVISIBILITY_FADES) {
			this->objects[index].model->alphaOverride = -1.0f;
		}
	}
}

// Address: 0x000B1440
// Status: matching
// As DrawEntry, always drawing with 0, 0.
void CMotionStageObjects::DrawTurnedEntry(UINT index) {
	if ((this->objects[index].kind == 1 || (this->objects[index].visibility != eMODELVISIBILITY_FAR && this->objects[index].visibility != eMODELVISIBILITY_HIDDEN)) && this->objects[index].model != NULL) {
		if (this->objects[index].kind != 1 && this->objects[index].visibility == eMODELVISIBILITY_FADES) {
			this->objects[index].model->alphaOverride = DepthFade(this->objects[index].depth);
		}
		if (this->objects[index].model->alphaOverride != 0.0f) {
			PushMatrix();
			LoadMatrix(this->objects[index].matrix);
			this->objects[index].model->stage1VOffset = this->objects[index].lightValue;
			this->objects[index].model->Draw(0, 0);
			PopMatrix();
		}
		if (this->objects[index].kind != 1 && this->objects[index].visibility == eMODELVISIBILITY_FADES) {
			this->objects[index].model->alphaOverride = -1.0f;
		}
	}
}

// Address: 0x000B1530
// Status: matching
// Places an entry: stores its matrix, and for kind 1 first poses the model
// and takes the matrix of its first mesh; finds whether the model is in view.
void CMotionStageObjects::PlaceEntry(UINT index) {
	PushMatrix();
	TranslateCoord(&this->objects[index].position.x);
	RotateCoord(this->objects[index].angles, 0);
	ScaleCoord(this->objects[index].scale);
	StoreMatrix(this->objects[index].matrix);
	switch (this->objects[index].kind) {
	default:
		this->objects[index].visibility = GetModelVisibility(this->objects[index].model, &this->objects[index].depth);
		break;
	case 1:
		this->objects[index].model->Animate(this->objects[index].activeMotion, 0.0f);
		PopMatrix();
		PushMatrix();
		LoadMatrix((float *)((CModel *)this->objects[index].model)->matrices);
		this->objects[index].visibility = GetModelVisibility(this->objects[index].model, &this->objects[index].depth);
		break;
	}
	PopMatrix();
	if (this->objects[index].visibility == eMODELVISIBILITY_FULL || this->objects[index].visibility == eMODELVISIBILITY_FADES) {
		this->objects[index].visible = 1;
	}
}

// Address: 0x000B1620
// Status: matching
// As PlaceEntry for an entry that is turned about the vertical axis: the
// model is posed in its own frame and the matrix is turned back.
void CMotionStageObjects::PlaceTurnedEntry(UINT index) {
	float turned[16];
	PushMatrix();
	TranslateCoord(&this->objects[index].position.x);
	RotateCoord(this->objects[index].angles, 0);
	RotateY(this->objects[index].turnAngle);
	ScaleCoord(this->objects[index].scale);
	int visibility = GetModelVisibility(this->objects[index].model, &this->objects[index].depth);
	this->objects[index].model->Animate(this->objects[index].activeMotion, this->objects[index].frame);
	PopMatrix();
	PushMatrix();
	LoadMatrix((float *)((CModel *)this->objects[index].model)->matrices);
	PushIdentityMatrix();
	RotateY(this->objects[index].turnAngle);
	InverseMatrix();
	StoreMatrix(turned);
	PopMatrix();
	MultiMatrix(turned);
	StoreMatrix(this->objects[index].matrix);
	this->objects[index].visibility = GetModelVisibility(this->objects[index].model, &this->objects[index].depth);
	if (this->objects[index].visibility == eMODELVISIBILITY_FULL || this->objects[index].visibility == eMODELVISIBILITY_FADES || visibility == eMODELVISIBILITY_FULL || visibility == eMODELVISIBILITY_FADES) {
		this->objects[index].visible = 1;
	}
	PopMatrix();
}

// Address: 0x000B1770
// Status: matching
// First update of kinds 0 and 2: runs the motion of one entry by its state.
void CMotionStageObjects::RunMotion(UINT index) {
	float limit;
	float next;
	switch (this->objects[index].state) {
	// sets the entry up, then goes on as at rest
	case STATE_SET_UP:
		this->objects[index].state = STATE_REST;
		this->objects[index].scale[0] = this->objects[index].placement.scale[0];
		this->objects[index].scale[1] = this->objects[index].placement.scale[1];
		this->objects[index].scale[2] = this->objects[index].placement.scale[2];
		this->objects[index].sphereCenter.x = this->objects[index].position.x;
		this->objects[index].sphereCenter.y = this->objects[index].position.y;
		this->objects[index].sphereCenter.z = this->objects[index].position.z;
		this->objects[index].homePosition.x = this->objects[index].position.x;
		this->objects[index].homePosition.y = this->objects[index].position.y;
		this->objects[index].homePosition.z = this->objects[index].position.z;
		this->objects[index].velocity.x = 0.0f;
		this->objects[index].velocity.y = 0.0f;
		this->objects[index].velocity.z = 0.0f;
		this->objects[index].alpha = 0xFF;
		this->objects[index].stateFrames = 0;
		this->objects[index].visibility = eMODELVISIBILITY_FULL;
		this->objects[index].depth = 0.0f;
		if (this->objects[index].data.flags & RECORD_BOX) {
			PushMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			ScaleCoord(this->objects[index].scale);
			for (int i = 0; i < 8; i++) {
				TransformVertex(&this->objects[index].boxCollider.parts->corners[i].x, &this->objects[index].boxTemplate->corners[i].x);
			}
			PopMatrix();
			this->objects[index].boxCollider.parts->velocity = this->objects[index].velocity;
			this->objects[index].boxQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->objects[index].boxQuery.mask1 = 0x800;
			this->objects[index].boxQuery.collider = &this->objects[index].boxCollider;
		} else {
			g_collisionManager.SphereColliderBounds(&this->objects[index].collider);
			this->objects[index].collider.parts->sphere.x = this->objects[index].sphereCenter.x;
			this->objects[index].collider.parts->sphere.y = this->objects[index].sphereCenter.y;
			this->objects[index].collider.parts->sphere.z = this->objects[index].sphereCenter.z;
			this->objects[index].collider.parts->velocity = this->objects[index].velocity;
			this->objects[index].sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
			this->objects[index].sphereQuery.mask1 = 0x800;
			this->objects[index].sphereQuery.collider = &this->objects[index].collider;
		}
		if (this->objects[index].data.collisionKey != -1) {
			PushMatrix();
			IdentityMatrix();
			TranslateCoord(&this->objects[index].placement.position.x);
			RotateCoord(this->objects[index].placement.angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.PoseObject(this->objects[index].collisionObject);
			g_collisionManager.PoseObject(this->objects[index].collisionObject);
			PopMatrix();
		}
		this->objects[index].regionHandle = g_stageRegions.FindRegion(&this->objects[index].position, this->objects[index].regionHandle);
		this->objects[index].lightValue = g_stageRegions.GetLightValue(&this->objects[index].position, this->objects[index].regionHandle);
	// at rest; with flag 0x800000 it starts when somebody stands on it
	case STATE_REST:
		if (this->objects[index].regionVisible != 0 && this->objects[index].visible != 0) {
			if (this->objects[index].data.flags & RECORD_BOX) {
				g_collisionManager.BoxColliderBounds(&this->objects[index].boxCollider);
				g_collisionManager.addColliderBoxQuery(&this->objects[index].boxQuery);
			} else {
				g_collisionManager.SphereColliderBounds(&this->objects[index].collider);
				g_collisionManager.addColliderSphereQuery(&this->objects[index].sphereQuery);
			}
			if (this->objects[index].data.collisionKey != -1) {
				PushIdentityMatrix();
				TranslateCoord(&this->objects[index].position.x);
				RotateCoord(this->objects[index].angles, 0);
				ScaleCoord(this->objects[index].placement.scale);
				g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, this->objects[index].frame);
				PopMatrix();
				if ((this->objects[index].data.flags & RECORD_STOOD_ON) && this->objects[index].collisionObject->riderCnt > 0) {
					this->objects[index].frame = 0.0f;
					this->objects[index].state = STATE_PLAY;
					this->objects[index].stateFlags |= FLAG_TOUCHED;
					if (this->objects[index].data.soundCue != -1) {
						this->objects[index].soundHandle = PlayObjectSound(this->objects[index].fileIndex, 0, this->objects[index].data.soundCue, &this->objects[index].position, this->objects[index].soundHandle);
					}
				}
				g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
			}
		}
		break;
	// plays the motion; the flags say what follows
	case STATE_PLAY:
		this->objects[index].frame += this->objects[index].frameStep;
		limit = (float)this->objects[index].activeMotion->frames;
		if (this->objects[index].frame >= limit) {
			if (this->objects[index].data.flags & RECORD_RESTS) {
				this->objects[index].frame = 0.0f;
				this->objects[index].state = STATE_REST;
			} else if (this->objects[index].data.flags & RECORD_HOLDS) {
				this->objects[index].frame = limit - 1.0f;
				if (this->objects[index].data.flags & RECORD_WAITS) {
					this->objects[index].state = STATE_WAIT_AT_END;
				} else if (this->objects[index].data.flags & RECORD_STAYS) {
					this->objects[index].state = STATE_STAY_AT_END;
				} else if (this->objects[index].data.flags & RECORD_STAYS_TURNED) {
					this->objects[index].frame = (float)this->objects[index].activeMotion->frames - 1.0f;
					this->objects[index].state = STATE_STAY_TURNED;
				} else {
					this->objects[index].state = STATE_REST;
				}
			} else {
				this->objects[index].frame = this->objects[index].frame - 1.0f;
				this->objects[index].state = STATE_FADE_OUT;
			}
		}
		if (this->objects[index].data.flags & RECORD_BOX) {
			g_collisionManager.BoxColliderBounds(&this->objects[index].boxCollider);
			g_collisionManager.addColliderBoxQuery(&this->objects[index].boxQuery);
		} else {
			g_collisionManager.SphereColliderBounds(&this->objects[index].collider);
			g_collisionManager.addColliderSphereQuery(&this->objects[index].sphereQuery);
		}
		if (this->objects[index].data.collisionKey != -1) {
			next = this->objects[index].frame + 1.0f;
			limit = (float)this->objects[index].activeMotion->frames;
			if (next >= limit) {
				if (this->objects[index].data.flags & RECORD_RESTS) {
					next = 0.0f;
				} else if (this->objects[index].data.flags & RECORD_HOLDS) {
					next = limit - 1.0f;
				} else {
					next = next - 1.0f;
				}
			}
			PushIdentityMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			if (this->objects[index].turnAngle != 0) {
				RotateY(this->objects[index].turnAngle);
			}
			g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, next);
			PopMatrix();
			g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
		}
		break;
	// at the end; goes back (8) when nobody stands on it
	case STATE_WAIT_AT_END:
		if (this->objects[index].data.flags & RECORD_BOX) {
			g_collisionManager.BoxColliderBounds(&this->objects[index].boxCollider);
			g_collisionManager.addColliderBoxQuery(&this->objects[index].boxQuery);
		} else {
			g_collisionManager.SphereColliderBounds(&this->objects[index].collider);
			g_collisionManager.addColliderSphereQuery(&this->objects[index].sphereQuery);
		}
		if (this->objects[index].data.collisionKey != -1) {
			if (!((this->objects[index].data.flags & RECORD_STOOD_ON) && this->objects[index].collisionObject->riderCnt > 0)) {
				this->objects[index].stateFlags &= ~FLAG_TOUCHED;
				this->objects[index].state = STATE_PLAY_BACK;
			}
			PushIdentityMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, this->objects[index].frame);
			PopMatrix();
			g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
		}
		break;
	// stays at the end
	case STATE_STAY_AT_END:
		if (this->objects[index].data.collisionKey != -1) {
			PushIdentityMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, this->objects[index].frame);
			PopMatrix();
			g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
		}
		break;
	// stays at the end, turned, until it is out of sight
	case STATE_STAY_TURNED:
		if (this->objects[index].visible == 0) {
			this->objects[index].frame = 0.0f;
			this->objects[index].state = STATE_REST;
			this->objects[index].turnAngle = 0;
		}
		if (this->objects[index].data.collisionKey != -1) {
			PushIdentityMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			if (this->objects[index].turnAngle != 0) {
				RotateY(this->objects[index].turnAngle);
			}
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, this->objects[index].frame);
			PopMatrix();
			g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
		}
		break;
	// plays the motion back; without flag 0x400000 it starts again when stepped on
	case STATE_PLAY_BACK:
		this->objects[index].frame -= this->objects[index].frameStep;
		if (this->objects[index].frame <= 0.0f) {
			this->objects[index].frame = 0.0f;
			this->objects[index].state = STATE_REST;
		}
		if (this->objects[index].data.flags & RECORD_BOX) {
			g_collisionManager.BoxColliderBounds(&this->objects[index].boxCollider);
			g_collisionManager.addColliderBoxQuery(&this->objects[index].boxQuery);
		} else {
			g_collisionManager.SphereColliderBounds(&this->objects[index].collider);
			g_collisionManager.addColliderSphereQuery(&this->objects[index].sphereQuery);
		}
		if (this->objects[index].data.collisionKey != -1) {
			PushIdentityMatrix();
			TranslateCoord(&this->objects[index].position.x);
			RotateCoord(this->objects[index].angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].activeMotion, this->objects[index].frame);
			PopMatrix();
			if (!(this->objects[index].data.flags & RECORD_BACK_FIRST) && (this->objects[index].data.flags & RECORD_STOOD_ON) && this->objects[index].collisionObject->riderCnt > 0) {
				this->objects[index].frame = 0.0f;
				this->objects[index].state = STATE_PLAY;
				this->objects[index].stateFlags |= FLAG_TOUCHED;
				if (this->objects[index].data.soundCue != -1) {
					this->objects[index].soundHandle = PlayObjectSound(this->objects[index].fileIndex, 0, this->objects[index].data.soundCue, &this->objects[index].position, this->objects[index].soundHandle);
				}
			}
			g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
		}
		break;
	// fades out and starts over
	case STATE_FADE_OUT:
		this->objects[index].alpha -= 4;
		if (this->objects[index].alpha < 0) {
			this->objects[index].alpha = 0;
			this->objects[index].state = STATE_SET_UP;
		}
		break;
	}
}

// Address: 0x000B2270
// Status: matching
// Second update of the kind 0, by the state of the entry. The first contact of the player (type 0) with the box or sphere starts the reaction: from
// states 1 and 8 (when it is not blocked by flags bit 22 or bit 23) a contact
// with a normal longer than 0.01 sets state 3 and restarts the motion, takes
// the effect and, with flags bit 19, turns the entry to face the contact;
// state 3 holds while the contact lasts (bit 30 marks that it was seen); state 5
// returns to 8 once the contact is gone.
void CMotionStageObjects::StartOnTouch(UINT index) {
	if (this->objects[index].data.flags & RECORD_STOOD_ON) {
		return;
	}
	ColliderResult * hit;
	switch (this->objects[index].state) {
	case STATE_REST:
		if (this->objects[index].regionVisible == 0 || this->objects[index].visible == 0) {
			break;
		}
	case STATE_PLAY_BACK:
		if (this->objects[index].state == STATE_PLAY_BACK && (this->objects[index].data.flags & RECORD_BACK_FIRST)) {
			break;
		}
		if (this->objects[index].data.flags & RECORD_BOX) {
			hit = this->objects[index].boxQuery.results;
		} else {
			hit = this->objects[index].sphereQuery.results;
		}
		for (; hit != NULL; hit = hit->next) {
			if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
				D3DVECTOR * normal = &hit->otherVelocity;
				if (vNorm(normal) > 0.01f) {
					this->objects[index].frame = 0.0f;
					this->objects[index].state = STATE_PLAY;
					this->objects[index].stateFlags |= FLAG_TOUCHED;
					if (this->objects[index].data.soundCue != -1) {
						this->objects[index].soundHandle = PlayObjectSound(this->objects[index].fileIndex, 0, this->objects[index].data.soundCue, &this->objects[index].position, this->objects[index].soundHandle);
					}
					if (this->objects[index].data.flags & RECORD_STAYS_TURNED) {
						this->objects[index].turnAngle = ATan(normal->x, hit->otherVelocity.z) + 0x4000;
					}
				}
				break;
			}
		}
		break;
	case STATE_PLAY:
		if (this->objects[index].data.flags & RECORD_STAYS_TURNED) {
			break;
		}
		if (this->objects[index].data.flags & RECORD_BOX) {
			hit = this->objects[index].boxQuery.results;
		} else {
			hit = this->objects[index].sphereQuery.results;
		}
		for (; hit != NULL; hit = hit->next) {
			if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
				float length = vNorm(&hit->otherVelocity);
				if (!(this->objects[index].stateFlags & FLAG_TOUCHED) && length > 0.01f) {
					this->objects[index].state = STATE_PLAY;
					this->objects[index].frame = 0.0f;
					this->objects[index].stateFlags |= FLAG_TOUCHED;
				}
				return;
			}
		}
		this->objects[index].stateFlags &= ~FLAG_TOUCHED;
		break;
	case STATE_WAIT_AT_END:
		if (this->objects[index].data.flags & RECORD_BOX) {
			hit = this->objects[index].boxQuery.results;
		} else {
			hit = this->objects[index].sphereQuery.results;
		}
		for (; hit != NULL; hit = hit->next) {
			if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
				return;
			}
		}
		this->objects[index].stateFlags &= ~FLAG_TOUCHED;
		this->objects[index].state = STATE_PLAY_BACK;
		break;
	}
}

// Address: 0x000B24D0
// Status: matching
// First update of the kind 1 (the model blends two motions), by the state:
// 0 sets the entry up and runs as 1; 1 waits for the collision file to move
// and goes to 3; 3 plays both motions forward and ends in 8; 8 runs them back
// to state 1; 4 fades out and returns to 0; 10 deletes the action. After the
// switch the model is posed at the frames chosen (frame, frame2, zero where the
// state did not set them) and the collision file at the blend motion, and the
// collision object is registered. Animate and the handles of motionA
// (made for the model 0xC45) follow the model's own matrix.
void CMotionStageObjects::RunTwoMotions(UINT index) {
	float frame = 0.0f;
	float frame2 = 0.0f;
	switch (this->objects[index].state) {
	case STATE_SET_UP:
		this->objects[index].state = STATE_REST;
		this->objects[index].scale[0] = this->objects[index].placement.scale[0];
		this->objects[index].scale[1] = this->objects[index].placement.scale[1];
		this->objects[index].scale[2] = this->objects[index].placement.scale[2];
		this->objects[index].sphereCenter.x = this->objects[index].position.x;
		this->objects[index].sphereCenter.y = this->objects[index].position.y;
		this->objects[index].sphereCenter.z = this->objects[index].position.z;
		this->objects[index].homePosition.x = this->objects[index].position.x;
		this->objects[index].homePosition.y = this->objects[index].position.y;
		this->objects[index].homePosition.z = this->objects[index].position.z;
		this->objects[index].velocity.x = 0.0f;
		this->objects[index].velocity.y = 0.0f;
		this->objects[index].velocity.z = 0.0f;
		this->objects[index].alpha = 0xFF;
		this->objects[index].stateFrames = 0;
		this->objects[index].visibility = eMODELVISIBILITY_FULL;
		this->objects[index].depth = 0.0f;
		if (this->objects[index].data.collisionKey != -1) {
			PushMatrix();
			IdentityMatrix();
			TranslateCoord(&this->objects[index].placement.position.x);
			RotateCoord(this->objects[index].placement.angles, 0);
			ScaleCoord(this->objects[index].placement.scale);
			g_collisionManager.PoseObject(this->objects[index].collisionObject);
			g_collisionManager.PoseObject(this->objects[index].collisionObject);
			PopMatrix();
		}
		this->objects[index].regionHandle = g_stageRegions.FindRegion(&this->objects[index].position, this->objects[index].regionHandle);
		this->objects[index].lightValue = g_stageRegions.GetLightValue(&this->objects[index].position, this->objects[index].regionHandle);
	case STATE_REST:
		if (this->objects[index].regionVisible != 0 && this->objects[index].visible != 0 && this->objects[index].collisionObject->riderCnt > 0) {
			this->objects[index].frame = 0.0f;
			this->objects[index].frame2 = 0.0f;
			this->objects[index].state = STATE_PLAY;
			if (this->objects[index].data.soundCue != -1) {
				this->objects[index].soundHandle = PlayObjectSound(this->objects[index].fileIndex, 0, this->objects[index].data.soundCue, &this->objects[index].position, this->objects[index].soundHandle);
			}
		}
		break;
	case STATE_PLAY:
		this->objects[index].frame2 += 1.0f;
		if ((float)this->objects[index].motion2->frames <= this->objects[index].frame2) {
			this->objects[index].frame2 = (float)this->objects[index].motion2->frames - 1.0f;
		}
		this->objects[index].frame += 1.0f;
		if ((float)this->objects[index].motion->frames <= this->objects[index].frame) {
			this->objects[index].frame = (float)this->objects[index].motion->frames - 1.0f;
			this->objects[index].frame2 = 0.0f;
			this->objects[index].state = STATE_PLAY_BACK;
		}
		if (this->objects[index].data.collisionKey != -1) {
			frame = this->objects[index].frame + 1.0f;
			if (frame >= (float)this->objects[index].motion->frames) {
				frame = (float)this->objects[index].motion->frames - 1.0f;
			}
			frame2 = this->objects[index].frame2 + 1.0f;
			if (frame2 >= (float)this->objects[index].motion2->frames) {
				frame2 = 0.0f;
			}
		}
		break;
	case STATE_PLAY_BACK:
		this->objects[index].frame2 += 1.0f;
		if ((float)this->objects[index].motion2->frames <= this->objects[index].frame2) {
			this->objects[index].frame2 = (float)this->objects[index].motion2->frames;
		}
		this->objects[index].frame -= 1.0f;
		if (this->objects[index].frame <= 0.0f) {
			this->objects[index].frame = 0.0f;
			this->objects[index].frame2 = 0.0f;
			this->objects[index].state = STATE_REST;
		}
		if (this->objects[index].data.collisionKey != -1) {
			frame = this->objects[index].frame - 1.0f;
			if (frame <= 0.0f) {
				frame = 0.0f;
			}
			frame2 = this->objects[index].frame2 + 1.0f;
			if (frame2 >= (float)this->objects[index].motion2->frames) {
				frame2 = 0.0f;
			}
		}
		break;
	case STATE_FADE_OUT:
		this->objects[index].alpha -= 4;
		if (this->objects[index].alpha < 0) {
			this->objects[index].alpha = 0;
			this->objects[index].state = STATE_SET_UP;
		}
		break;
	case STATE_GONE:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
	PoseTreeAdded(this->objects[index].model->meshes, this->objects[index].blend, 0, this->objects[index].motion, frame, this->objects[index].motion2, frame2);
	PushIdentityMatrix();
	TranslateCoord(&this->objects[index].position.x);
	RotateCoord(this->objects[index].angles, 0);
	ScaleCoord(this->objects[index].placement.scale);
	g_collisionManager.MoveObjectCollision(this->objects[index].collisionObject, this->objects[index].blend, 0.0f);
	PopMatrix();
	g_collisionManager.registerObjectCollisions(&this->objects[index].collisionEntry);
	PoseTreeAdded(this->objects[index].model->meshes, this->objects[index].blend, 0, this->objects[index].motion, this->objects[index].frame, this->objects[index].motion2, this->objects[index].frame2);
	if (this->objects[index].rails != NULL) {
		this->objects[index].model->Animate(this->objects[index].blend, 0.0f);
		PushMatrix();
		TranslateCoord(&this->objects[index].position.x);
		RotateCoord(this->objects[index].angles, 0);
		ScaleCoord(this->objects[index].placement.scale);
		MultiMatrix((float *)((CModel *)this->objects[index].model)->matrices);
		for (UINT i = 0; i < this->objects[index].railCount; i++) {
			g_collisionManager.TransformRail(this->objects[index].rails[i]);
		}
		PopMatrix();
	}
}

// Address: 0x000B2B60
// Status: matching
// Second update of the kind 2, by the state (1 and 8): the first contact of the player (a normal longer than 0.01) starts the reaction. The motion is
// picked by the side of the contact the axis (1, 0, 0) turned by the entry's
// angle lies on (+0x2C and +0x34 of the contact), then state 3.
void CMotionStageObjects::StartOnTouchBySide(UINT index) {
	D3DVECTOR axis;
	axis.x = 1.0f;
	axis.y = 0.0f;
	axis.z = 0.0f;
	switch (this->objects[index].state) {
	case STATE_REST:
		if (this->objects[index].regionVisible == 0 || this->objects[index].visible == 0) {
			break;
		}
	case STATE_PLAY_BACK:
		if (this->objects[index].state == STATE_PLAY_BACK && (this->objects[index].data.flags & RECORD_BACK_FIRST)) {
			break;
		}
		if (this->objects[index].data.flags & RECORD_STOOD_ON) {
			break;
		}
		ColliderResult * hit;
		if (this->objects[index].data.flags & RECORD_BOX) {
			hit = this->objects[index].boxQuery.results;
		} else {
			hit = this->objects[index].sphereQuery.results;
		}
		for (; hit != NULL; hit = hit->next) {
			if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
				if (vNorm(&hit->otherVelocity) > 0.01f) {
					PushIdentityMatrix();
					RotateY(this->objects[index].angles[1]);
					TransformVertex(&axis.x, &axis.x);
					if (axis.z * hit->normal.x - axis.x * hit->normal.z < 0.0f) {
						this->objects[index].activeMotion = this->objects[index].motion;
					} else {
						this->objects[index].activeMotion = this->objects[index].motion2;
					}
					PopMatrix();
					this->objects[index].frame = 0.0f;
					this->objects[index].state = STATE_PLAY;
					this->objects[index].stateFlags |= FLAG_TOUCHED;
					if (this->objects[index].data.soundCue != -1) {
						this->objects[index].soundHandle = PlayObjectSound(this->objects[index].fileIndex, 0, this->objects[index].data.soundCue, &this->objects[index].position, this->objects[index].soundHandle);
					}
				}
				break;
			}
		}
		break;
	}
}

// Address: 0x00215D48
MotionEntryUpdate g_firstUpdateMethods[3] = {
	&CMotionStageObjects::RunMotion,
	&CMotionStageObjects::RunTwoMotions,
	&CMotionStageObjects::RunMotion
};

// Address: 0x00215D54
MotionEntryUpdate g_secondUpdateMethods[3] = {
	&CMotionStageObjects::StartOnTouch,
	&CMotionStageObjects::Nop1Arg,
	&CMotionStageObjects::StartOnTouchBySide
};

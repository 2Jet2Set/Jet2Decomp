/* JSRF Decompilation: JSRF/Stage/FallingStageObjectsExec.cpp
Object 0x000A8740-0x000AA17F: the CPlayer helpers
CreateCurves and ReleaseCurves and the stage object class CFallingStageObjects.

Order. Exec0Default is defined behind the destructor and ahead of the helpers
it calls, so it waits and comes out last, behind the scalar deleting
destructor (which waits for the destructor).
*/

#include <string.h>
#include "CShatteringStageObjects.hpp"
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../../MUSASHI/MMath.hpp"

// Slots 4 to 6 of CFallingStageObjects: not in this object's code; the linker folded
// the bodies with the identical ones of the other event slots at 0x000AECC0,
// 0x000AEE80 and 0x000AE660. The draw one runs only without the action of
// eACTID 0xEB or while its member 0xA4 is set.
void CFallingStageObjects::Exec0Event() {
	this->Exec0Default();
}

void CFallingStageObjects::Exec1Event() {
	this->Exec1Default();
}

void CFallingStageObjects::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Layout: stand-in (CreateCurves and ReleaseCurves are the code of PlayerParams.cpp's object; they stand here for their place in the linker's sort)
// Address: 0x000A8740
// Status: matching
// Makes the three curves of the player (13, 11 and 11 points).
void CPlayer::CreateCurves() {
	this->jumpCurveCount = 13;
	MakeCubicCurve(g_jumpCurvePoints, 16, 13, &this->jumpCurve);
	this->unusedBlendCurveCount = 11;
	MakeCubicCurve(g_unusedBlendCurvePoints, 16, 11, &this->unusedBlendCurve);
	this->blendCurveCount = 11;
	MakeCubicCurve(g_blendCurvePoints, 16, 11, &this->blendCurve);
}

// Address: 0x000A87A0
// Status: matching
// Releases the three curves until their reference counts reach zero.
void CPlayer::ReleaseCurves() {
	while (this->jumpCurve->Release() != 0) {
	}
	while (this->unusedBlendCurve->Release() != 0) {
	}
	while (this->blendCurve->Release() != 0) {
	}
}

// Address: 0x000A87E0
// Status: matching
// Makes an object at each placement and deletes itself if there are none, no memory or no model.
CFallingStageObjects::CFallingStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count)
	: CActBase(lpParent, ActID, Flags) {
	BOOL ok = TRUE;
	if (placements == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		ok = FALSE;
	}
	if (ok) {
		this->count = count;
		this->objects = NULL;
		this->objects = (FallingObject *)operator new(count * sizeof(FallingObject));
		if (this->objects == NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			ok = FALSE;
		}
	}
	if (ok) {
		memset(this->objects, 0, count * sizeof(FallingObject));
		for (UINT i = 0; i < count; i++) {
			this->objects[i].placement = placements[i];
			UINT file = placements[i].id >> 10;
			if (file < 5) {
				this->objects[i].fileIndex = file + 1;
			} else {
				this->objects[i].fileIndex = 0;
			}
			UINT entry = placements[i].id - (file << 10);
			FallingObjectRecord * table = (FallingObjectRecord *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_RECORDS, 0);
			this->objects[i].data = table[entry];
			this->objects[i].model = NULL;
			this->objects[i].collider.parts = NULL;
			this->objects[i].regionHandle = -1;
			this->objects[i].lightValue = 0.0f;
			this->objects[i].regionVisible = 0;
			this->objects[i].drawn = 1;
			this->objects[i].inView = 1;
			this->objects[i].soundHandle = -1;
			for (int j = 0; j < 3; j++) {
				this->objects[i].angles[j] = 0;
				this->objects[i].scale[j] = 1.0f;
			}
			this->objects[i].position.x = 0.0f;
			this->objects[i].position.y = 0.0f;
			this->objects[i].position.z = 0.0f;
			this->objects[i].velocity.x = 0.0f;
			this->objects[i].velocity.y = 0.0f;
			this->objects[i].velocity.z = 0.0f;
			this->objects[i].state = STATE_SET_UP;
			this->objects[i].fallFrames = 0;
			this->objects[i].flags = 0;
			this->objects[i].alpha = 0xFF;
			this->objects[i].radius = 0.0f;
			this->objects[i].model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_MODEL, this->objects[i].data.modelKey);
			if (this->objects[i].model == NULL) {
				this->SetDelete(this);
				this->SetDeleteChild(this->m_lpChild);
				ok = FALSE;
				break;
			}
			this->objects[i].radius = this->objects[i].data.radiusScale * this->objects[i].placement.scale[0];
			this->objects[i].collider.parts = (ColliderSpherePart *)operator new(sizeof(ColliderSpherePart));
			this->objects[i].collider.parts->type = eCOLLIDERTYPE_OBJECT;
			this->objects[i].collider.parts->subtype = 0;
			this->objects[i].collider.parts->sphere.w = this->objects[i].radius;
			this->objects[i].collider.partCnt = 1;
			if (this->objects[i].data.collisionKey != -1) {
				this->objects[i].collisionFile = (CollisionTreeNode *)FileGet(eFILETYPE_STAGEOBJ, this->objects[i].fileIndex, eSTAGEOBJDATA_COLLISIONTREE, this->objects[i].data.collisionKey);
				this->objects[i].collisionObject = g_collisionManager.MakeObject(this->objects[i].collisionFile, -1);
				this->objects[i].collisionEntry.collision = this->objects[i].collisionObject;
			}
		}
	}
}

// Address: 0x000A8B50
// Status: matching
CFallingStageObjects::~CFallingStageObjects() {
	if (this->objects != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			if (this->objects[i].collider.parts != NULL) {
				delete this->objects[i].collider.parts;
			}
			if (this->objects[i].data.collisionKey != -1) {
				g_collisionManager.RemoveObject(this->objects[i].collisionObject);
			}
		}
		delete this->objects;
	}
}

// Address: 0x000A9830
// Status: matching
// Moves the objects: sets them up in state 0, lets them fall and bounce in
// state 3 (rotating them with their speed) until they stop, and queues
// their collision queries.
void CFallingStageObjects::Exec0Default() {
	for (UINT i = 0; i < this->count; i++) {
		switch (this->objects[i].state) {
		case STATE_SET_UP:
			this->objects[i].state = (this->objects[i].data.flags & RECORD_PART) ? STATE_WAIT_HIDDEN : STATE_REST;
			for (int j = 0; j < 3; j++) {
				this->objects[i].angles[j] = 0;
				this->objects[i].scale[j] = this->objects[i].placement.scale[j];
			}
			this->objects[i].position.x = this->objects[i].placement.position.x;
			this->objects[i].position.y = this->objects[i].placement.position.y;
			this->objects[i].position.z = this->objects[i].placement.position.z;
			this->objects[i].previous.x = this->objects[i].placement.position.x;
			this->objects[i].previous.y = this->objects[i].placement.position.y;
			this->objects[i].previous.z = this->objects[i].placement.position.z;
			this->objects[i].lastPosition.x = this->objects[i].placement.position.x;
			this->objects[i].lastPosition.y = this->objects[i].placement.position.y;
			this->objects[i].lastPosition.z = this->objects[i].placement.position.z;
			if (this->objects[i].data.flags & RECORD_ON_PLACE) {
				this->objects[i].previous.y = this->objects[i].radius + this->objects[i].previous.y;
				this->objects[i].lastPosition.y = this->objects[i].radius + this->objects[i].lastPosition.y;
			}
			this->objects[i].velocity.x = 0.0f;
			this->objects[i].velocity.y = 0.0f;
			this->objects[i].velocity.z = 0.0f;
			this->objects[i].alpha = 0xFF;
			this->objects[i].fallFrames = 0;
			this->objects[i].visibility = eMODELVISIBILITY_FULL;
			this->objects[i].query.mask = 0xF;
			this->objects[i].depth = 0.0f;
			if (this->objects[i].collider.parts != NULL) {
				g_collisionManager.SphereColliderBounds(&this->objects[i].collider);
				this->objects[i].collider.parts->sphere.x = this->objects[i].previous.x;
				this->objects[i].collider.parts->sphere.y = this->objects[i].previous.y;
				this->objects[i].collider.parts->sphere.z = this->objects[i].previous.z;
				this->objects[i].collider.parts->velocity = this->objects[i].velocity;
				this->objects[i].sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
				this->objects[i].sphereQuery.mask1 = 0x800;
				this->objects[i].sphereQuery.collider = &this->objects[i].collider;
				g_collisionManager.addColliderSphereQuery(&this->objects[i].sphereQuery);
			}
			if (this->objects[i].data.collisionKey != -1) {
				PushMatrix();
				IdentityMatrix();
				TranslateCoord(&this->objects[i].position.x);
				RotateCoord(this->objects[i].placement.angles, 0);
				RotateCoord(this->objects[i].angles, 0);
				ScaleCoord(this->objects[i].scale);
				g_collisionManager.PoseObject(this->objects[i].collisionObject);
				g_collisionManager.PoseObject(this->objects[i].collisionObject);
				PopMatrix();
			}
			this->objects[i].regionHandle = g_stageRegions.FindRegion(&this->objects[i].position, this->objects[i].regionHandle);
			this->objects[i].lightValue = g_stageRegions.GetLightValue(&this->objects[i].position, this->objects[i].regionHandle);
			break;
		case STATE_REST:
			if (this->objects[i].regionVisible != 0 && this->objects[i].inView != 0) {
				g_collisionManager.SphereColliderBounds(&this->objects[i].collider);
				g_collisionManager.addColliderSphereQuery(&this->objects[i].sphereQuery);
				if (this->objects[i].data.collisionKey != -1) {
					g_collisionManager.registerObjectCollisions(&this->objects[i].collisionEntry);
				}
			}
			break;
		case STATE_FALL: {
			this->objects[i].velocity.y = this->objects[i].velocity.y - this->objects[i].data.gravity;
			float limit = -this->objects[i].radius;
			if (this->objects[i].velocity.y < limit) {
				this->objects[i].velocity.y = limit;
			}
			float oldY = this->objects[i].position.y;
			this->objects[i].position.x = this->objects[i].velocity.x + this->objects[i].position.x;
			this->objects[i].position.y = this->objects[i].velocity.y + this->objects[i].position.y;
			this->objects[i].position.z = this->objects[i].velocity.z + this->objects[i].position.z;
			if (FAbs(this->objects[i].previous.x - this->objects[i].position.x) <= 0.001f
				&& FAbs(this->objects[i].previous.y - this->objects[i].position.y) <= 0.001f
				&& FAbs(this->objects[i].previous.z - this->objects[i].position.z) <= 0.001f
				&& (this->objects[i].flags & FLAG_FLAT)) {
				this->objects[i].position.y = oldY;
				this->objects[i].velocity.x = 0.0f;
				this->objects[i].velocity.y = 0.0f;
				this->objects[i].velocity.z = 0.0f;
				this->objects[i].state = STATE_REST;
			} else {
				if (!(this->objects[i].data.flags & RECORD_NO_ROLL)) {
					if (FAbs(this->objects[i].velocity.z) >= this->objects[i].data.rollThresholdZ) {
						float turn = rint(this->objects[i].velocity.z) * 5.0f;
						this->objects[i].angles[0] = AddTurn(this->objects[i].angles[0], (int)(turn * 182.04445f));
						this->objects[i].flags &= ~FLAG_FLAT;
					} else if (!(this->objects[i].flags & FLAG_FLAT)) {
						if (this->objects[i].velocity.z > 0.0f) {
							this->objects[i].angles[0] = AddTurn(this->objects[i].angles[0], 0x38E);
						} else {
							this->objects[i].angles[0] = AddTurn(this->objects[i].angles[0], -0x38E);
						}
					}
					if (FAbs(this->objects[i].velocity.x) >= this->objects[i].data.rollThresholdX) {
						float turn = rint(this->objects[i].velocity.x) * -5.0f;
						this->objects[i].angles[2] = AddTurn(this->objects[i].angles[2], (int)(turn * 182.04445f));
						this->objects[i].flags &= ~FLAG_FLAT;
					} else if (!(this->objects[i].flags & FLAG_FLAT)) {
						if (this->objects[i].velocity.x > 0.0f) {
							this->objects[i].angles[2] = AddTurn(this->objects[i].angles[2], -0x38E);
						} else {
							this->objects[i].angles[2] = AddTurn(this->objects[i].angles[2], 0x38E);
						}
					}
				}
				if (this->CheckLyingFlat(i) == 1) {
					this->objects[i].flags |= FLAG_FLAT;
				}
				this->objects[i].previous.x = this->objects[i].position.x;
				this->objects[i].previous.y = this->objects[i].position.y;
				if (this->objects[i].data.flags & RECORD_ON_PLACE) {
					this->objects[i].previous.y = this->objects[i].radius + this->objects[i].previous.y;
				}
				this->objects[i].previous.z = this->objects[i].position.z;
				if (!(this->objects[i].data.flags & RECORD_PART)) {
					g_collisionManager.makeAABB(&this->objects[i].query.bounds, &this->objects[i].previous, 1, this->objects[i].collider.parts->sphere.w);
					this->objects[i].collider.parts->sphere.x = this->objects[i].previous.x;
					this->objects[i].collider.parts->sphere.y = this->objects[i].previous.y;
					this->objects[i].collider.parts->sphere.z = this->objects[i].previous.z;
					this->objects[i].collider.parts->velocity = this->objects[i].velocity;
					g_collisionManager.makeAABB(&this->objects[i].query.bounds, &this->objects[i].previous, 1, this->objects[i].collider.parts->sphere.w);
					g_collisionManager.SphereColliderBounds(&this->objects[i].collider);
					g_collisionManager.addColliderSphereQuery(&this->objects[i].sphereQuery);
					g_collisionManager.addQuery(&this->objects[i].query, -1);
					if (this->objects[i].data.collisionKey != -1) {
						PushMatrix();
						IdentityMatrix();
						TranslateCoord(&this->objects[i].position.x);
						RotateCoord(this->objects[i].placement.angles, 0);
						RotateCoord(this->objects[i].angles, 0);
						ScaleCoord(this->objects[i].scale);
						g_collisionManager.PoseObject(this->objects[i].collisionObject);
						PopMatrix();
						g_collisionManager.registerObjectCollisions(&this->objects[i].collisionEntry);
					}
				}
			}
			break;
		}
		case STATE_WAIT_HIDDEN:
			if (this->objects[i].flags & FLAG_THROWN) {
				this->objects[i].regionHandle = g_stageRegions.FindRegion(&this->objects[i].position, this->objects[i].regionHandle);
				this->objects[i].lightValue = g_stageRegions.GetLightValue(&this->objects[i].position, this->objects[i].regionHandle);
				this->objects[i].state = STATE_FALL;
			}
			break;
		}
	}
}

// Address: 0x000A8C00
// Status: matching
void CFallingStageObjects::Exec1Default() {
	void * found;
	for (UINT i = 0; i < this->count; i++) {
		if (this->objects[i].data.flags & RECORD_PART) {
			if (this->objects[i].state == STATE_FALL && this->objects[i].drawn == 0) {
				this->objects[i].state = STATE_GONE;
			}
			this->objects[i].drawn = 0;
			this->objects[i].regionVisible = 0;
		} else {
			switch (this->objects[i].state) {
			case STATE_REST:
				if (this->objects[i].regionVisible != 0 && this->objects[i].inView != 0) {
					ColliderResult * hit = this->objects[i].sphereQuery.results;
					while (hit != NULL) {
						if (hit->otherType == eCOLLIDERTYPE_PLAYER || hit->otherType == eCOLLIDERTYPE_ENEMY) {
							float n = vNorm(&hit->otherVelocity);
							if (*(int *)&hit->normal.x != 0xFFC00000) {
								this->objects[i].velocity.x = n * hit->normal.x * -2.5f;
								if (this->objects[i].velocity.x >= 1.7f) {
									this->objects[i].velocity.x = 1.7f;
								}
							}
							if (!(this->objects[i].data.flags & RECORD_NO_LIFT) && *(int *)&hit->normal.y != 0xFFC00000) {
								this->objects[i].velocity.y = n;
								if (this->objects[i].velocity.y >= 2.0f) {
									this->objects[i].velocity.y = 2.0f;
								}
							}
							if (*(int *)&hit->normal.z != 0xFFC00000) {
								this->objects[i].velocity.z = n * hit->normal.z * -2.5f;
								if (this->objects[i].velocity.z >= 1.7f) {
									this->objects[i].velocity.z = 1.7f;
								}
							}
							this->objects[i].state = STATE_FALL;
							if (this->objects[i].data.soundCue != -1) {
								this->objects[i].soundHandle = PlayObjectSound(this->objects[i].fileIndex, 0, this->objects[i].data.soundCue, &this->objects[i].position, this->objects[i].soundHandle);
							}
							break;
						}
						hit = hit->next;
					}
				}
				break;
			case STATE_FALL: {
				ColliderResult * hit = this->objects[i].sphereQuery.results;
				while (hit != NULL) {
					if (hit->otherType == eCOLLIDERTYPE_PLAYER || hit->otherType == eCOLLIDERTYPE_ENEMY) {
						float n = vNorm(&hit->otherVelocity) * 0.7f;
						if (*(int *)&hit->normal.x != 0xFFC00000) {
							this->objects[i].velocity.x -= n * hit->normal.x + n * hit->normal.x;
							if (this->objects[i].velocity.x >= 1.7f) {
								this->objects[i].velocity.x = 1.7f;
							}
						}
						if (!(this->objects[i].data.flags & RECORD_NO_LIFT) && *(int *)&hit->normal.y != 0xFFC00000) {
							this->objects[i].velocity.y = n;
							if (this->objects[i].velocity.y >= 2.0f) {
								this->objects[i].velocity.y = 2.0f;
							}
						}
						if (*(int *)&hit->normal.z != 0xFFC00000) {
							this->objects[i].velocity.z -= n * hit->normal.z + n * hit->normal.z;
							if (this->objects[i].velocity.z >= 1.7f) {
								this->objects[i].velocity.z = 1.7f;
							}
						}
						if (this->objects[i].data.soundCue != -1) {
							this->objects[i].soundHandle = PlayObjectSound(this->objects[i].fileIndex, 0, this->objects[i].data.soundCue, &this->objects[i].position, this->objects[i].soundHandle);
						}
						this->objects[i].state = STATE_FALL;
						break;
					}
					hit = hit->next;
				}
				if (this->objects[i].query.results.stageResultCnt > 0 || this->objects[i].query.results.objectResultCnt > 0) {
					if (g_collisionManager.TraceSphere(&this->objects[i].query.results, &this->objects[i].previous, this->objects[i].collider.parts->sphere.w, &this->objects[i].traceHits, 0xFFFF, -1)) {
						CollisionPlane plane;
						D3DVECTOR in;
						D3DVECTOR out;
						if (PickContact(&this->objects[i].traceHits, &found)) {
							SegmentObjectHit * contact = (SegmentObjectHit *)found;
							MakePlane((float *)&plane, (float *)&contact->vertices[0], (float *)&contact->vertices[1], (float *)&contact->vertices[2]);
							if (vDot(&plane.normal, &this->objects[i].velocity) < 0.0f) {
								in.x = this->objects[i].velocity.x + contact->point.x;
								in.y = this->objects[i].velocity.y + contact->point.y;
								in.z = this->objects[i].velocity.z + contact->point.z;
								DistanceToPlane((float *)&out, (float *)&in, (float *)&plane);
								this->objects[i].velocity.x = ((out.x - in.x) + (out.x - in.x) + in.x) - contact->point.x;
								this->objects[i].velocity.y = ((out.y - in.y) * (2.0f - this->objects[i].data.gravity) + in.y) - contact->point.y;
								this->objects[i].velocity.z = ((out.z - in.z) + (out.z - in.z) + in.z) - contact->point.z;
							}
							this->objects[i].position.x = contact->offset.x + this->objects[i].position.x;
							this->objects[i].position.y = contact->offset.y + this->objects[i].position.y;
							this->objects[i].position.z = contact->offset.z + this->objects[i].position.z;
						} else {
							SegmentStageHit * contact = (SegmentStageHit *)found;
							MakePlane((float *)&plane, (float *)&contact->vertices[0], (float *)&contact->vertices[1], (float *)&contact->vertices[2]);
							if (vDot(&plane.normal, &this->objects[i].velocity) < 0.0f) {
								in.x = this->objects[i].velocity.x + contact->point.x;
								in.y = this->objects[i].velocity.y + contact->point.y;
								in.z = this->objects[i].velocity.z + contact->point.z;
								DistanceToPlane((float *)&out, (float *)&in, (float *)&plane);
								this->objects[i].velocity.x = ((out.x - in.x) + (out.x - in.x) + in.x) - contact->point.x;
								this->objects[i].velocity.y = ((out.y - in.y) * (2.0f - this->objects[i].data.gravity) + in.y) - contact->point.y;
								this->objects[i].velocity.z = ((out.z - in.z) + (out.z - in.z) + in.z) - contact->point.z;
							}
							this->objects[i].position.x = contact->offset.x + this->objects[i].position.x;
							this->objects[i].position.y = contact->offset.y + this->objects[i].position.y;
							this->objects[i].position.z = contact->offset.z + this->objects[i].position.z;
						}
						this->objects[i].velocity.x = this->objects[i].velocity.x - this->objects[i].data.friction * this->objects[i].velocity.x;
						this->objects[i].velocity.z = this->objects[i].velocity.z - this->objects[i].data.friction * this->objects[i].velocity.z;
					}
				}
				this->objects[i].lastPosition = this->objects[i].previous;
				break;
			}
			}
			this->objects[i].regionVisible = 0;
			this->objects[i].drawn = 0;
			this->objects[i].inView = 0;
		}
	}
}

// Address: 0x000A9200
// Status: matching
// Draws the visible objects. Phase 1 draws and marks them for the next
// frame, phase 2 stores the matrix and the depth, phase 3 draws the stored
// ones with a fixed matrix.
void CFallingStageObjects::DrawListDefault(unsigned phase) {
	for (UINT i = 0; i < this->count; i++) {
		if (this->objects[i].regionHandle != -1 && g_stageRegions.IsVisible(this->objects[i].regionHandle) != 0) {
			this->objects[i].regionVisible = 1;
			switch (phase) {
			case eDRAWPHASE_SORTED1:
				if (this->objects[i].state != STATE_WAIT_HIDDEN && this->objects[i].state != STATE_GONE && this->objects[i].visibility != eMODELVISIBILITY_FAR && this->objects[i].visibility != eMODELVISIBILITY_HIDDEN && this->objects[i].model != NULL) {
					this->objects[i].model->stage1VOffset = this->objects[i].lightValue;
					if (this->objects[i].visibility == eMODELVISIBILITY_FADES) {
						this->objects[i].model->alphaOverride = DepthFade(this->objects[i].depth);
					}
					if (this->objects[i].model->alphaOverride != 0.0f) {
						PushMatrix();
						LoadMatrix(this->objects[i].matrix);
						this->objects[i].model->Draw(0, 0);
						PopMatrix();
					}
					if (this->objects[i].visibility == eMODELVISIBILITY_FADES) {
						this->objects[i].model->alphaOverride = -1.0f;
					}
				}
				break;
			case eDRAWPHASE_DEPTH1:
				switch (this->objects[i].state) {
				case STATE_WAIT_HIDDEN:
					this->objects[i].drawn = 1;
					break;
				case STATE_GONE:
					break;
				default: {
					PushMatrix();
					TranslateCoord(&this->objects[i].position.x);
					RotateCoord(this->objects[i].placement.angles, 0);
					RotateCoord(this->objects[i].angles, 0);
					ScaleCoord(this->objects[i].scale);
					StoreMatrix(this->objects[i].matrix);
					this->objects[i].visibility = GetModelVisibility(this->objects[i].model, &this->objects[i].depth);
					if (this->objects[i].data.flags & RECORD_PART) {
						if (this->objects[i].state != STATE_FALL || this->objects[i].visibility == eMODELVISIBILITY_FULL || this->objects[i].visibility == eMODELVISIBILITY_FADES) {
							this->objects[i].drawn = 1;
						}
					} else if (this->objects[i].visibility != eMODELVISIBILITY_FAR && this->objects[i].visibility != eMODELVISIBILITY_HIDDEN) {
						this->objects[i].inView = 1;
					}
					PopMatrix();
					this->m_fZ = this->objects[i].depth;
								}
				}

				break;
			case eDRAWPHASE_BLENDED1:
				switch (this->objects[i].state) {
				case STATE_WAIT_HIDDEN:
					this->objects[i].drawn = 1;
					break;
				case STATE_GONE:
					break;
				default: {
					PushMatrix();
					TranslateCoord(&this->objects[i].position.x);
					RotateCoord(this->objects[i].placement.angles, 0);
					RotateCoord(this->objects[i].angles, 0);
					ScaleCoord(this->objects[i].scale);
					this->objects[i].visibility = GetModelVisibility(this->objects[i].model, &this->objects[i].depth);
					if (this->objects[i].data.flags & RECORD_PART) {
						if (this->objects[i].state == STATE_FALL) {
							if (this->objects[i].visibility == eMODELVISIBILITY_FULL || this->objects[i].visibility == eMODELVISIBILITY_FADES) {
								this->objects[i].drawn = 1;
								this->objects[i].inView = 1;
							}
						} else {
							this->objects[i].drawn = 1;
						}
					} else if (this->objects[i].visibility != eMODELVISIBILITY_FAR && this->objects[i].visibility != eMODELVISIBILITY_HIDDEN) {
						this->objects[i].inView = 1;
					}
					if (this->objects[i].inView == 1 && this->objects[i].model != NULL) {
						this->objects[i].model->stage1VOffset = this->objects[i].lightValue;
						if (this->objects[i].visibility == eMODELVISIBILITY_FADES) {
							this->objects[i].model->alphaOverride = DepthFade(this->objects[i].depth);
						}
						if (this->objects[i].model->alphaOverride != 0.0f) {
							this->objects[i].model->Draw(0, 0);
						}
						if (this->objects[i].visibility == eMODELVISIBILITY_FADES) {
							this->objects[i].model->alphaOverride = -1.0f;
						}
					}
					PopMatrix();
								}
				}

				break;
			}
		}
	}
}

// Address: 0x000A95B0
// Status: matching
// Sets the stopped flag (bit 31) when one of the object's axes, turned by its
// rotation, points straight up or down, and returns whether it did.
BOOL CFallingStageObjects::CheckLyingFlat(UINT index) {
	CollisionPlane up;
	CollisionPlane axis;
	up.point.x = this->objects[index].position.x;
	up.point.y = this->objects[index].position.y;
	up.point.z = this->objects[index].position.z;
	up.normal.x = 0.0f;
	up.normal.y = 1.0f;
	up.normal.z = 0.0f;
	axis.point.x = this->objects[index].position.x;
	axis.point.y = this->objects[index].position.y;
	axis.point.z = this->objects[index].position.z;
	axis.normal.x = 0.0f;
	axis.normal.y = 0.0f;
	axis.normal.z = 0.0f;
	PushMatrix();
	RotateCoord(this->objects[index].angles, 0);
	axis.normal.x = 1.0f;
	axis.normal.y = 0.0f;
	axis.normal.z = 0.0f;
	TransformVertex(&axis.normal.x, &axis.normal.x);
	if (AreParallel((float *)&axis, (float *)&up) == 1) {
		this->objects[index].flags |= FLAG_FLAT;
		PopMatrix();
		return TRUE;
	}
	axis.normal.x = 0.0f;
	axis.normal.y = 0.0f;
	axis.normal.z = 1.0f;
	TransformVertex(&axis.normal.x, &axis.normal.x);
	if (AreParallel((float *)&axis, (float *)&up) == 1) {
		this->objects[index].flags |= FLAG_FLAT;
		PopMatrix();
		return TRUE;
	}
	axis.normal.x = 0.0f;
	axis.normal.y = 1.0f;
	axis.normal.z = 0.0f;
	TransformVertex(&axis.normal.x, &axis.normal.x);
	if (AreParallel((float *)&axis, (float *)&up) == 1) {
		this->objects[index].flags |= FLAG_FLAT;
		PopMatrix();
		return TRUE;
	}
	PopMatrix();
	return FALSE;
}

// Address: 0x000A9760
// Status: matching
// Sets or clears the bits of mask in the flags of an object: which is 1 for
// the object's own flags, anything else for the flags of its data record.
void CFallingStageObjects::SetObjectFlags(UINT index, UINT which, UINT mask, BOOL set) {
	if (set) {
		switch (which) {
		case 1:
			this->objects[index].flags |= mask;
			break;
		default:
			this->objects[index].data.flags |= mask;
			break;
		}
	} else {
		switch (which) {
		case 1:
			this->objects[index].flags &= ~mask;
			break;
		default:
			this->objects[index].data.flags &= ~mask;
			break;
		}
	}
}

// Address: 0x000A97C0
// Status: matching
// Throws the object: sets its velocity from a direction.
void CFallingStageObjects::ThrowObject(UINT index, UINT unused, D3DVECTOR * direction) {
	this->objects[index].velocity.x = direction->x * 0.8f;
	this->objects[index].velocity.y = direction->y * 0.6f;
	this->objects[index].velocity.z = direction->z * 0.8f;
}

// Address: 0x000A9810
// Status: matching
// CFallingStageObjects::`scalar_deleting_destructor', generated with the vtable by the
// constructor (so it is part of this object's code even though the original
// places it after the other methods).

// Slots 12 and 15: the folded body at 0x000B3DE0 (CActBase::callDrawDefault)
inline void CFallingStageObjects::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CFallingStageObjects::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

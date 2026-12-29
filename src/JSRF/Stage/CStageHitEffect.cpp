/* JSRF Decompilation: JSRF/Stage/CStageHitEffect.cpp
CStageHitEffect, a stage object that makes an effect when it is hit.
*/

#include "CStageHitEffect.hpp"
#include "CStageRegions.hpp"
#include "../Files/Files.hpp"

// Address: 0x000BD8D0
// Status: matching
// Makes the object of a placement: the model, a collision sphere of the record's radius and the collision
// object, where the record has them. Without a placement it deletes itself.
CStageHitEffect::CStageHitEffect(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement)
	: CActBase(lpParent, ActID, Flags) {
	this->effect = -1;
	this->effect2 = -1;
	this->region = -1;
	this->regionVisible = 0;
	this->visible = 1;
	this->model = NULL;
	this->unused_0xA4 = 0;
	this->collider.parts = NULL;
	this->lightValue = 0.0f;
	this->unused_0xA8 = 0;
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
		StageHitEffectRecord * table = (StageHitEffectRecord *)FileGet(eFILETYPE_STAGEOBJ, fileIndex, eSTAGEOBJDATA_RECORDS, eSTAGEOBJRECORDS_HITEFFECT);
		this->data = table[entry];
		int j = 0;
		do {
			this->angles[j] = 0;
			this->scale[j] = 1.0f;
			j++;
		} while (j < 3);
		this->position.x = 0.0f;
		this->position.y = 0.0f;
		this->position.z = 0.0f;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->state = STATE_SET_UP;
		this->stateFrames = 0;
		this->unused_0x44 = 0;
		this->alpha = 0xFF;
		if (this->data.modelKey != -1) {
			this->model = (CModel *)FileGet(eFILETYPE_STAGEOBJ, fileIndex, eSTAGEOBJDATA_MODEL, this->data.modelKey);
			if (this->model != NULL) {
				this->radius = this->model->meshes->sphere.radius;
			} else {
				this->state = STATE_OFF;
			}
		}
		this->collider.parts = new ColliderSpherePart;
		this->collider.parts->type = eCOLLIDERTYPE_OBJECT;
		this->collider.parts->subtype = 0;
		this->collider.parts->sphere.radius = this->data.radius;
		this->collider.partCnt = 1;
		if (this->data.collisionKey != -1) {
			this->collisionTree = (CollisionTreeNode *)FileGet(eFILETYPE_STAGEOBJ, fileIndex, eSTAGEOBJDATA_COLLISIONTREE, this->data.collisionKey);
			this->collisionObject = g_collisionManager.MakeObject(this->collisionTree, -1);
			this->collisionEntry.collision = this->collisionObject;
		}
	}
}

inline void CStageHitEffect::DrawListEvent(unsigned phase) {
	CStageObjectManager * action = (CStageObjectManager *)g_lpActMan->GetAction(eACTID_STAGEOBJECTMANAGER);
	if (action == NULL || action->drawInEvents != 0) {
		this->DrawListDefault(phase);
	}
}

// Address: 0x000BDAE0
// Status: matching
CStageHitEffect::~CStageHitEffect() {
	CEffectManager * effectManager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (this->collider.parts != NULL) {
		delete this->collider.parts;
	}
	if (effectManager != NULL) {
		if (this->effect != -1) {
			effectManager->StopEmission(this->effect);
		}
		if (this->effect2 != -1) {
			effectManager->StopEmission(this->effect2);
		}
	}
	if (this->data.collisionKey != -1) {
		g_collisionManager.RemoveObject(this->collisionObject);
	}
}

// Address: 0x000BDBA0
// Status: matching
// Queues the collision sphere and the collision object while the object is in sight or touched.
void CStageHitEffect::Exec0Default() {
	switch (this->state) {
	case STATE_TOUCHED:
		g_collisionManager.SphereColliderBounds(&this->collider);
		g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
		if (this->data.collisionKey != -1) {
			g_collisionManager.registerObjectCollisions(&this->collisionEntry);
		}
		break;
	case STATE_SET_UP:
		this->position.x = this->placement.position.x;
		this->position.y = this->placement.position.y;
		this->position.z = this->placement.position.z;
		this->angles[0] = this->placement.angles[0];
		this->angles[1] = this->placement.angles[1];
		this->angles[2] = this->placement.angles[2];
		this->scale[0] = this->placement.scale[0];
		this->scale[1] = this->placement.scale[1];
		this->scale[2] = this->placement.scale[2];
		this->spherePosition.x = this->placement.position.x;
		this->spherePosition.y = this->placement.position.y;
		this->spherePosition.z = this->placement.position.z;
		this->homePosition.x = this->placement.position.x;
		this->state = STATE_REST;
		this->homePosition.y = this->placement.position.y;
		this->homePosition.z = this->placement.position.z;
		this->velocity.x = 0.0f;
		this->velocity.y = 0.0f;
		this->velocity.z = 0.0f;
		this->stateFrames = 0;
		this->visibility = eMODELVISIBILITY_FULL;
		this->depth = 0.0f;
		this->alpha = 0xFF;
		if (this->data.effectKey2 != -1) {
			CEffectManager * effectManager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (effectManager != NULL) {
				this->effect2 = effectManager->CreateEffect(this->data.effectKey2, &this->position, NULL);
			}
		}
		if (this->data.flags & RECORD_OFF) {
			this->state = STATE_OFF;
			return;
		}
		this->collider.parts->sphere.centre.x = this->spherePosition.x;
		this->collider.parts->sphere.centre.y = this->spherePosition.y;
		this->collider.parts->sphere.centre.z = this->spherePosition.z;
		this->collider.parts->velocity = this->velocity;
		this->sphereQuery.collider = &this->collider;
		this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY);
		this->sphereQuery.mask1 = 0x800;
		if (this->data.collisionKey != -1) {
			PushMatrix();
			IdentityMatrix();
			TranslateCoord(&this->placement.position);
			RotateCoord(this->placement.angles, 0);
			ScaleCoord(this->placement.scale);
			g_collisionManager.PoseObject(this->collisionObject);
			g_collisionManager.PoseObject(this->collisionObject);
			PopMatrix();
		}
		this->region = g_stageRegions.FindRegion(&this->position, this->region);
		this->lightValue = g_stageRegions.GetLightValue(&this->position, this->region);
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			g_collisionManager.SphereColliderBounds(&this->collider);
			g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
			if (this->data.collisionKey != -1) {
				g_collisionManager.registerObjectCollisions(&this->collisionEntry);
			}
		}
		break;
	}
}

inline void CStageHitEffect::Exec1Event() {
	this->Exec1Default();
}

inline void CStageHitEffect::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStageHitEffect::Exec0Event() {
	this->Exec0Default();
}

// Address: 0x000BDE30
// Status: matching
// Somebody who moves in the sphere starts the effect, at each touch a new one with RECORD_EFFECT_EACH; it
// stops when nobody moves there any more.
void CStageHitEffect::Exec1Default() {
	CEffectManager * effectManager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	switch (this->state) {
	case STATE_REST:
		if (this->regionVisible != 0 && this->visible != 0) {
			ColliderResult * hit = this->sphereQuery.results;
			while (hit != NULL) {
				if (hit->otherType == eCOLLIDERTYPE_PLAYER || hit->otherType == eCOLLIDERTYPE_ENEMY) {
					if (vNorm(&hit->otherVelocity) > 0.01f) {
						D3DVECTOR at;
						at.x = this->position.x;
						at.y = this->position.y + this->data.effectHeight;
						at.z = this->position.z;
						if (effectManager != NULL && this->data.effectKey != -1) {
							if (!(this->data.flags & RECORD_EFFECT_EACH)) {
								if (this->effect != -1) {
									effectManager->SetPosition(this->effect, &at);
									effectManager->SetEmissionStopped(this->effect, 0);
								} else {
									this->effect = effectManager->CreateEffect(this->data.effectKey, &at, NULL);
								}
							} else {
								effectManager->CreateEffect(this->data.effectKey, &at, NULL);
							}
						}
						this->state = STATE_TOUCHED;
					}
					break;
				}
				hit = hit->next;
			}
		}
		break;
	case STATE_TOUCHED: {
		ColliderResult * hit = this->sphereQuery.results;
		if (hit != NULL) {
			// never goes on to hit->next, so it does not end when the first result is a flame
			// (CBouncingStageObjects::Exec1Default)
			do {
				if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
					break;
				}
			} while (hit->otherType != eCOLLIDERTYPE_ENEMY);
			if ((this->data.flags & RECORD_STAYS) || vNorm(&hit->otherVelocity) > 0.01f) {
				break;
			}
		}
		if (!(this->data.flags & RECORD_EFFECT_EACH) && effectManager != NULL && this->effect != -1) {
			effectManager->SetEmissionStopped(this->effect, 1);
		}
		this->state = STATE_REST;
		break;
	}
	}
	this->regionVisible = 0;
	this->visible = 0;
}

// Address: 0x000BDFD0
// Status: matching
// The sorted phases draw the model, blended, where the depth phase placed it.
void CStageHitEffect::DrawListDefault(unsigned phase) {
	if (this->region != -1 && g_stageRegions.IsVisible(this->region)) {
		this->regionVisible = 1;
		BOOL blend = g_alphaBlendEnabled;
		switch (phase) {
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_SORTED2:
			if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN && this->model != NULL) {
				if (g_alphaBlendEnabled != TRUE) {
					g_alphaBlendEnabled = TRUE;
					g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
				}
				if (this->visibility == eMODELVISIBILITY_FADES) {
					this->model->alphaOverride = DepthFade(this->depth);
				}
				PushMatrix();
				LoadMatrix(&this->matrix);
				this->model->stage1VOffset = this->lightValue;
				this->model->Draw(0, 0);
				PopMatrix();
				if (this->visibility == eMODELVISIBILITY_FADES) {
					this->model->alphaOverride = 1.0f;
				}
				if (g_alphaBlendEnabled != blend) {
					g_alphaBlendEnabled = blend;
					g_pMGameGLInterface->setAlphaBlendEnabled(blend);
				}
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			if (this->model != NULL) {
				PushMatrix();
				TranslateCoord(&this->position);
				RotateCoord(this->angles, 0);
				ScaleCoord(this->scale);
				StoreMatrix(&this->matrix);
				this->visibility = GetModelVisibility(this->model, &this->depth);
				if (this->visibility != eMODELVISIBILITY_FAR && this->visibility != eMODELVISIBILITY_HIDDEN) {
					this->visible = 1;
				}
				PopMatrix();
				this->m_fZ = this->depth;
			} else {
				this->visible = 1;
			}
			break;
		}
	}
}

inline void CStageHitEffect::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000BE190
// Status: matching
// CStageHitEffect::`scalar_deleting_destructor', generated with the vtable.

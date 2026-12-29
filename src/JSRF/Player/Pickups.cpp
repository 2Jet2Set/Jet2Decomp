/* JSRF Decompilation: JSRF/Player/Pickups.cpp
The pickups of a mission (CPickupList), the mystery tape with the view shown when it is taken (CMysteryTape,
CMysteryTapeCollectView), the graffiti soul (CSpawnedGraffitiSoul) and the functions that spawn them.
*/

#include "CPlayer.hpp"
#include "../Files/SaveData.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Files/Language.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
extern GraffitiSoulList g_graffitiSoulList;
extern D3DRECT g_fullScreenRect;

extern UINT g_pickupColliderTag;
// Address: 0x001F90EC
// Not static, though only this file uses it: the constructor would read it too early.
D3DRECT g_fullScreenRect = { 0, 0, 640, 480 };

// Address: 0x001F90FC
static ColliderSpherePart g_pickupColliderPart = { { 0.0f, 0.0f, 0.0f, 3.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_PLAYER, 0 };

// Address: 0x001F9120
// Template for the pickup colliders: one sphere of radius 3
ColliderSphere g_colliderSphereTemplatePickup = { &g_pickupColliderPart, 1, { 0.0f, 0.0f, 0.0f, 3.0f } };

// Address: 0x0018ADB0
// Status: matching
// Symbol: _$E1
// Address: 0x0018C9D0
// Status: matching
// Symbol: _$E2
// Address: 0x001F9138
GraffitiSoulList g_graffitiSoulList = { NULL, &g_graffitiSoulList.head, 0 };

// Address: 0x00231CD0
CModel * g_miscFile1Pointers[18] = { 0 };

// Address: 0x00231D18
Motion * g_miscFile4Pointers[9] = { 0 };

// Address: 0x00231D3C
// Running tag for pickup colliders, wraps after 0xFFFFFF
UINT g_pickupColliderTag = 0;

inline void Appear(CActBase * act, BOOL * seen, float * fade);

// Address: 0x00043C00
// Status: matching
CPickupList::CPickupList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MissionBinPickupList * pickupList) :
	CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_OPAQUE1 | eACTFLAG_BLENDED1);
	this->count = pickupList->count;
	this->allocatedPickups = new Pickup[this->count];

	for (UINT i = 0; i < this->count; i++) {
		// copied field by field the loop compiles differently
		memcpy(&this->allocatedPickups[i], &pickupList->pickups[i], sizeof(MissionBinPickup));

		this->allocatedPickups[i].regionHandle = g_stageRegions.FindRegion(&this->allocatedPickups[i].position, -1);
		this->allocatedPickups[i].model0Frame = 0.0f;
		this->allocatedPickups[i].model1Frame = 0.0f;
		this->allocatedPickups[i].visible = TRUE;
		this->allocatedPickups[i].scale = 0.05f;
		this->allocatedPickups[i].drawn = FALSE;
		this->allocatedPickups[i].light = g_lightStack.LightValue(&this->allocatedPickups[i].position, -1);

		PushMatrix();
		this->allocatedPickups[i].query.collider = g_collisionManager.createColliderSphere(&g_colliderSphereTemplatePickup);
		TranslateCoord(&this->allocatedPickups[i].position.x);
		g_collisionManager.TransformSphereCollider(this->allocatedPickups[i].query.collider, &g_colliderSphereTemplatePickup);

		switch (this->allocatedPickups[i].type) {
			case ePICKUP_YELLOWCAN:
			case ePICKUP_BLUECAN:
				this->allocatedPickups[i].query.mask1 = 1 << eCOLLIDERTYPE_CAN;
				this->allocatedPickups[i].query.mask2 = 1 << eCOLLIDERTYPE_TAKESCANS;
				this->allocatedPickups[i].query.collider->parts->type = eCOLLIDERTYPE_CAN;
				break;
			case ePICKUP_REDCAN:
			case ePICKUP_REDCAN2:
				this->allocatedPickups[i].query.mask1 = 1 << eCOLLIDERTYPE_STAMINACAN;
				this->allocatedPickups[i].query.mask2 = 1 << eCOLLIDERTYPE_TAKESSTAMINACANS;
				this->allocatedPickups[i].query.collider->parts->type = eCOLLIDERTYPE_STAMINACAN;
				break;
			case ePICKUP_UNUSED:
				this->allocatedPickups[i].query.mask1 = 1 << eCOLLIDERTYPE_VSITEM;
				this->allocatedPickups[i].query.mask2 = 1 << eCOLLIDERTYPE_TAKESVSITEMS;
				this->allocatedPickups[i].query.collider->parts->type = eCOLLIDERTYPE_VSITEM;
				break;
			case ePICKUP_VSITEM:
				this->allocatedPickups[i].query.mask1 = 1 << eCOLLIDERTYPE_VSITEM;
				this->allocatedPickups[i].query.mask2 = 1 << eCOLLIDERTYPE_TAKESVSITEMS;
				this->allocatedPickups[i].query.collider->parts->type = eCOLLIDERTYPE_VSITEM;
				break;
		}

		UINT tag = g_pickupColliderTag++ << 8;
		if (g_pickupColliderTag > 0xFFFFFF) {
			g_pickupColliderTag = 0;
		}
		this->allocatedPickups[i].query.collider->parts->subtype = this->allocatedPickups[i].type | tag;
		PopMatrix();
	}

	this->GetModels();
}

// The models and animations of the pickups, from the Misc file.
inline void CPickupList::GetModels() {
	UINT j;
	for (j = 0; j < 18; j++) {
		g_miscFile1Pointers[j] = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, j);
	}
	for (j = 0; j < 9; j++) {
		g_miscFile4Pointers[j] = (Motion *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, j);
	}
}

// Address: 0x000432E0
// Status: matching
CPickupList::~CPickupList() {
	if (this->allocatedPickups != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			if (this->allocatedPickups[i].query.collider != NULL) {
				g_collisionManager.freeCollider(this->allocatedPickups[i].query.collider);
			}
		}
		delete[] this->allocatedPickups;
	}
}

// Address: 0x00043370
// Status: matching
// Registers the collider of every visible pickup that was drawn in the last frame.
void CPickupList::Exec0Default() {
	for (UINT i = 0; i < this->count; i++) {
		if (this->allocatedPickups[i].visible && this->allocatedPickups[i].drawn) {
			g_collisionManager.addColliderSphereQuery(&this->allocatedPickups[i].query);
		}
	}
}

// Address: 0x000433C0
// Status: matching
// Animates the pickups that show and hides those that were touched: cans for eGLOBAL_PICKUPRESPAWNSECONDS
// (two minutes when it is 0), versus items for two seconds, the others for two minutes. A pickup comes back
// at a scale of 0.05 and grows to 1.
void CPickupList::Exec1Default() {
	for (UINT i = 0; i < this->count; i++) {
		if (this->allocatedPickups[i].visible) {
			switch (this->allocatedPickups[i].type) {
				case ePICKUP_YELLOWCAN:
					AdvanceMotionFrame(g_miscFile4Pointers[0], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					break;
				case ePICKUP_BLUECAN:
					AdvanceMotionFrame(g_miscFile4Pointers[0], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					break;
				case ePICKUP_REDCAN:
					AdvanceMotionFrame(g_miscFile4Pointers[2], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					break;
				case ePICKUP_REDCAN2:
					AdvanceMotionFrame(g_miscFile4Pointers[2], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					break;
				case ePICKUP_UNUSED:
					AdvanceMotionFrame(g_miscFile4Pointers[1], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					break;
				case ePICKUP_VSITEM:
					AdvanceMotionFrame(g_miscFile4Pointers[5], &this->allocatedPickups[i].model0Frame, 0.5f, FALSE);
					AdvanceMotionFrame(g_miscFile4Pointers[6], &this->allocatedPickups[i].model1Frame, 0.5f, FALSE);
					break;
			}

			if (this->allocatedPickups[i].drawn && this->allocatedPickups[i].query.results != NULL) {
				switch (this->allocatedPickups[i].type) {
					case ePICKUP_VSITEM:
						this->allocatedPickups[i].hideFrames = 120;
						this->allocatedPickups[i].visible = FALSE;
						break;
					case ePICKUP_YELLOWCAN:
					case ePICKUP_BLUECAN:
						this->allocatedPickups[i].hideFrames = g_lpActMan->GetGlobal(eGLOBAL_PICKUPRESPAWNSECONDS) * 60;
						if (this->allocatedPickups[i].hideFrames == 0) {
							this->allocatedPickups[i].hideFrames = 7200;
						}
						this->allocatedPickups[i].visible = FALSE;
						break;
					default:
						this->allocatedPickups[i].hideFrames = 7200;
						this->allocatedPickups[i].visible = FALSE;
						break;
				}
			}

			this->allocatedPickups[i].scale += 1.0f / 30.0f;
			if (this->allocatedPickups[i].scale > 1.0f) {
				this->allocatedPickups[i].scale = 1.0f;
			}
		} else if (this->allocatedPickups[i].hideFrames > 0) {
			this->allocatedPickups[i].hideFrames--;
		} else {
			this->allocatedPickups[i].visible = TRUE;
			this->allocatedPickups[i].scale = 0.05f;
		}
		this->allocatedPickups[i].drawn = FALSE;
	}
}

// Address: 0x00043EC0
// Status: matching
// Draws the pickups in eDRAWPHASE_OPAQUE1, and the second model of the versus items in eDRAWPHASE_BLENDED1.
void CPickupList::DrawListDefault(unsigned phase) {
	UINT i;

	switch (phase) {
		case eDRAWPHASE_OPAQUE1:
			g_pMGameGLInterface->SetNormalizeNormals(TRUE);
			g_pMGameGLInterface->SetAlphaTestEnable(FALSE);
			for (i = 0; i < this->count; i++) {
				if (this->allocatedPickups[i].visible == FALSE ||
				    !g_stageRegions.IsVisible(this->allocatedPickups[i].regionHandle)) {
					continue;
				}
				PushMatrix();
				TranslateCoord(&this->allocatedPickups[i].position.x);
				Scale(this->allocatedPickups[i].scale, this->allocatedPickups[i].scale, this->allocatedPickups[i].scale);
				switch (this->allocatedPickups[i].type) {
					case ePICKUP_YELLOWCAN:
						if (GetFadeInView(&g_miscFile1Pointers[0]->alphaOverride)) {
							g_miscFile1Pointers[0]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[0]->Draw(g_miscFile4Pointers[0], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
					case ePICKUP_BLUECAN:
						if (GetFadeInView(&g_miscFile1Pointers[1]->alphaOverride)) {
							g_miscFile1Pointers[1]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[1]->Draw(g_miscFile4Pointers[0], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
					case ePICKUP_REDCAN:
						if (GetFadeInView(&g_miscFile1Pointers[3]->alphaOverride)) {
							g_miscFile1Pointers[3]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[3]->Draw(g_miscFile4Pointers[2], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
					case ePICKUP_REDCAN2:
						if (GetFadeInView(&g_miscFile1Pointers[3]->alphaOverride)) {
							g_miscFile1Pointers[3]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[3]->Draw(g_miscFile4Pointers[2], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
					case ePICKUP_UNUSED:
						if (GetFadeInView(&g_miscFile1Pointers[2]->alphaOverride)) {
							g_miscFile1Pointers[2]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[2]->Draw(g_miscFile4Pointers[1], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
					case ePICKUP_VSITEM:
						// a defect: the fade goes to model 0, but model 12 is drawn
						if (GetFadeInView(&g_miscFile1Pointers[0]->alphaOverride)) {
							g_miscFile1Pointers[12]->stage1VOffset = this->allocatedPickups[i].light;
							g_miscFile1Pointers[12]->Draw(g_miscFile4Pointers[5], this->allocatedPickups[i].model0Frame);
							this->allocatedPickups[i].drawn = TRUE;
						}
						break;
				}
				PopMatrix();
			}
			g_pMGameGLInterface->SetNormalizeNormals(FALSE);
			g_pMGameGLInterface->SetAlphaTestEnable(TRUE);
			break;

		case eDRAWPHASE_BLENDED1:
			g_pMGameGLInterface->SetNormalizeNormals(TRUE);
			for (i = 0; i < this->count; i++) {
				if (this->allocatedPickups[i].visible == FALSE ||
				    !g_stageRegions.IsVisible(this->allocatedPickups[i].regionHandle)) {
					continue;
				}
				PushMatrix();
				TranslateCoord(&this->allocatedPickups[i].position.x);
				Scale(this->allocatedPickups[i].scale, this->allocatedPickups[i].scale, this->allocatedPickups[i].scale);
				if (this->allocatedPickups[i].type == ePICKUP_VSITEM && this->allocatedPickups[i].drawn) {
					g_miscFile1Pointers[13]->stage1VOffset = this->allocatedPickups[i].light;
					g_miscFile1Pointers[13]->Draw(g_miscFile4Pointers[6], this->allocatedPickups[i].model1Frame);
				}
				PopMatrix();
			}
			g_pMGameGLInterface->SetNormalizeNormals(FALSE);
			break;
	}
}

// Address: 0x000435B0
// Status: matching
// Whether the origin of the current matrix is in view and nearer than 500. *out is the
// fade: 1 up to 450, 0 at 500.
int CActBase::GetFadeInView(float * out) {
	D3DVECTOR4 v = { 0.0f, 0.0f, 0.0f, 5.0f };

	TransformVertex(&v.x, NULL);
	if (v.z > 500.0f) {
		return FALSE;
	}
	if (g_pMGameGLInterface->SphereVisibility(&v)) {
		if (v.z < 450.0f) {
			*out = 1.0f;
			return TRUE;
		}
		*out = (500.0f - v.z) * 0.02f;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00044250
// Status: matching
CSpawnedGraffitiSoul::CSpawnedGraffitiSoul(CActBase * parent, eACTID index, eACTFLAG bitfieldValue, GraffitiSoul * soul) :
	CActBase(parent, index, bitfieldValue) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_OPAQUE1 | eACTFLAG_SORTED3);
	this->soul = *soul;
	this->regionHandle = g_stageRegions.FindRegion(&soul->position, -1);
	this->animFrame = 0.0f;
	this->inView = FALSE;
	this->light = g_lightStack.LightValue(&soul->position, -1);

	this->nodeId = g_graffitiSoulList.Add(soul);
	this->soulId = soul->soulId;

	PushMatrix();
	this->query.collider = g_collisionManager.createColliderSphere(&g_colliderSphereTemplatePickup);
	TranslateCoord(&soul->position.x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &g_colliderSphereTemplatePickup);
	this->query.mask1 = 1 << eCOLLIDERTYPE_GRAFFITISOUL;
	this->query.mask2 = 1 << eCOLLIDERTYPE_TAKESSOULS;
	this->query.collider->parts->type    = eCOLLIDERTYPE_GRAFFITISOUL;
	this->query.collider->parts->subtype = this->nodeId;
	PopMatrix();

	this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 4);
	this->secondModel = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 5);
	this->animation = FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, 3);
}

// Address: 0x000448B0
// Status: matching
CSpawnedGraffitiSoul::~CSpawnedGraffitiSoul() {
	g_graffitiSoulList.RemoveObject(this->nodeId);
	g_collisionManager.freeCollider(this->query.collider);
}

// Address: 0x00043660
// Status: matching
void CSpawnedGraffitiSoul::Exec0Default() {
	this->uncollected = g_SaveData.IsSoulSpawnedUncollected(this->soulId);
	if (this->uncollected && this->inView) {
		g_collisionManager.addColliderSphereQuery(&this->query);
		AdvanceMotionFrame((Motion *)this->animation, &this->animFrame, 0.5f, FALSE);
	}
}

// Address: 0x000436C0
// Status: matching
void CSpawnedGraffitiSoul::Exec1Default() {
	this->inView = FALSE;
}

// Address: 0x00044400
// Status: matching
// Finds out whether the soul is in view in eDRAWPHASE_OPAQUE1 and draws it sorted by its depth.
void CSpawnedGraffitiSoul::DrawListDefault(unsigned phase) {
	if (this->uncollected == FALSE) {
		return;
	}
	if (phase == eDRAWPHASE_OPAQUE1) {
		if (!g_stageRegions.IsVisible(this->regionHandle)) {
			return;
		}
		PushMatrix();
		TranslateCoord(&this->soul.position.x);
		Appear(this, &this->inView, &this->fade);
		PopMatrix();
	} else if (this->inView != FALSE) {
		switch (phase) {
			case eDRAWPHASE_SORTED3:
				PushMatrix();
				TranslateCoord(&this->soul.position.x);
				this->model->stage1VOffset = this->light;
				this->model->alphaOverride = this->fade;
				this->model->Draw((Motion *)this->animation, this->animFrame);
				this->secondModel->stage1VOffset = this->light;
				this->secondModel->alphaOverride = this->fade;
				this->secondModel->Draw((Motion *)this->animation, this->animFrame);
				PopMatrix();
				break;
			case eDRAWPHASE_DEPTH3: {
				D3DVECTOR v;
				TransformVertex(&v.x, &this->soul.position.x);
				this->m_fZ = v.z;
				break;
			}
		}
	}
}

// Address: 0x000436D0
// Status: matching
// NULL when the list has no node with the id.
GraffitiSoulNode * GraffitiSoulList::FindNode(UINT id) {
	GraffitiSoulNode * node;

	for (node = this->head; node != NULL; node = node->next) {
		if (node->id == id) {
			return node;
		}
	}
	return NULL;
}

// Returns the id of the new node.
inline UINT GraffitiSoulList::Add(GraffitiSoul * soul) {
	GraffitiSoulNode * node = new GraffitiSoulNode;
	node->id       = this->counter;
	node->soul     = *soul;
	node->next     = NULL;
	*this->tail = node;
	node->prevLink = this->tail;
	this->tail = &node->next;
	this->counter++;
	return node->id;
}

// Address: 0x00044520
// Status: matching
void GraffitiSoulList::RemoveObject(UINT id) {
	GraffitiSoulNode * node;

	for (node = this->head; node != NULL; node = node->next) {
		if (node->id == id) {
			this->Erase(node);
			return;
		}
	}
}

inline void GraffitiSoulList::Erase(GraffitiSoulNode * node) {
	*node->prevLink = node->next;
	if (node->next != NULL) {
		node->next->prevLink = node->prevLink;
	} else {
		this->tail = node->prevLink;
	}
	delete node;
}

// Address: 0x00043700
// Status: matching
// The first node. The linker folded every getter of a first member into this one, Language::Get with 190 calls among them.
GraffitiSoulNode * GraffitiSoulList::GetHead() {
	return this->head;
}

// Address: 0x00043710
// Status: matching
CMysteryTape::CMysteryTape(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MysteryTapePlacement * param) :
	CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_OPAQUE1 | eACTFLAG_SORTED3);
	this->position = param->position;
	this->flagIndex = param->flagIndex;
	this->regionHandle = g_stageRegions.FindRegion(&this->position, -1);
	this->light = g_lightStack.LightValue(&this->position, -1);
	this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0x11);
	this->animation = FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, 8);
	this->animFrame = 0.0f;

	PushMatrix();
	this->query.collider = g_collisionManager.createColliderSphere(&g_colliderSphereTemplatePickup);
	TranslateCoord(&this->position.x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &g_colliderSphereTemplatePickup);
	PopMatrix();
	this->query.mask1 = 1 << eCOLLIDERTYPE_MYSTERYTAPE;
	this->query.mask2 = 1 << eCOLLIDERTYPE_TAKESTAPES;
	this->query.collider->parts->type    = eCOLLIDERTYPE_MYSTERYTAPE;
	this->query.collider->parts->subtype = this->flagIndex;

	this->notCollected = !g_SaveData.CheckFlagConditionUnpacked(eFLAGLIST_RIDDLETAPE, this->flagIndex);
	this->inView = FALSE;
}

// Address: 0x00043860
// Status: matching
CMysteryTape::~CMysteryTape() {
	g_collisionManager.freeCollider(this->query.collider);
}

// Address: 0x000438C0
// Status: matching
void CMysteryTape::Exec0Default() {
	if (this->notCollected) {
		if (g_SaveData.CheckFlagConditionUnpacked(eFLAGLIST_RIDDLETAPE, this->flagIndex)) {
			this->notCollected = FALSE;
		}
		if (this->notCollected && this->inView) {
			g_collisionManager.addColliderSphereQuery(&this->query);
		}
	}
}

// Address: 0x00043910
// Status: matching
// Animates the tape, or deletes it when it is taken.
void CMysteryTape::Exec1Default() {
	if (this->notCollected) {
		this->inView = FALSE;
		AdvanceMotionFrame((Motion *)this->animation, &this->animFrame, 0.5f, FALSE);
		return;
	}
	this->SetDelete(this);
	this->SetDeleteChild(this->m_lpChild);
}

// Address: 0x000445A0
// Status: matching
void CMysteryTape::DrawListDefault(unsigned phase) {
	if (this->notCollected == FALSE) {
		return;
	}
	if (phase == eDRAWPHASE_OPAQUE1) {
		if (!g_stageRegions.IsVisible(this->regionHandle)) {
			return;
		}
		PushMatrix();
		TranslateCoord(&this->position.x);
		Appear(this, &this->inView, &this->fade);
		PopMatrix();
	} else if (this->inView != FALSE) {
		switch (phase) {
			case eDRAWPHASE_SORTED3:
				PushMatrix();
				TranslateCoord(&this->position.x);
				this->model->stage1VOffset = this->light;
				this->model->Draw((Motion *)this->animation, this->animFrame);
				PopMatrix();
				break;
			case eDRAWPHASE_DEPTH3: {
				D3DVECTOR v;
				TransformVertex(&v.x, &this->position.x);
				this->m_fZ = v.z;
				break;
			}
		}
	}
}

// Asks once whether the object is near enough to be drawn.
inline void Appear(CActBase * act, BOOL * seen, float * fade) {
	if (*seen == FALSE) {
		*seen = act->GetFadeInView(fade);
	}
}

// Address: 0x00044660
// Status: matching
CMysteryTapeCollectView::CMysteryTapeCollectView(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD dwTapeID) :
	CDrawBase(lpParent, ActID, Flags) {
	this->m_Viewport    = g_fullScreenRect;
	this->m_lpvMiscFile = FileGet(eFILETYPE_MISC, 0, eMISCDATA_CAMERAMOTION, 1);
	this->animFrame      = 0;
	this->soundPlayed      = 0;
	this->m_dwTapeID    = dwTapeID;
	g_lpActMan->setFreezeCamNextFrame(TRUE);
}

// Address: 0x00043950
// Status: matching
// Marks the tape and its five parts as collected.
CMysteryTapeCollectView::~CMysteryTapeCollectView() {
	g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_RIDDLETAPE, this->m_dwTapeID, 1);
	for (UINT i = 0; i < 5; i++) {
		g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_RIDDLETAPE, this->m_dwTapeID * 5 + 0x20 + i, 1);
	}
	g_lpActMan->setFreezeCamNextFrame(FALSE);
}

// Address: 0x000439F0
// Status: matching
// Plays the sound once and moves the camera along the animation of the misc file, seen from the first player.
// Deletes the view when the animation ends.
void CMysteryTapeCollectView::Exec0FreezeCam() {
	if (this->soundPlayed == FALSE) {
		playSound(eSFXFILE_P_CMN, 0x17, NULL);
		this->soundPlayed = TRUE;
	}
	this->SaveLastCamera();

	CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(eACTID_PLAYERINPUT_MIN);
	if (state == NULL) {
		return;
	}
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
	if (player == NULL) {
		return;
	}

	CameraBlock in;
	CameraBlock out;

	PushIdentityMatrix();
	TranslateCoord(&player->position.x);
	RotateX(player->drawAngles[0]);
	RotateZ(player->drawAngles[2]);
	RotateY(player->drawAngles[1] + 0x8000);

	void * file = this->m_lpvMiscFile;
	in.position.x  = 0.0f;
	in.position.y  = 0.0f;
	in.position.z  = 0.0f;
	in.target.x = 0.0f;
	in.target.y = 0.0f;
	in.target.z = 1.0f;
	in.roll    = 0x3555;   // a defect: swapped with fov, seen only without a file
	in.fov    = 0;
	if (file != NULL) {
		SampleCameraAnim(&in, (CameraAnim *)file, this->animFrame, &out);
		if (AdvanceFrame((CameraAnim *)file, &this->animFrame, 1.0f, 1)) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else {
		out = in;   // only the first eight values are set
	}
	PopMatrix();

	this->cameraPosition[0] = out.position.x;
	this->cameraPosition[1] = out.position.y;
	this->cameraPosition[2] = out.position.z;
	this->cameraTarget[0] = out.target.x;
	this->cameraTarget[1] = out.target.y;
	this->cameraTarget[2] = out.target.z;
	this->cameraFov    = out.fov;
	this->cameraRoll    = out.roll;
}

void CMysteryTapeCollectView::DrawListFreezeCam(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_AFTERCAMERA:
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		g_lpActMan->DrawChildren();
		break;
	case eDRAWPHASE_CAMERA:
		if (g_texIndex != -1) {
			g_texIndex = -1;
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
		}
		g_pMGameGLInterface->setViewport(&this->m_Viewport);
		g_pMGameGLInterface->SetProjection(this->cameraFov, 1.0f, 5000.0f);
		LookAt(this->cameraPosition, this->cameraTarget, this->cameraRoll);
		g_stageRegions.UpdateVisibleRegions((D3DVECTOR *)this->cameraPosition);
		g_lightStack.LoadLightSettings((D3DVECTOR *)this->cameraPosition);
		g_lightStack.ApplyPartLights(FALSE);
		g_lpActMan->DrawChildren();
		break;
	}
}

// Address: 0x00043B80
// Status: matching
// Returns the id of the new action, or -1 when none is free.
int SpawnMysteryTape(CActBase * parent, MysteryTapePlacement * param) {
	int ActID = g_lpActMan->GetFreeActionID(eACTID_PICKUP_MIN, eACTID_PICKUP_MAX);
	if (ActID >= 0) {
		new CMysteryTape(parent, (eACTID)ActID, eACTFLAG_NONE, param);
	}
	return ActID;
}

// Address: 0x00043EA0
// Status: matching
// CPickupList::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00044580
// Status: matching
// CMysteryTape::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00044720
// Status: matching
// CMysteryTapeCollectView::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00044740
// Status: matching
// Returns the id of the new action, or eACTID_NOTINDEXED when none is free.
eACTID spawnPickupList(CActBase * parent, MissionBinPickupList * pickupList) {
	eACTID ActID = (eACTID)g_lpActMan->GetFreeActionID(eACTID_PICKUP_MIN, eACTID_PICKUP_MAX);
	if ((int)ActID >= 0) {
		new CPickupList(parent, ActID, eACTFLAG_NONE, pickupList);
	}
	return ActID;
}

// Address: 0x000447C0
// Status: matching
// Returns the id of the new action, or -1 when none is free.
int SpawnSoul(CActBase * mssn, GraffitiSoul * soul) {
	int ActID = g_lpActMan->GetFreeActionID(eACTID_PICKUP_MIN, eACTID_PICKUP_MAX);
	if (ActID >= 0) {
		new CSpawnedGraffitiSoul(mssn, (eACTID)ActID, eACTFLAG_NONE, soul);
	}
	return ActID;
}

// Address: 0x00044840
// Status: matching
void createMysteryTapeCollectView(DWORD dwTapeID) {
	CActBase * lpParent = g_lpActMan->GetAction(eACTID_MISSION);
	if (lpParent != NULL) {
		new CMysteryTapeCollectView(lpParent, eACTID_NOTINDEXED, eACTFLAG_CAMERA, dwTapeID);
	}
}

// Address: 0x00044920
// Status: matching
// CSpawnedGraffitiSoul::`scalar_deleting_destructor', generated with the vtable.

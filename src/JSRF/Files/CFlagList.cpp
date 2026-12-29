/* JSRF Decompilation: JSRF/Files/CFlagList.cpp
CFlagList, the action (id 0x19B5) that places the flags of a flag-collecting mission and tracks who takes
them, and the functions that make it and reach it by its id.
*/

#include "CFlagList.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CStageRegions.hpp"
#include "Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Layout: stand-in (the image keeps one "%s %d" between CSaveData's vtable and this object's; its user there was a
// function the link dropped, the live user is CSaveSlots::DrawListDefault)
extern __declspec(selectany) const char * const g_saveSlotFormat = "%s %d";

// Address: 0x001F7048
static ColliderSpherePart g_flagColliderPart = { { { 5.0f, 2.5f, 0.0f }, 5.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_PLAYER, 0 };

// Address: 0x001F706C
// Template for the flag colliders: one sphere
static ColliderSphere g_flagCollider = { &g_flagColliderPart, 1, { { 5.0f, 2.5f, 0.0f }, 5.0f } };

// Address: 0x0003B940
// Status: matching
CFlagList::CFlagList(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, MissionBinFlagList * lpBinFlagList) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_OPAQUE1);
	this->nextFlag = 0;
	this->count = lpBinFlagList->count;
	this->flags = new Flag[this->count];

	for (UINT i = 0; i < this->count; i++) {
		MissionBinFlag * bin = lpBinFlagList->flags;
		this->flags[i].position = bin[i].position;
		this->flags[i].controllerIndex = -1;
		this->flags[i].team = -1;
		this->flags[i].regionHandle = g_stageRegions.FindRegion(&this->flags[i].position, -1);
		this->flags[i].state = Flag::STATE_NOT_ITS_TURN;
		this->flags[i].frame = 0.0f;
		this->flags[i].drawn = FALSE;
		this->flags[i].countdown = 30;
		this->flags[i].scaleX = 1.0f;
		this->flags[i].scaleY = 1.0f;
		this->flags[i].fade = 1.0f;
		this->flags[i].light = g_lightStack.LightValue(&this->flags[i].position, -1);

		PushMatrix();
		this->flags[i].query.collider = g_collisionManager.createColliderSphere(&g_flagCollider);
		TranslateCoord(&this->flags[i].position);
		g_collisionManager.TransformSphereCollider(this->flags[i].query.collider, &g_flagCollider);
		this->flags[i].query.mask1 = 1 << eCOLLIDERTYPE_FLAG;
		this->flags[i].query.mask2 = 1 << eCOLLIDERTYPE_TAKESFLAGS;
		this->flags[i].query.collider->parts->type = eCOLLIDERTYPE_FLAG;
		this->flags[i].query.collider->parts->subtype = i;
		PopMatrix();
	}

	this->model = (CModel *)FileGet(eFILETYPE_MISC, 0, eMISCDATA_MODEL, 0x10);
	this->modelMotion = FileGet(eFILETYPE_MISC, 0, eMISCDATA_MOTION, 7);
}

// Address: 0x0003BB10
// Status: matching
CFlagList::~CFlagList() {
	if (this->flags != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			if (this->flags[i].query.collider != NULL) {
				g_collisionManager.freeCollider(this->flags[i].query.collider);
			}
		}
		delete[] this->flags;
	}
}

// Address: 0x0003BBA0
// Status: matching
// The flag whose turn it is becomes live and is queried for the player's
// collider. A taken flag shrinks and fades for thirty frames, then is gone.
void CFlagList::Exec0Default() {
	for (UINT i = 0; i < this->count; i++) {
		if (i == this->nextFlag) {
			switch (this->flags[i].state) {
				case Flag::STATE_NOT_ITS_TURN:
					this->flags[i].state++;
				case Flag::STATE_WAITS:
					g_collisionManager.addColliderSphereQuery(&this->flags[i].query);
					break;
			}
		} else {
			switch (this->flags[i].state) {
				case Flag::STATE_TAKEN:
					if (this->flags[i].countdown > 0) {
						this->flags[i].countdown--;
						float t = 1.0f - this->flags[i].countdown * (1.0f / 30.0f);
						t = t * t;
						float f = 1.0f - t * 0.98f;
						this->flags[i].fade = f;
						this->flags[i].scaleX = t * 5.0f + 1.0f;
						this->flags[i].scaleY = f;
					} else {
						this->flags[i].state = Flag::STATE_GONE;
					}
					break;
			}
		}
	}
}

// Address: 0x0003BC80
// Status: matching
void CFlagList::Exec1Default() {
	for (UINT i = 0; i < this->count; i++) {
		this->flags[i].drawn = FALSE;
		AdvanceMotionFrame((Motion *)this->modelMotion, &this->flags[i].frame, 0.5f, FALSE);
	}
}

// Address: 0x0003C060
// Status: matching
void CFlagList::DrawListDefault(unsigned phase) {
	if (phase != eDRAWPHASE_OPAQUE1) {
		return;
	}
	g_pMGameGLInterface->SetNormalizeNormals(TRUE);
	for (UINT i = 0; i < this->count; i++) {
		switch (this->flags[i].state) {
		case Flag::STATE_WAITS:
		case Flag::STATE_TAKEN:
			PushMatrix();
			TranslateCoord(&this->flags[i].position);
			Scale(this->flags[i].scaleX, this->flags[i].scaleY, 1.0f);
			if (this->GetFlagFade(&this->model->alphaOverride)) {
				this->model->alphaOverride = this->flags[i].fade * this->model->alphaOverride;
				this->model->stage1VOffset = this->flags[i].light;
				this->model->Draw((Motion *)this->modelMotion, this->flags[i].frame);
				this->flags[i].drawn = TRUE;
			}
			PopMatrix();
			break;
		}
	}
	g_pMGameGLInterface->SetNormalizeNormals(FALSE);
}

// Address: 0x0003BCD0
// Status: matching
// The fade of a flag drawn at the current matrix: 1 up to 300 units away, down to 0 at 400. FALSE when it is
// further off or out of view.
int CFlagList::GetFlagFade(float * out) {
	Sphere sphere = { { 0.0f, 0.0f, 0.0f }, 5.0f };

	TransformVertex(&sphere.centre, NULL);
	if (!(sphere.centre.z > 400.0f)) {
		if (g_pMGameGLInterface->SphereVisibility(&sphere)) {
			if (sphere.centre.z < 300.0f) {
				*out = 1.0f;
				return TRUE;
			}
			*out = (400.0f - sphere.centre.z) * 0.01f;
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0003BD80
// Status: matching
// Gives the flag whose turn it is to a player; fails for any other index.
BOOL CFlagList::TakeFlag(int controllerIndex, int team, UINT flagIndex) {
	if (this->nextFlag == flagIndex) {
		this->flags[this->nextFlag].controllerIndex = controllerIndex;
		this->flags[this->nextFlag].team = team;
		this->flags[this->nextFlag].state = Flag::STATE_TAKEN;
		this->nextFlag++;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0003BDD0
// Status: matching
// Makes a new flag list under the mission; a running one goes first.
void SpawnFlags(CActBase * mssn, MissionBinFlagList * lpFlagList) {
	CActBase * old = g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (old != NULL) {
		old->SetDelete(old);
		old->SetDeleteChild(old->m_lpChild);
	}
	new CFlagList(mssn, eACTID_FLAGLIST, eACTFLAG_NONE, lpFlagList);
}

// Address: 0x0003BE60
// Status: matching
void DeleteFlagList() {
	CActBase * lpAct = g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (lpAct != NULL) {
		lpAct->SetDelete(lpAct);
		lpAct->SetDeleteChild(lpAct->m_lpChild);
	}
}

// Address: 0x0003BE90
// Status: matching
BOOL GiveActiveFlag(UINT controllerIndex, int team, UINT flagIndex) {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		return list->TakeFlag(controllerIndex, team, flagIndex);
	}
	return FALSE;
}

// Address: 0x0003BEC0
// Status: matching
// Number of flags the player has taken
UINT PlayerFlagCount(UINT controllerIndex) {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		UINT n = 0;
		for (UINT i = 0; i < list->count; i++) {
			if (list->flags[i].controllerIndex == controllerIndex) {
				n++;
			}
		}
		return n;
	}
	return 0;
}

// Address: 0x0003BF00
// Status: matching
// Number of flags the team has taken
UINT TeamFlagCount(UINT team) {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		UINT n = 0;
		for (UINT i = 0; i < list->count; i++) {
			if (list->flags[i].team == team) {
				n++;
			}
		}
		return n;
	}
	return 0;
}

// Address: 0x0003BF40
// Status: matching
// Position of the flag whose turn it is
BOOL CurrentFlagPosition(D3DVECTOR * out) {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL && list->nextFlag < list->count && out != NULL) {
		*out = list->flags[list->nextFlag].position;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0003BF90
// Status: matching
// Number of flags taken, -1 without a list
int FlagsTaken() {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		return list->nextFlag;
	}
	return -1;
}

// Address: 0x0003BFB0
// Status: matching
// Whether every flag is taken
BOOL AllFlagsTaken() {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		return list->nextFlag >= list->count;
	}
	return FALSE;
}

// Address: 0x0003BFE0
// Status: matching
// Number of flags left, -1 without a list
int FlagsLeft() {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		return list->count - list->nextFlag;
	}
	return -1;
}

// Address: 0x0003C010
// Status: matching
// Controller that took flag number index, -1 without a list
int FlagTaker(UINT index) {
	CFlagList * list = (CFlagList *)g_lpActMan->GetAction(eACTID_FLAGLIST);
	if (list != NULL) {
		return list->flags[index].controllerIndex;
	}
	return -1;
}

// Address: 0x0003C040
// Status: matching
// CFlagList::`scalar_deleting_destructor', generated with the vtable.

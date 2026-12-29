/* JSRF Decompilation: JSRF/Actor/CRibbon.cpp
CRibbon, a ribbon along the points added to it, which fades out when it gets no more.
*/

#include "CRibbon.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x0021B218
static ColliderSpherePart g_ribbonBodyPart = { { 0.0f, 2.0f, 0.0f, 2.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_BARRICADE, eENEMY_TRAIN };
// Address: 0x0021B23C
static ColliderSphere g_ribbonBody = { &g_ribbonBodyPart, 1, { 0.0f, 2.0f, 0.0f, 2.0f } };

// Address: 0x000F37B0
// Status: matching
CRibbon::CRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * firstPoint)
	: CActBase(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_TRAIN, 0, 0);
	this->model = file->models[2];
	this->animation = file->animations[0x12];
	this->frame = 0.0f;
	if (firstPoint != NULL) {
		this->points[0] = *firstPoint;
		this->count = 1;
	} else {
		this->count = 0;
	}
	this->flags = 0;
	this->alpha = 1.0f;
	for (int i = 0; i < 75; i++) {
		this->bodies[i].collider = g_collisionManager.createColliderSphere(&g_ribbonBody);
		this->bodies[i].mask1 = 1 << eCOLLIDERTYPE_BARRICADE;
		this->bodies[i].mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
		this->bodies[i].results = NULL;
	}
}

// Address: 0x000F38B0
// Status: matching
CRibbon::~CRibbon() {
	for (int i = 0; i < 75; i++) {
		if (this->bodies[i].collider != NULL) {
			g_collisionManager.freeCollider(this->bodies[i].collider);
		}
	}
}

// Address: 0x000F3920
// Status: matching
// A sphere at every second point while the ribbon can be seen well. After a frame without AddPoint it fades out.
void CRibbon::Exec0Default() {
	UINT flags = this->flags;
	if (flags & FLAG_FADES) {
		this->alpha = this->alpha - 0.008333334f;
		if (this->alpha < 0.0f) {
			this->alpha = 0.0f;
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
	} else if (flags & FLAG_NO_NEW_POINT) {
		this->flags = flags | FLAG_FADES;
	}
	if (this->alpha > 0.5f) {
		UINT j = 0;
		for (UINT i = 0; i < this->count; i += 2) {
			*(D3DVECTOR *)&this->bodies[j].collider->parts->sphere = this->points[i];
			*(D3DVECTOR *)&this->bodies[j].collider->bounds = this->points[i];
			g_collisionManager.addColliderSphereQuery(&this->bodies[j]);
			j++;
		}
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	this->flags |= FLAG_NO_NEW_POINT;
}

// Address: 0x000F3A20
// Status: matching
// A piece of the model half a step past each point, each half a frame further in the animation
void CRibbon::DrawListDefault(unsigned phase) {
	if (this->count >= 2) {
		switch (phase) {
		case eDRAWPHASE_DEPTH3: {
			D3DVECTOR place;
			vLerp(&place, &this->points[0], &this->points[this->count - 1], 0.5f);
			TransformVertex(&place.x, &place.x);
			this->m_fZ = place.z;
			break;
		}
		case eDRAWPHASE_SORTED3: {
			float frame = this->frame;
			this->model->alphaOverride = this->alpha;
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			for (UINT i = 1; i < this->count; i++) {
				D3DVECTOR mid = this->points[i];
				D3DVECTOR diff;
				vDiff(&diff, &mid, &this->points[i - 1]);
				int angle = ATan(diff.x, diff.z);
				vAddProd(&mid, &diff, 0.5f);
				PushMatrix();
				TranslateCoord(&mid.x);
				RotateY(angle + 0x4000);
				TranslateX(-1.0f);
				TranslateY(2.0f);
				this->model->Draw(this->animation, frame);
				PopMatrix();
				AdvanceMotionFrame(this->animation, &frame, 0.5f, FALSE);
			}
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			break;
		}
		}
	}
}

// Address: 0x000F3BB0
// Status: matching
// As DrawListDefault, and the animation runs on
void CRibbon::DrawListFreezeCam(unsigned phase) {
	if (this->count >= 2) {
		switch (phase) {
		case eDRAWPHASE_DEPTH3: {
			D3DVECTOR place;
			vLerp(&place, &this->points[0], &this->points[this->count - 1], 0.5f);
			TransformVertex(&place.x, &place.x);
			this->m_fZ = place.z;
			break;
		}
		case eDRAWPHASE_SORTED3: {
			float frame = this->frame;
			this->model->alphaOverride = this->alpha;
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			for (UINT i = 1; i < this->count; i++) {
				D3DVECTOR mid = this->points[i];
				D3DVECTOR diff;
				vDiff(&diff, &mid, &this->points[i - 1]);
				int angle = ATan(diff.x, diff.z);
				vAddProd(&mid, &diff, 0.5f);
				PushMatrix();
				TranslateCoord(&mid.x);
				RotateY(angle + 0x4000);
				TranslateX(-1.0f);
				TranslateY(2.0f);
				this->model->Draw(this->animation, frame);
				PopMatrix();
				AdvanceMotionFrame(this->animation, &frame, 0.5f, FALSE);
			}
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
			break;
		}
		}
	}
}

inline void CRibbon::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000F3D60
// Status: matching
void CRibbon::AddPoint(D3DVECTOR * point) {
	if (this->count < 150) {
		this->points[this->count] = *point;
		this->count++;
	}
	this->flags &= ~FLAG_NO_NEW_POINT;
}

// Address: 0x000F3DA0
// Status: matching
int __cdecl CreateRibbon(D3DVECTOR * point) {
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	int id = g_lpActMan->GetFreeActionID(eACTID_EFFECT_MIN, eACTID_EFFECT_MAX);
	if (id >= 0) {
		new CRibbon(mission, (eACTID)id, eACTFLAG_SORTED3, point);
		return id;
	}
	return -1;
}

// Address: 0x000F3E40
// Status: matching
// CRibbon::`scalar_deleting_destructor', generated with the vtable.



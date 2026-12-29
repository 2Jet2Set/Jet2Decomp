/* JSRF Decompilation: JSRF/Actor/Shot.cpp
The shots of the enemies: CShot, which flies on until it hits something or its time is over, and the shots of
a gun, the helicopter, the tank and CHayashi.
*/

#include <string.h>
#include "Shot.hpp"
#include "../Files/Files.hpp"
#include "../Stage/Explosion.hpp"

// Address: 0x000C4CF0
// Status: matching
// Without a direction it deletes itself.
CShot::CShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_SORTED3);
	this->destination = *position;
	this->position = *position;
	this->direction = *direction;
	if (vNormalizedEx(&this->direction, &this->direction) != 0.0f) {
		g_missionGeometry->TurnTowards(this->angles, &this->direction, 0x8000);
	} else {
		memset(&this->direction, 0, sizeof(D3DVECTOR));
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	this->spin = 0;
	this->hit = 0;
	this->collisionsOn = 1;
	this->framesLeft = 0xB4;
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = eSURFACEMASK_ALL & ~(eSURFACE_ENEMYFLOOR | eSURFACE_ENEMYWALL);
	this->cylinderQuery.collider = this->cylinder = g_collisionManager.createColliderCylinder(&g_shotCylinder);
	this->cylinderQuery.results = NULL;
	this->cylinderQuery.mask1 = 1 << eCOLLIDERTYPE_SHOT;
	this->cylinderQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
}

// Address: 0x000C4E50
// Status: matching
CShot::~CShot() {
	if (this->cylinder != NULL) {
		g_collisionManager.freeCollider(this->cylinder);
	}
}

inline void CShot::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CShot::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

void CRifleShot::OnHit() {
	if (this->hit != 0) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(eEFFECT_SHOTHIT, &this->position, &this->hitNormal);
		}
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

void CHayashiShot::DrawModel() {
	g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	this->model->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
}

void CTankShell::DrawModel() {
	g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	this->model->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
}

void CHeliShot::DrawModel() {
	g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	this->model->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
}

// Address: 0x000C4EB0
// Status: matching
void CShot::Exec0Default() {
	this->Advance();
	if (--this->framesLeft == 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	} else if (this->collisionsOn != 0) {
		D3DVECTOR points[2];
		points[0] = this->position;
		points[1] = this->destination;
		g_collisionManager.PointsBounds(&this->query.bounds, points, 2);
		g_collisionManager.addQuery(&this->query, -1);
		vDiff(&points[1], &points[1], &points[0]);
		vProd(&points[1], &points[1], 0.5f);
		ColliderCylinder * cylinder = this->cylinder;
		cylinder->radius = vNorm(&points[1]) + cylinder->parts->radius;
		vAdd(&points[0], &points[1]);
		cylinder = this->cylinder;
		vDiff(&cylinder->parts->velocity, &points[0], &cylinder->centre);
		this->cylinder->centre = points[0];
		this->cylinder->parts->from = this->destination;
		this->cylinder->parts->to = this->position;
		g_collisionManager.addColliderCylinderQuery(&this->cylinderQuery);
	} else {
		this->query.results.stageResultCnt = 0;
		this->query.results.objectResultCnt = 0;
		this->cylinderQuery.results = NULL;
	}
	this->spin += 0xCCC;
}

// Address: 0x000C5040
// Status: matching
void CShot::Exec1Default() {
	if (this->cylinderQuery.results != NULL) {
		// a defect: hitNormal stays unset, and OnHit gives it to the effect
		this->hit = 1;
	} else if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
		void * record;
		D3DVECTOR from = this->position;
		D3DVECTOR to = this->destination;
		SegmentHits probe;
		if (g_collisionManager.TraceSegment(&this->query.results, &from, &to, &probe, eSURFACEMASK_ALL, -1)) {
			if (g_collisionManager.NearestContact(&probe, &record) == 0) {
				this->destination = ((SegmentStageHit *)record)->point;
				this->hitNormal = ((SegmentStageHit *)record)->normal;
			} else {
				this->destination = ((SegmentObjectHit *)record)->point;
				this->hitNormal = ((SegmentObjectHit *)record)->normal;
			}
			this->hit = 1;
		}
	}
	this->position = this->destination;
	this->OnHit();
}

// Address: 0x000C5170
// Status: matching
void CShot::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position.x);
	if (phase == eDRAWPHASE_DEPTH3) {
		D3DVECTOR transformed;
		TransformVertex(&transformed.x, NULL);
		this->m_fZ = transformed.z;
		return;
	}
	RotateY(this->angles[1] + 0x8000);
	RotateX(this->angles[0]);
	RotateZ(this->spin);
	this->DrawModel();
}

// Address: 0x000C51D0
// Status: matching
CRifleShot::CRifleShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CShot(lpParent, ActID, Flags, position, direction) {
	this->model = (*(CModel ***)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0))[3];
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_MUZZLEFLASH, position, direction);
	}
}

// Address: 0x000C5270
// Status: matching
inline void CRifleShot::DrawModel() {
	g_pMGameGLInterface->SetCullMode(eCULLMODE_NONE);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
	this->model->Draw(0, 0);
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
}

// Address: 0x000C52E0
// Status: matching
CHeliShot::CHeliShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CShot(lpParent, ActID, Flags, position, direction) {
	this->model = (*(CModel ***)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0))[1];
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_HELISHOT, position, direction);
	}
}

// Address: 0x000C5380
// Status: matching
inline void CHeliShot::OnHit() {
	if (this->hit != 0) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(eEFFECT_SHOTHIT, &this->position, &this->hitNormal);
		}
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000C53D0
// Status: matching
CTankShell::CTankShell(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CShot(lpParent, ActID, Flags, position, direction) {
	this->model = (*(CModel ***)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0))[2];
	this->framesLeft = 300;
	this->cylinder->parts->radius = 2.0f;
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_TANKSHELL, position, direction);
	}
}

// Address: 0x000C5490
// Status: matching
inline void CTankShell::Advance() {
	vAddProd(&this->destination, &this->direction, 3.7037036f);
}

// Address: 0x000C54B0
// Status: matching
inline void CTankShell::OnHit() {
	if (this->hit != 0) {
		MakeExplosion(NULL, &this->position, eEXPLOSION_SMALL);
		g_missionPlayer->RequestSound(0x2B, 3, &this->position);
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000C5500
// Status: matching
CHayashiShot::CHayashiShot(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CShot(lpParent, ActID, Flags, position, direction) {
	this->model = (*(CModel ***)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0))[1];
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_HAYASHISHOT, position, direction);
	}
	D3DVECTOR behind = *position;
	vAddProd(&behind, direction, -2.0f);
	effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_HAYASHISHOTBACK, &behind, NULL);
	}
}

// Address: 0x000C55F0
// Status: matching
inline void CHayashiShot::Advance() {
	vAddProd(&this->destination, &this->direction, 5.5555553f);
}

// Address: 0x000C5610
// Status: matching
inline void CHayashiShot::OnHit() {
	if (this->hit != 0) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			effects->CreateEffect(eEFFECT_SHOTHIT, &this->position, &this->hitNormal);
		}
		g_missionPlayer->RequestSound(0x25, 0x10, &this->position);
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000C5670
// Status: matching
void __cdecl SpawnShot(CActBase * parent, D3DVECTOR * position, D3DVECTOR * direction, UINT kind) {
	if (parent == NULL) {
		parent = g_lpActMan->GetAction(eACTID_MISSION);
	}
	switch (kind) {
	case eSHOT_RIFLE:
		new CRifleShot(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position, direction);
		break;
	case eSHOT_HELI:
		new CHeliShot(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position, direction);
		break;
	case eSHOT_TANKSHELL:
		new CTankShell(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position, direction);
		break;
	case eSHOT_HAYASHI:
		new CHayashiShot(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position, direction);
		break;
	}
}

inline void CRifleShot::Advance() {
	vAddProd(&this->destination, &this->direction, 5.5555553f);
}

inline void CHeliShot::Advance() {
	vAddProd(&this->destination, &this->direction, 5.5555553f);
}

// Address: 0x000C57E0
// Status: matching
// CShot::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C5800
// Status: matching
// Symbol: ??1CRifleShot@@UAE@XZ
// CRifleShot::~CRifleShot; the other three shots have the same.

// Address: 0x000C5810
// Status: matching
// Symbol: ??_GCHayashiShot@@UAEPAXI@Z
// CHayashiShot::`scalar_deleting_destructor', generated with the vtable; the other three shots have the same.

// Address: 0x002161CC
ColliderCylinderPart g_shotCylinderParts[1] = {
	{ { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 1.0f }, 1.0f, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_SHOT, 0 }
};

extern ColliderCylinderPart g_shotCylinderParts[1];
// Address: 0x002161FC
ColliderCylinder g_shotCylinder = { g_shotCylinderParts, 1, { { 0.0f, 0.0f, 0.0f, 4.0f } } };

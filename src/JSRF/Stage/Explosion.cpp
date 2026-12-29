/* JSRF Decompilation: JSRF/Stage/Explosion.cpp
The explosions, which hurt the player who touches them: two large ones with a sound and two small ones
without.
*/

#include "Explosion.hpp"
#include "../Mission/MissionObjectManager.hpp"

// Address: 0x000C6B90
// Status: matching
CExplosion::~CExplosion() {
	if (this->query.collider != NULL) {
		g_collisionManager.freeCollider(this->query.collider);
	}
}

// Address: 0x000C6BF0
// Status: matching
void CExplosion::Exec0Default() {
	if (--this->counter <= 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	if (player != NULL && player->invulnerableTimer == 0) {   // only player 1 counts, in a versus game too
		g_collisionManager.addColliderSphereQuery(&this->query);
	}
}

// Address: 0x00216240
static ColliderSpherePart g_largeExplosionSphere = { { { 0.0f, 0.0f, 0.0f }, 40.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x00216264
static ColliderSpherePart g_smallExplosionSphere = { { { 0.0f, 0.0f, 0.0f }, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x00216288
static ColliderSpherePart g_largeExplosion2Sphere = { { { 0.0f, 0.0f, 0.0f }, 40.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x002162AC
static ColliderSpherePart g_smallExplosion2Sphere = { { { 0.0f, 0.0f, 0.0f }, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };

// Address: 0x000C6C40
// Status: matching
CLargeExplosion::CLargeExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_LARGEEXPLOSION, position, NULL);
	}
	this->counter = 0x78;
	ColliderSphere sphere = { &g_largeExplosionSphere, 1, { { g_largeExplosionSphere.sphere.centre.x, g_largeExplosionSphere.sphere.centre.y, g_largeExplosionSphere.sphere.centre.z }, g_largeExplosionSphere.sphere.radius } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
	g_missionPlayer->RequestSound(eSFXFILE_E_CMN, 3, position);
}

// Address: 0x000C6D60
// Status: matching
CSmallExplosion::CSmallExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_SMALLEXPLOSION, position, NULL);
	}
	this->counter = 0x3C;
	ColliderSphere sphere = { &g_smallExplosionSphere, 1, { { g_smallExplosionSphere.sphere.centre.x, g_smallExplosionSphere.sphere.centre.y, g_smallExplosionSphere.sphere.centre.z }, g_smallExplosionSphere.sphere.radius } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
}

// Address: 0x000C6E70
// Status: matching
CLargeExplosion2::CLargeExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_LARGEEXPLOSION2, position, NULL);
	}
	this->counter = 0x78;
	ColliderSphere sphere = { &g_largeExplosion2Sphere, 1, { { g_largeExplosion2Sphere.sphere.centre.x, g_largeExplosion2Sphere.sphere.centre.y, g_largeExplosion2Sphere.sphere.centre.z }, g_largeExplosion2Sphere.sphere.radius } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
	g_missionPlayer->RequestSound(eSFXFILE_E_CMN, 3, position);
}

// Address: 0x000C6F90
// Status: matching
CSmallExplosion2::CSmallExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_SMALLEXPLOSION2, position, NULL);
	}
	this->counter = 0x3C;
	ColliderSphere sphere = { &g_smallExplosion2Sphere, 1, { { g_smallExplosion2Sphere.sphere.centre.x, g_smallExplosion2Sphere.sphere.centre.y, g_smallExplosion2Sphere.sphere.centre.z }, g_smallExplosion2Sphere.sphere.radius } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
}

// Address: 0x000C70A0
// Status: matching
// Makes an explosion; without a parent it belongs to the mission.
void MakeExplosion(CActBase * parent, D3DVECTOR * position, UINT kind) {
	if (parent == NULL) {
		parent = g_lpActMan->GetAction(eACTID_MISSION);
	}
	switch (kind) {
	case eEXPLOSION_LARGE:
		new CLargeExplosion(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case eEXPLOSION_SMALL:
		new CSmallExplosion(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case eEXPLOSION_LARGE2:
		new CLargeExplosion2(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case eEXPLOSION_SMALL2:
		new CSmallExplosion2(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	}
}

// Address: 0x000C71F0
// Status: matching
// CExplosion::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C7210
// Status: matching
// Symbol: ??1CLargeExplosion@@UAE@XZ
// The implicit destructor of the four kinds

// Address: 0x000C7220
// Status: matching
// Symbol: ??_GCSmallExplosion2@@UAEPAXI@Z
// The scalar deleting destructor of the four kinds

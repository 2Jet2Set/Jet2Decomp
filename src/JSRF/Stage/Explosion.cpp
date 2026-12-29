/* JSRF Decompilation: JSRF/Stage/Explosion.cpp
Object 0x000C6B90-0x000C723F: the explosions CExplosion (vtable
0x001CE078) and its four kinds CLargeExplosion, CSmallExplosion, CLargeExplosion2,
CSmallExplosion2 (vtables 0x001CE0B8, 0x001CE0F8, 0x001CE138, 0x001CE178, 0x40
bytes apart) with the function that makes one of a kind (0x000C70A0).
*/

#include "Explosion.hpp"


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
	if (player != NULL && player->invulnerableTimer == 0) {
		g_collisionManager.addColliderSphereQuery(&this->query);
	}
}

// The spheres of the colliders of the four kinds (radius 40, 20, 40, 20)
// Address: 0x00216240
static ColliderSpherePart g_largeExplosionSphere = { { 0.0f, 0.0f, 0.0f, 40.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x00216264
static ColliderSpherePart g_smallExplosionSphere = { { 0.0f, 0.0f, 0.0f, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x00216288
static ColliderSpherePart g_largeExplosion2Sphere = { { 0.0f, 0.0f, 0.0f, 40.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };
// Address: 0x002162AC
static ColliderSpherePart g_smallExplosion2Sphere = { { 0.0f, 0.0f, 0.0f, 20.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_EFFECT };

// Address: 0x000C6C40
// Status: matching
// Starts effect 0x21 at the position, lasts 120 frames and plays sound 0x22.
CLargeExplosion::CLargeExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_LARGEEXPLOSION, position, NULL);
	}
	this->counter = 0x78;
	ColliderSphere sphere = { &g_largeExplosionSphere, 1, { g_largeExplosionSphere.sphere.x, g_largeExplosionSphere.sphere.y, g_largeExplosionSphere.sphere.z, g_largeExplosionSphere.sphere.w } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
	g_missionPlayer->RequestSound(0x22, 3, position);
}

// Address: 0x000C6D60
// Status: matching
// Effect 0x20, 60 frames, no sound.
CSmallExplosion::CSmallExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_SMALLEXPLOSION, position, NULL);
	}
	this->counter = 0x3C;
	ColliderSphere sphere = { &g_smallExplosionSphere, 1, { g_smallExplosionSphere.sphere.x, g_smallExplosionSphere.sphere.y, g_smallExplosionSphere.sphere.z, g_smallExplosionSphere.sphere.w } };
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
// Effect 0x23, 120 frames and sound 0x22.
CLargeExplosion2::CLargeExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_LARGEEXPLOSION2, position, NULL);
	}
	this->counter = 0x78;
	ColliderSphere sphere = { &g_largeExplosion2Sphere, 1, { g_largeExplosion2Sphere.sphere.x, g_largeExplosion2Sphere.sphere.y, g_largeExplosion2Sphere.sphere.z, g_largeExplosion2Sphere.sphere.w } };
	this->query.collider = g_collisionManager.createColliderSphere(&sphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &sphere);
	PopMatrix();
	g_missionPlayer->RequestSound(0x22, 3, position);
}

// Address: 0x000C6F90
// Status: matching
// Effect 0x22, 60 frames, no sound.
CSmallExplosion2::CSmallExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CExplosion(lpParent, ActID, Flags) {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->handle = manager->CreateEffect(eEFFECT_SMALLEXPLOSION2, position, NULL);
	}
	this->counter = 0x3C;
	ColliderSphere sphere = { &g_smallExplosion2Sphere, 1, { g_smallExplosion2Sphere.sphere.x, g_smallExplosion2Sphere.sphere.y, g_smallExplosion2Sphere.sphere.z, g_smallExplosion2Sphere.sphere.w } };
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
// Makes the object of the kind (0 to 3); without a parent it belongs to the
// mission (action 9).
void MakeExplosion(CActBase * parent, D3DVECTOR * position, UINT kind) {
	if (parent == NULL) {
		parent = g_lpActMan->GetAction(eACTID_MISSION);
	}
	switch (kind) {
	case 0:
		new CLargeExplosion(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case 1:
		new CSmallExplosion(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case 2:
		new CLargeExplosion2(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	case 3:
		new CSmallExplosion2(parent, eACTID_NOTINDEXED, eACTFLAG_NONE, position);
		break;
	}
}

// 0x000C71F0 is the scalar deleting destructor of CExplosion (slot 0 of
// its vtable). 0x000C7210 (a jump to the destructor above) and 0x000C7220 are
// the implicit destructor and scalar deleting destructor of the four kinds,
// which the linker folded into one body each.

// Address: 0x000C71F0
// Status: matching
// CExplosion::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C7210
// Status: matching
// Symbol: ??1CLargeExplosion@@UAE@XZ
// The implicit destructor of the four kinds (a jump to ~CExplosion), folded
// into one body.

// Address: 0x000C7220
// Status: matching
// Symbol: ??_GCSmallExplosion2@@UAEPAXI@Z
// The scalar deleting destructor of the four kinds, folded into one body.
// The copy kept
// lies behind the destructor kept, so it is not the first kind's: each
// kind's comes out ahead of its destructor.

/* JSRF Decompilation: JSRF/Actor/CExpandingBlast.cpp
Object 0x000D0680-0x000D0A7D: the attack CExpandingBlast (vtable 0x001CE400)
and the function that makes one (0x000D09E0).
*/

#include "CExpandingBlast.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The sphere of the collider (the radius at 0x0C of the bounds is set by the
// constructor and scaled by every update)
// Address: 0x002166F4
static ColliderSpherePart g_blastSpherePart = { { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_AKUMU };
// Address: 0x00216718
static ColliderSphere g_blastSphere = { &g_blastSpherePart, 1, { 0.0f, 0.0f, 0.0f, 1.0f } };

// Address: 0x000D0680
// Status: matching
CExpandingBlast::CExpandingBlast(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position) : CActBase(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_AKUMU, 0, 0);
	this->model1 = file->models[14];
	this->model2 = file->models[15];
	this->textureKeys = file->textureKeys;
	this->animation = file->animations[25];
	this->frame = 0.0f;
	this->position = *position;
	this->scale = 1.0f;
	this->fade = 1.0f;
	this->index = 0;
	this->angle = 0;
	g_blastSphere.bounds.w = this->model1->wholeMesh->sphere.w;
	this->query.collider = g_collisionManager.createColliderSphere(&g_blastSphere);
	this->query.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->query.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->query.results = NULL;
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	g_collisionManager.TransformSphereCollider(this->query.collider, &g_blastSphere);
	g_collisionManager.TransformSphereCollider(this->query.collider, &g_blastSphere);
	PopMatrix();
}

// Address: 0x000D07A0
// Status: matching
CExpandingBlast::~CExpandingBlast() {
	if (this->query.collider != NULL) {
		g_collisionManager.freeCollider(this->query.collider);
	}
}

// Address: 0x000D0800
// Status: matching
// Plays the animation, flickers the texture of the second model and keeps the
// collider at the radius that the scale gives while the blast is bright.
void CExpandingBlast::Exec0Default() {
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	AnimPose out;
	SampleBonePose(this->animation, this->frame, 0, &out);
	this->scale = out.scale.x;
	if ((float)this->animation->frames - 15.0f <= this->frame) {
		this->fade -= (1.0f / 30.0f);
	}
	this->model2->partTextures[1] = this->textureKeys[this->index + 3];
	this->index++;
	if (this->index >= 8) {
		this->index = 0;
	}
	this->angle += 0x111;
	if (this->fade > 0.3f) {
		float radius = g_blastSphere.bounds.w * this->scale;
		this->query.collider->bounds.w = radius;
		this->query.collider->parts->sphere.w = radius;
		g_collisionManager.addColliderSphereQuery(&this->query);
	}
}

// Address: 0x000D08F0
// Status: matching
// Draw 12 stores the depth for sorting; draw 13 turns the models to the
// current view and draws them.
void CExpandingBlast::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position.x);
	switch (phase) {
	case eDRAWPHASE_SORTED3: {
		CDrawBase * view = (CDrawBase *)g_lpActMan->GetAction(g_lpActMan->m_CurrentDrawActID);
		int angles[3] = { 0 };
		if (view != NULL) {
			D3DVECTOR direction;
			vDiff(&direction, (D3DVECTOR *)view->cameraPosition, &this->position);
			g_missionGeometry->TurnTowards(angles, &direction, 0x8000);
		}
		RotateY(angles[1] + 0x8000);
		RotateX(angles[0]);
		RotateZ(this->angle);
		ProportionalScale(this->scale);
		this->model1->alphaOverride = this->fade;
		this->model1->Draw(0, 0);
		this->model2->alphaOverride = this->fade;
		this->model2->Draw(0, 0);
		break;
	}
	case eDRAWPHASE_DEPTH3: {
		D3DVECTOR vertex;
		TransformVertex(&vertex.x, NULL);
		this->m_fZ = vertex.z;
		break;
	}
	}
}

// Address: 0x000D09E0
// Status: matching
int MakeExpandingBlast(CActBase * parent, D3DVECTOR * position) {
	int ActID = g_lpActMan->GetFreeActionID(eACTID_EFFECT_MIN, eACTID_EFFECT_MAX);
	if (ActID >= 0) {
		new CExpandingBlast(parent, (eACTID)ActID, eACTFLAG_SORTED3, position);
	}
	return ActID;
}

// Address: 0x000D0A60
// Status: matching
// CExpandingBlast::`scalar_deleting_destructor', generated with the vtable.

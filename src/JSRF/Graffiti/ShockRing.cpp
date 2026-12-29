/* JSRF Decompilation: JSRF/Graffiti/ShockRing.cpp
CShockRing, the ring that CRobo drops: it grows, fades and hits the player.
*/

#include "ShockRing.hpp"
#include "../CMusashi.hpp"

// Address: 0x00219260
static ColliderSpherePart g_shockRingSpheres[3] = {
	{ { 0.0f, 0.0f, 0.0f, 1.5f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_ROBO },
	{ { 0.0f, 0.0f, 0.0f, 1.5f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_ROBO },
	{ { 0.0f, 0.0f, 0.0f, 1.5f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_EXPLOSION, eENEMY_ROBO }
};
// Address: 0x002192CC
static ColliderSphere g_shockRingSphere = { g_shockRingSpheres, 3, { 0.0f, 0.0f, 0.0f, 4.5f } };

// Three points on the ring: the one toward the player and one on each side
// Address: 0x002192E4
static D3DVECTOR g_shockRingCorners[3] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -3.0f, 0.0f, 0.0f },
	{ 3.0f, 0.0f, 0.0f }
};

// Address: 0x000EAD20
// Status: matching
CShockRing::CShockRing(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position)
	: CActBase(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
	this->model = file->models[5];
	this->position = *position;
	this->radius = 0.0f;
	this->alpha = 1.0f;
	this->unused_0x58 = 0.0f;
	this->body.collider = g_collisionManager.createColliderSphere(&g_shockRingSphere);
	this->body.mask1 = 1 << eCOLLIDERTYPE_EXPLOSION;
	this->body.mask2 = 1 << eCOLLIDERTYPE_MANIKIN;
}

// Address: 0x000EB1E0
// Status: matching
// CShockRing::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000EB200
// Status: matching
// Grows the ring to 300 units and fades it out from 200 on. It hits until it is half faded.
void CShockRing::Exec0Default() {
	float radius = this->radius + 1.1574074f;
	this->radius = radius;
	if (radius > 300.0f) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	} else if (radius > 200.0f) {
		this->alpha = 1.0f - (radius - 200.0f) * 0.01f;
	}
	if (this->alpha > 0.5f) {
		this->PlaceColliderSpheres();
	}
}

inline void CShockRing::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CShockRing::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CShockRing::Exec1Default() {
}

// Address: 0x000EADE0
// Status: matching
CShockRing::~CShockRing() {
	if (this->body.collider != NULL) {
		g_collisionManager.freeCollider(this->body.collider);
	}
}

// Address: 0x000EAE40
// Status: matching
// Draws the ring with its vertex shader, which spreads and fades it.
void CShockRing::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_BLENDED3) {
		CVertexShader * shader = g_lpMusashi->shockRingShader;
		if (g_lighting != FALSE) {
			g_lighting = FALSE;
			g_pMGameGLInterface->setLighting(FALSE);
		}
		TranslateCoord(&this->position.x);
		if (shader->SelectShader() >= 0) {
			D3DVECTOR4 first;
			D3DVECTOR4 second;
			first.x = 0.0f;
			first.y = 0.0f;
			first.z = 0.0f;
			first.w = this->radius;
			second.x = 1.0f;
			second.y = 1.0f;
			second.z = 1.0f;
			second.w = this->alpha;
			shader->SetShaderConstant(0, &first, 1);
			shader->SetShaderConstant(1, &second, 1);
			shader->SetShaderConstant(2, NULL, 2);
			shader->SetShaderConstant(6, NULL, 3);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_ONE);
			if (g_texIndexPerStage[0] != this->model->GetPartTexture(this->model->meshes->parts->partTextureIndex)) {
				g_texIndexPerStage[0] = this->model->GetPartTexture(this->model->meshes->parts->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, this->model->GetPartTexture(this->model->meshes->parts->partTextureIndex));
			}
			this->model->entryList->DrawBufferEntry(this->model->meshes->entry);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			shader->ClearShaderHandle();
		}
	}
}

// Address: 0x000EAFC0
// Status: matching
// Puts the three spheres that hit the player on the ring, where it faces them. The copies of whole vectors
// and reach only in the first use matter: written alike the function compiles differently.
void CShockRing::PlaceColliderSpheres() {
	ColliderSpherePart * parts = this->body.collider->parts;
	D3DVECTOR direction;
	D3DVECTOR first;
	D3DVECTOR second;
	D3DVECTOR third;
	vDiff(&direction, &g_missionPlayer->playerPosition, &this->position);
	int angle = ATan(direction.x, direction.z);
	PushIdentityMatrix();
	TranslateCoord(&this->position.x);
	RotateY(angle);
	float reach = this->radius + 8.0f;
	TranslateZ(reach);
	TransformVertex(&first.x, &g_shockRingCorners[0].x);
	TransformVertex(&second.x, &g_shockRingCorners[1].x);
	TransformVertex(&third.x, &g_shockRingCorners[2].x);
	PopMatrix();
	*(D3DVECTOR *)&this->body.collider->bounds = first;
	vNormalized(&parts[0].velocity, &direction);
	*(D3DVECTOR *)&parts[0].sphere = first;
	vDiff(&direction, &second, &this->position);
	vMultNorm(&direction, &direction, this->radius + 8.0f);
	vSum(&second, &this->position, &direction);
	vNormalized(&parts[1].velocity, &direction);
	*(D3DVECTOR *)&parts[1].sphere = second;
	vDiff(&direction, &third, &this->position);
	vMultNorm(&direction, &direction, this->radius + 8.0f);
	vSum(&third, &this->position, &direction);
	vNormalized(&parts[2].velocity, &direction);
	*(D3DVECTOR *)&parts[2].sphere = third;
	g_collisionManager.addColliderSphereQuery(&this->body);
}

// Address: 0x000EB160
// Status: matching
// Starts a shock ring at a place.
void __cdecl MakeShockRing(CMissionObject * object, D3DVECTOR * position) {
	int id = g_lpActMan->GetFreeActionID(eACTID_EFFECT_MIN, eACTID_EFFECT_MAX);
	if (id >= 0) {
		new CShockRing(object, (eACTID)id, eACTFLAG_BLENDED3, position);
	}
}

/* JSRF Decompilation: JSRF/Mission/CNoiseTank.cpp
CNoiseTank, one tank of a group that a mission object owns.
*/

#include "CNoiseTank.hpp"
#include "../Files/Files.hpp"

// The sphere that the members register for their collisions: two parts
// Address: 0x00218E70
static ColliderSpherePart g_noiseTankSphereParts[2] = {
	{ { { 0.0f, 14.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_NOISETANK },
	{ { { 0.0f, 4.0f, 0.0f }, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_NOISETANK }
};
// Address: 0x00218EB8
static ColliderSphere g_noiseTankSphere = { g_noiseTankSphereParts, 2, { { 0.0f, 9.0f, 0.0f }, 9.0f } };

// Address: 0x000E7A60
// Status: matching
CNoiseTank::CNoiseTank(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, NoiseTankRecord * record, UINT index)
	: CActBase(lpParent, ActID, Flags) {
	this->position = record->position;
	this->angles = record->angles;
	this->flags = eMEMBERFLAG_HIDDEN;
	this->state = STATE_WAIT_UNTIL_OUT_OF_VIEW;
	this->index = index;
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_NOISETANK, 0, 0);
	this->model = file->models[0];
	this->sphere = this->model->wholeMesh->sphere;
	if (!(record->flags & 1)) {
		this->animation = file->animations[0];
	} else {
		this->animation = file->animations[1];
	}
	this->frame = g_fRng.get() * ((float)this->animation->frames - 1.0f);
	this->body.collider = g_collisionManager.createColliderSphere(&g_noiseTankSphere);
	this->body.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->body.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->body.results = NULL;
	PushMatrix();
	TranslateCoord(&this->position);
	RotateY(this->angles.y + DEG(180));
	RotateX(this->angles.x);
	RotateZ(this->angles.z);
	g_collisionManager.TransformSphereCollider(this->body.collider, &g_noiseTankSphere);
	PopMatrix();
	this->pointId = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	if (this->pointId != -1) {
		g_pointRegistry.SetPointEnabled(this->pointId, FALSE);
	}
	this->releasePoint = 0;
	EnemyFile * second = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_EFFECT, 0, 0);
	if (second != NULL && record->flags == 0) {
		this->shadowModel = second->models[0];
	} else {
		this->shadowModel = NULL;
	}
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000E7670
// Status: matching
// The sound for an event of the owner (the callback that MakeNoiseTank stores
// in it).
int __cdecl PlayNoiseTankSound(int eventId, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(eENEMY_NOISETANK);
	int id;
	switch (eventId) {
	case eENEMYSOUND_BLOWUP:
		id = 5;
		break;
	case eENEMYSOUND_HIT:
		id = (int)(g_missionPlayer->random->get() * 4.0f);
		break;
	case 0x2A:
		id = 4;
		break;
	default:
		return -1;
	}
	if (id != -1) {
		return g_missionPlayer->RequestSound(group, id, position);
	}
	return -1;
}

// Address: 0x000E76F0
// Status: matching
CNoiseTank::~CNoiseTank() {
	if (this->pointId != -1) {
		g_pointRegistry.RemovePoint(this->pointId);
	}
	if (this->body.collider != NULL) {
		g_collisionManager.freeCollider(this->body.collider);
	}
}

// Address: 0x000E7770
// Status: matching
void CNoiseTank::Exec0Default() {
	(this->*g_noiseTankStates[this->state])();
}

// Address: 0x000E7790
// Status: matching
// Draws the member: places the model, fades it with the distance and animates it.
void CNoiseTank::DrawMember() {
	TranslateCoord(&this->position);
	if (this->releasePoint != 0) {
		g_missionGeometry->ReleasePoint(&this->pointId);
		this->releasePoint = 0;
	}
	g_missionGeometry->UpdatePointSprite(this->pointId);
	TransformVertex(&this->sphere.centre, &this->model->wholeMesh->sphere.centre);
	int visibility = g_missionGeometry->GetVisibility(this->model, &this->sphere, 100.0f, 300.0f, 500.0f);
	if (visibility == eVISIBILITY_HIDDEN) {
		return;
	}
	if (visibility == eVISIBILITY_NEAR) {
		SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
	} else if (visibility == eVISIBILITY_MIDDLE) {
		SET_MODEL_FLAG(this->model, eMODELFLAG_OUTLINED, TRUE);
	} else {
		this->model->flags = this->model->flags & ~eMODELFLAG_OUTLINED;
	}
	RotateY(this->angles.y + DEG(180));
	RotateX(this->angles.x);
	RotateZ(this->angles.z);
	this->model->stage1VOffset = this->light;
	this->model->Draw(this->animation, this->frame);
}

// Address: 0x000E7890
// Status: matching
// Shows the tank and its point on the map once nobody can see it appear.
void CNoiseTank::WaitUntilOutOfView() {
	if (!g_missionGeometry->IsSphereInView(&this->sphere, 500.0f)) {
		this->flags &= ~eMEMBERFLAG_HIDDEN;
		if (this->pointId != -1) {
			g_pointRegistry.SetPointEnabled(this->pointId, TRUE);
		}
		this->state = STATE_LOOP_IDLE;
	}
}

// Address: 0x000E78F0
// Status: matching
// Takes the tank off the path, records it as done and shows the effect.
void CNoiseTank::Vanish() {
	this->state = STATE_WAIT_TO_DELETE;
	this->counter = 0;
	this->RemoveFromOwner();
	g_SaveData.SetNoiseTankDone(this->index);
	PushMatrix();
	TranslateCoord(&this->position);
	RotateY(this->angles.y + DEG(180));
	RotateX(this->angles.x);
	RotateZ(this->angles.z);
	SpawnFadingModel(eFADINGMODEL_NOISETANK);
	PopMatrix();
	D3DVECTOR effect = this->position;
	effect.y += 10.0f;
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_NOISETANKVANISH, &effect, NULL);
	}
	this->owner->PlayEventSound(eENEMYSOUND_BLOWUP, &effect);
}

// Address: 0x000E79C0
// Status: matching
// Lets a frame pass before the member is deleted.
void CNoiseTank::WaitToDelete() {
	this->state = STATE_DELETE_MEMBER;
}

// Address: 0x000E79D0
// Status: matching
void CNoiseTank::DeleteMember() {
	if (this != NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
	this->flags |= eMEMBERFLAG_OVER;
}

// Address: 0x000E7A00
// Status: matching
// Draws the tanks of the owner.
void CNoiseTankDrawer::Draw(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_DEPTH2:
		this->owner->m_fZ = 20.0f;
		break;
	case eDRAWPHASE_SORTED2: {
		CMissionMember * first = this->owner->firstMember;
		if (first != NULL) {
			CNoiseTank * member = (CNoiseTank *)first;
			while (member != NULL) {
				PushMatrix();
				member->DrawMember();
				PopMatrix();
				if (member->next == NULL) {
					break;
				}
				member = (CNoiseTank *)member->next;
			}
		}
		break;
	}
	}
}

// Address: 0x000E7C80
// Status: matching
// CNoiseTank::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018BFA0
// Status: matching
// Symbol: _$E1
// Address: 0x002584A0
NoiseTankState g_noiseTankStates[] = {
	&CNoiseTank::WaitUntilOutOfView, &CNoiseTank::LoopIdle, &CNoiseTank::Vanish,
	&CNoiseTank::WaitToDelete, &CNoiseTank::DeleteMember,
};

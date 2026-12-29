/* JSRF Decompilation: JSRF/Actor/CPlacedKigurumi.cpp
Object 0x000E2A20-0x000E3085: the class CPlacedKigurumi (vtable 0x001CEAC0, 53
slots; second vtable 0x001CEAB4 at 0x44; 0x204 bytes), one of the objects that
the factory 0x000E2F60 makes for a mission object, the sound callback that the
factory stores in its owner and the factory. It derives from CPlacedEnemy
(CPlacedEnemy, constructor 0x000F5E70, destructor 0x000F60C0) and overrides
the slots 16 (0x000E2BF0, the start: its own tag and collider) and 35
(0x000E2D60: the hit, like CKigurumi::HandleContacts). Its
constructor is expanded in the factory (a call of 0x000F5E70 and the two
stores of the vtables); the destructor is the implicit one, 0x000E3080, a
jump to 0x000F60C0, with the scalar deleting
destructor 0x000E3060 (slot 0) calling it.
*/

#include "CPlacedKigurumi.hpp"
#include "../Files/Files.hpp"

// The mark of the tag and the tag that the object registers
// Address: 0x002184A8
static TagMarkSource g_placedKigurumiTagMark = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 26.996f, 0.0f },
	{ 0.0f, 14.279749f, 0.0f }
};

// Address: 0x00218550
static TagData g_placedKigurumiTag = {
	{ {
		{ -30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ 30.0f, -40.0f, 30.0f },
		{ -30.0f, -40.0f, 30.0f },
		{ 30.0f, -40.0f, -30.0f },
		{ -30.0f, 40.0f, -30.0f }
	}, {
		{ -1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, -1.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f }
	} },
	{ 0.0f, 26.996f, 0.0f },
	&g_placedKigurumiTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// Address: 0x00218608
// The numbers of the base class (see g_placedEnemyConfig); not read by any code
PlacedEnemyConfig g_placedKigurumiConfig = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.055555556f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0xB4
};

// Address: 0x00218664
PlacedEnemyDelays g_placedKigurumiDelays = { 120, 1, 100.0f, 6, 6, 1, 30, 90, 0 };

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00218688
static ColliderSpherePart g_placedKigurumiColliderParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eMISSIONOBJECTKIND_PLACEDKIGURUMI },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eMISSIONOBJECTKIND_PLACEDKIGURUMI }
};
// Address: 0x002186D0
static ColliderSphere g_placedKigurumiCollider = { g_placedKigurumiColliderParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

// Address: 0x002186E8
// The places of the effects (the first is the one of the base class)
D3DVECTOR g_placedEnemyEffectPlaces[2] = {
	{ 0.055f, -5.0f, -1.18f },
	{ 0.055f, -6.0f, -1.18f }
};

inline void CPlacedEnemy::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000E2A20
// Status: matching
// The sound for an event of the owner (the callback that MakePlacedKigurumi stores
// in it): the events 10 and 16 pick one of a few at random.
int __cdecl PlayPlacedKigurumiSound(int event, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(5);
	int id;
	switch (event) {
	case eENEMYSOUND_NOTICE:
		id = 0;
		break;
	case eENEMYSOUND_RAISE:
		id = 6 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case 44:
		id = 0xB;
		break;
	case eENEMYSOUND_ATTACK:
		id = 0xC;
		break;
	case 45:
		id = 0xF;
		break;
	case eENEMYSOUND_HIT:
		id = 0x10 - (int)(g_missionPlayer->random->get() * -3.0f);
		break;
	case eENEMYSOUND_BEATEN:
		id = 0x13;
		break;
	case eENEMYSOUND_DIVELANDING:
		id = 0x14;
		break;
	case eENEMYSOUND_ARMOUROFF:
		id = 0x18;
		break;
	case eENEMYSOUND_GUN:
		group = 0x22;
		id = 4;
		break;
	case eENEMYSOUND_GUNHITS:
		group = 0x22;
	case 43:
		id = 5;
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, position);
}

// Address: 0x000E2BF0
// Status: matching
// Slot 16: as the base class, with its own tag and collider; the tag stays inactive until the armour is knocked off.
void CPlacedKigurumi::PlaceAtStart() {
	if (this->owner->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_placedKigurumiTag, -1, -1, TRUE, 1.0f, 1, this->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
	}
	this->target = this->startPosition;
	this->position = this->startPosition;
	this->angles.z = 0;
	this->angles.x = 0;
	this->lastAnimState = ANIMATION_STAND;
	this->animState = ANIMATION_STAND;
	this->animPhase = eANIMATIONPHASE_START;
	this->blendFrom = 0;
	this->turnAnim = 0;
	this->frame = 0.0f;
	this->turnPoseTime = 0.0f;
	this->blendFromFrame = 0;
	this->turnFrame = 0.0f;
	this->fall = 0.0f;
	this->speed = 0.0f;
	this->pickupSpawned = 0;
	this->counter = 0;
	this->releasePoint = 0;
	this->angles.y = this->startHeading;
	this->state = STATE_WAIT_UNTIL_OUT_OF_VIEW;
	this->blink = 1.0f;
	this->blinkCount = 0;
	this->fadeLevel = 1.0f;
	this->flags |= eMEMBERFLAG_ARMOURED;
	this->armour = 3;
	this->collider = g_collisionManager.createColliderSphere(&g_placedKigurumiCollider);
	this->colliderTemplate = &g_placedKigurumiCollider;
	this->sphereQuery.collider = this->collider;
	this->sphereQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->sphereQuery.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->light = g_lightStack.LightValue(&this->position, -1);
}

// Address: 0x000E2D60
// Status: matching
// Slot 35: while it has its armour, looks for the contact of the collider that comes
// from the player (kind 0) and, when the player is boosting, throws the
// object away from it: like CKigurumi::HandleContacts.
void CPlacedKigurumi::HandleContacts() {
	if (this->armour == 0) {
		CPlacedEnemy::HandleContacts();
		return;
	}
	ColliderResult * hit = this->sphereQuery.results;
	while (hit != NULL) {
		if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
			g_missionGeometry->ReflectContact(&this->moveDirection, hit, 0.1f, 1.0f);
			if (this->moveDirection.x != 0.0f || this->moveDirection.z != 0.0f) {
				this->moveDirection.y = 0.0f;
				vNormalized(&this->moveDirection, &this->moveDirection);
			}
			CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
			if (player != NULL && player->boostTimer > 0) {
				D3DVECTOR side;
				this->owner->speed = 0;
				vVecProd(&side, &this->step, &this->moveDirection);
				if (side.y >= 0.0f) {
					this->BounceRight();
				} else {
					this->BounceLeft();
				}
				this->flags = (this->flags & ~(eMEMBERFLAG_DIVES | eMEMBERFLAG_GETSUP | eMEMBERFLAG_LIES)) | eMEMBERFLAG_BOUNCED | eMEMBERFLAG_THROWN;
				PushIdentityMatrix();
				TranslateCoord(&this->position.x);
				this->model->Animate(this->currentPose, 0.0f);
				this->model->LoadMeshMatrix(9);
				TransformVertex(&side.x, NULL);
				CEffectManager * sounds = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
				if (sounds != NULL) {
					sounds->CreateEffect(eEFFECT_KNOCKEDARMOUR, &side, NULL);
				}
				this->model->LoadMeshMatrix(0xB);
				TransformVertex(&side.x, NULL);
				SpawnKigurumiPiece(0, &side, &this->moveDirection, this->angles.y);
				EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KIGURUMI, 0, 0);
				this->model = (CLayeredModel *)file->models[3];
				this->flags &= ~eMEMBERFLAG_ARMOURED;
				this->armour = 0;
				this->owner->RunCallback(eENEMYSOUND_HIT, &side);
				this->owner->RunCallback(eENEMYSOUND_ARMOUROFF, &side);
				PopMatrix();
				return;
			}
			break;
		}
		hit = hit->next;
	}
	this->flags &= ~eMEMBERFLAG_BOUNCED;
}

// Address: 0x000E2F60
// Status: matching
// Makes an object for each record of the mission object and hands the owner
// the sound callback.
void __cdecl MakePlacedKigurumi(CMissionObject * owner, PlacedEnemyRecords * record) {
	PlacedEnemyRecord * entry = record->records;
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < record->count; i++, entry++) {
		CPlacedKigurumi * member = new CPlacedKigurumi(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_SORTED2, entry);
		member->AddToOwner(prev, owner, i);
		prev = member;
	}
	owner->callback = PlayPlacedKigurumiSound;
}

// Address: 0x000E3060
// Status: matching
// CPlacedKigurumi::`scalar_deleting_destructor', generated with the vtable.

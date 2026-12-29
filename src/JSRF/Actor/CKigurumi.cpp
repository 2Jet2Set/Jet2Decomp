/* JSRF Decompilation: JSRF/Actor/CKigurumi.cpp
Object 0x000E2070-0x000E2A1F: the mission object CKigurumi (vtable
0x001CE980, 0x3D0 bytes), one of a squad that the factory 0x000E27F0 makes for
a mission object, the sound callback that the factory stores in its owner, and
the factory. It is the sibling of CArmed (CArmed) and
CKeikan (CKeikan), with the overrides of slots 16 (0x000E2490) and
46 (0x000E24B0) like CArmed.
*/

#include "CKigurumi.hpp"
#include "../Files/Files.hpp"

// The mark of the tag and the tag that the squad registers
// Address: 0x00218170
static TagMarkSource g_kigurumiTagMark = {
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

// Address: 0x00218218
static TagData g_kigurumiTag = {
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
	&g_kigurumiTagMark, 1,
	(eTAGTYPE)0, 0, NULL, NULL, NULL
};

// Address: 0x002182D0
static RouteWalkerParams g_kigurumiWalkParams = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.055555556f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0xB4
};

// Address: 0x0021832C
static MissionStateParams g_kigurumiStateParams = { 0xF0, 0xB4, 0x258, 200.0f, NULL };

// The places of the members of a squad of 1 to 5 (one more than the members)
// Address: 0x00218340
static D3DVECTOR g_kigurumiFormation1[2] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00218358
static D3DVECTOR g_kigurumiFormation2[3] = {
	{ -10.0f, 0.0f, -10.0f },
	{ 10.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x0021837C
static D3DVECTOR g_kigurumiFormation3[4] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 15.0f, 0.0f, 8.0f },
	{ -15.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x002183AC
static D3DVECTOR g_kigurumiFormation4[5] = {
	{ 8.0f, 0.0f, -10.0f },
	{ -23.0f, 0.0f, -4.0f },
	{ 23.0f, 0.0f, 2.0f },
	{ -8.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x002183E8
static D3DVECTOR g_kigurumiFormation5[6] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 25.0f, 0.0f, -3.0f },
	{ -25.0f, 0.0f, -3.0f },
	{ 14.0f, 0.0f, 8.0f },
	{ -14.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00218430
static D3DVECTOR * g_kigurumiFormations[5] = { g_kigurumiFormation1, g_kigurumiFormation2, g_kigurumiFormation3, g_kigurumiFormation4, g_kigurumiFormation5 };

// Address: 0x00218444
static int g_kigurumiTypeFlags = 0x2239;

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00218448
static ColliderSpherePart g_kigurumiColliderParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_KIGURUMI },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_KIGURUMI }
};
// Address: 0x00218490
static ColliderSphere g_kigurumiCollider = { g_kigurumiColliderParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

inline void CSquadEnemy::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Slots 36 and 38: copies of slots 32 and 27 that the linker folded.
inline void CSquadEnemy::LandRight() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_BACKWARD;
		this->counter = 0;
	}
}

inline void CSquadEnemy::LandLeft() {
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->state = STATE_LIE_FORWARD;
		this->counter = 0;
	}
}

// Address: 0x000E2070
// Status: matching
// The sound for an event of the owner (the callback that MakeKigurumi stores in
// it): the events 10 and 16 pick one of a few at random.
int __cdecl PlayKigurumiSound(int event, D3DVECTOR * soundPosition) {
	int group = g_missionGeometry->GetSoundGroup(5);
	int id;
	switch (event) {
	case eENEMYSOUND_NOTICE:
		id = 0;
		break;
	case 43:
		id = 5;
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
	case eENEMYSOUND_WALK:
		id = 0x15;
		break;
	case eENEMYSOUND_WALKTWO:
		id = 0x16;
		break;
	case eENEMYSOUND_WALKMANY:
		id = 0x17;
		break;
	case eENEMYSOUND_ARMOUROFF:
		id = 0x18;
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, soundPosition);
}

// State tables, defined with the object's data.
extern SquadEnemyState g_kigurumiStateTable[];
extern SquadEnemyState g_kigurumiAnimationStateTable[];

// Address: 0x000E2260
// Status: matching
CKigurumi::CKigurumi(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags)
	: CSquadEnemy(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KIGURUMI, 0, 0);
	this->model = (CLayeredModel *)file->models[0];
	this->animations = file->animations;
	this->animationPhase = eANIMATIONPHASE_START;
	this->animation_state = this->lastAnimationState = ANIMATION_IDLE;
	this->animation = this->animations[15];
	this->secondFrame = 0.0f;
	this->frame = 0.0f;
	this->overlayFrame = 0.0f;
	this->blendFrame = 0.0f;
	this->state = STATE_RESET;
	this->flags |= eMEMBERFLAG_HIDDEN | eMEMBERFLAG_WAITS;
	this->sphere = this->model->wholeMesh->sphere;
	this->typeFlags = g_kigurumiTypeFlags;
	this->states = g_kigurumiStateTable;
	this->animationStates = g_kigurumiAnimationStateTable;
	this->pose1 = NewAnimation(this->animations[0], 1);
	this->pose2 = NewAnimation(this->animations[0], 1);
	this->blendPose = NewAnimation(this->animations[0], 1);
	PoseTreeAtTime(this->model->meshes, this->pose1, 0, this->animation, 0.0f);
	this->bodyQuery.collider = g_collisionManager.createColliderSphere(&g_kigurumiCollider);
	this->colliderTemplate = &g_kigurumiCollider;
	this->sweepFrom.w = 4.0f;
	this->sweepTo.w = 4.0f;
	if (lpParent->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_kigurumiTag, -1, -1, TRUE, 1.0f, 1, this->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
		this->flags |= eMEMBERFLAG_ARMOURED;
	}
	this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
}

// Address: 0x000E2470
// Status: matching
CKigurumi::~CKigurumi() {
}

// Address: 0x000E2490
// Status: matching
void CKigurumi::Reset() {
	CSquadEnemy::Reset();
	this->armour = 3;
}

// Address: 0x000E24B0
// Status: matching
// Same function as CArmed::HandleContacts (CArmed), written the same way, with the boost test in a BOOL and
// the first exit as a break; the end differs: this one plays the effect at the mark (SpawnKigurumiPiece) instead of
// resetting the model first.
void CKigurumi::HandleContacts() {
	if (this->armour == 0) {
		CSquadEnemy::HandleContacts();
		return;
	}
	float speed = 0.0f;
	D3DVECTOR forward;
	D3DVECTOR side;
	for (ColliderResult * hit = this->bodyQuery.results; hit != NULL; hit = hit->next) {
		if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
			if (this->owner->flags & eOBJECTFLAG_WAITS) {
				this->owner->flags |= eOBJECTFLAG_WAKES;
			}
			g_missionGeometry->ReflectContact(&this->direction, hit, 0.1f, 1.0f);
			if (this->direction.x != 0.0f || this->direction.z != 0.0f) {
				this->direction.y = 0.0f;
				vNormalized(&this->direction, &this->direction);
				speed = g_missionPlayer->playerSpeed;
			}
			CPlayer * player = (CPlayer *)g_lpActMan->GetAction(eACTID_PLAYER_MIN);
			BOOL boosting = player != NULL && player->boostTimer > 0;
			if (!boosting) {
				if (this->armour == 0 && this->TryGrabPlayer()) {
					break;
				}
				vProd(&this->direction, &hit->normal, -hit->depth);
				this->nextPosition.x += this->direction.x;
				this->flags |= eMEMBERFLAG_INAIR;
				this->nextPosition.z += this->direction.z;
				break;
			}
			g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
			float d = vDot(&this->direction, &forward);
			this->speed = speed;
			if (d > 0.7f) {
				this->BounceForward();
			} else if (d < -0.7f) {
				this->BounceBackward();
			} else {
				vVecProd(&side, &forward, &this->direction);
				if (side.y >= 0.0f) {
					this->BounceRight();
				} else {
					this->BounceLeft();
				}
			}
			if (this->speed > 2.3148148f) {
				this->speed = 2.3148148f;
			}
			g_missionGeometry->NudgeDirection(&g_missionPlayer->moveVector, &this->direction);
			this->flags = (this->flags & ~(eMEMBERFLAG_CLINGS | eMEMBERFLAG_GETSUP | eMEMBERFLAG_LIES)) | eMEMBERFLAG_THROWN;
			PushIdentityMatrix();
			TranslateCoord(&this->position.x);
			this->model->Animate(this->pose1, 0.0f);
			this->model->LoadMeshMatrix(8);
			TransformVertex(&forward.x, NULL);
			CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (effects != NULL) {
				effects->CreateEffect(eEFFECT_KNOCKEDARMOUR, &forward, NULL);
			}
			this->model->LoadMeshMatrix(0xB);
			TransformVertex(&forward.x, NULL);
			SpawnKigurumiPiece(0, &forward, &this->direction, this->angles.y);
			EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KIGURUMI, 0, 0);
			this->model = (CLayeredModel *)file->models[1];
			this->flags &= ~eMEMBERFLAG_ARMOURED;
			this->armour = 0;
			this->owner->RunCallback(eENEMYSOUND_HIT, &forward);
			this->owner->RunCallback(eENEMYSOUND_ARMOUROFF, &forward);
			PopMatrix();
			return;
		}
		if (hit->otherType == eCOLLIDERTYPE_ENEMY) {
			vProd(&this->direction, &hit->normal, hit->depth * -0.5f);
			this->nextPosition.x += this->direction.x;
			this->nextPosition.z += this->direction.z;
		}
	}
}

// Address: 0x000E27F0
// Status: matching
// Makes the squad of a mission object, as MakeArmed does.
void MakeKigurumi(CMissionObject * owner) {
	CRouteWalker * walk = new CRouteWalker;
	CSquadAttack * state = new CSquadAttack;
	walk->params = &g_kigurumiWalkParams;
	walk->owner = owner;
	state->owner = owner;
	state->params = &g_kigurumiStateParams;
	g_kigurumiStateParams.hopFrames = &walk->params->hopFrames;
	owner->walker = walk;
	owner->attack = state;
	owner->formation = g_kigurumiFormations[owner->memberCount - 1];
	owner->firstMember = NULL;
	owner->callback = PlayKigurumiSound;
	int * angles = &owner->angles.x;
	PushIdentityMatrix();
	TranslateCoord(&owner->position.x);
	RotateZ(angles[2]);
	RotateY(angles[1] + 0x8000);
	RotateX(angles[0]);
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < (UINT)owner->memberCount; i++) {
		CKigurumi * member = new CKigurumi(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_NONE);
		member->walker = walk;
		member->AddToOwner(prev, owner, i);
		prev = member;
		TransformVertex(&prev->position.x, &owner->formation[i].x);
		member->nextPosition = prev->position;
		prev->origin = prev->position;
		prev->angles = owner->angles;
	}
	PopMatrix();
}

// Address: 0x000E2A00
// Status: matching
// CKigurumi::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018B770
// Status: matching
// Symbol: _$E1
// Address: 0x002581A0
SquadEnemyState g_kigurumiStateTable[] = {
	&CSquadEnemy::Reset, &CSquadEnemy::WaitForPlayer, &CSquadEnemy::WaitForAnimEnd,
	&CSquadEnemy::KeepFormation, &CSquadEnemy::StartDive, &CSquadEnemy::Airborne,
	&CSquadEnemy::LieAfterDive, &CSquadEnemy::GetUp, &CSquadEnemy::ReturnToPlace,
	&CSquadEnemy::FlyForwardSoft, &CSquadEnemy::FlyForwardHard, &CSquadEnemy::LandForward,
	&CSquadEnemy::LieForward, &CSquadEnemy::GetUpForward, &CSquadEnemy::FlyBackwardSoft,
	&CSquadEnemy::FlyBackwardHard, &CSquadEnemy::LandBackward, &CSquadEnemy::LieBackward,
	&CSquadEnemy::GetUpBackward, &CSquadEnemy::FlyRight, &CSquadEnemy::LandRight,
	&CSquadEnemy::FlyLeft, &CSquadEnemy::LandLeft, &CSquadEnemy::ClingToPlayer,
	&CSquadEnemy::DropForward, &CSquadEnemy::DropBackward, &CSquadEnemy::Tagged,
	&CSquadEnemy::StartFatalFall, &CSquadEnemy::FatalFall, &CSquadEnemy::Vanish,
};

// Address: 0x0018B960
// Status: matching
// Symbol: _$E3
// Address: 0x002580B0
SquadEnemyState g_kigurumiAnimationStateTable[] = {
	&CSquadEnemy::PlayStand, &CSquadEnemy::PlayWalk, &CSquadEnemy::PlayDive,
	&CSquadEnemy::PlayDiveLanding, &CSquadEnemy::PlayLieAfterDive, &CSquadEnemy::PlayGetUpAfterDive,
	&CSquadEnemy::PlayIdle, &CSquadEnemy::PlayNotice, &CSquadEnemy::PlayFlyForwardSoft,
	&CSquadEnemy::PlayFlyForwardHard, &CSquadEnemy::PlayLandForward, &CSquadEnemy::PlayGetUpForward,
	&CSquadEnemy::PlayFlyBackwardSoft, &CSquadEnemy::PlayFlyBackwardHard, &CSquadEnemy::PlayLandBackward,
	&CSquadEnemy::PlayGetUpBackward, &CSquadEnemy::PlayFlyRight, &CSquadEnemy::PlayLandRight,
	&CSquadEnemy::PlayFlyLeft, &CSquadEnemy::PlayLandLeft, &CSquadEnemy::PlayGrab,
	&CSquadEnemy::PlayHold, &CSquadEnemy::PlayDropForward, &CSquadEnemy::PlayDropBackward,
	&CSquadEnemy::PlayTagged, &CSquadEnemy::HoldLastFrame, &CSquadEnemy::PlayFallForward,
	&CSquadEnemy::PlayFallForwardLanding, &CSquadEnemy::PlayFallBackward, &CSquadEnemy::PlayFallBackwardLanding,
};

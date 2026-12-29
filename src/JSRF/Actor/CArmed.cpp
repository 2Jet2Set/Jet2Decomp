/* JSRF Decompilation: JSRF/Actor/CArmed.cpp
Object 0x000D4470-0x000D516D: the mission object CArmed (vtable
0x001CE478, 0x3D0 bytes), one of a squad that the factory 0x000D4F40 makes for
a mission object, the sound callback that the factory stores in its owner, and the factory.

Order. The callback, the factory that stores it, then the class. The factory
waits for the constructor behind it, so it comes out behind the thunks, which
end the first pass, and ahead of the scalar deleting destructor. Its data (0x00216A90-0x00216DC7: two tag
volumes, the parameters of the walk and of the state machine, the formations of the squad, the collider) sits between the data of CArmKaijin (up to
0x00216A8F) and the state table of its later methods (0x00216DC8). Its
exception handler stubs are 0x00188B38 (constructor) and 0x00188B71 (factory).
*/

#include "CArmed.hpp"
#include "../Files/Files.hpp"

// The mark of the tag and the tag that the squad registers
// Address: 0x00216A90
static TagMarkSource g_armedTagMark = {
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
	{ 0.0f, 24.06456f, 0.015944f },
	{ 0.0f, 14.56456f, 0.015944f }
};

// Address: 0x00216B38
static TagData g_armedTag = {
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
	{ 0.0f, 24.06456f, 0.015944f },
	&g_armedTagMark, 1,
	eTAGTYPE_SS, 0, NULL, NULL, NULL
};

// Address: 0x00216BF0
static RouteWalkerParams g_armedWalkParams = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.06388889f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0xB4
};

// Address: 0x00216C4C
static MissionStateParams g_armedStateParams = { 0xF0, 0xB4, 0x258, 200.0f, NULL };

// The places of the members of a squad of 1 to 5 (one more than the members)
// Address: 0x00216C60
static D3DVECTOR g_armedFormation1[2] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00216C78
static D3DVECTOR g_armedFormation2[3] = {
	{ -10.0f, 0.0f, -10.0f },
	{ 10.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00216C9C
static D3DVECTOR g_armedFormation3[4] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 15.0f, 0.0f, 8.0f },
	{ -15.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00216CCC
static D3DVECTOR g_armedFormation4[5] = {
	{ 8.0f, 0.0f, -10.0f },
	{ -23.0f, 0.0f, -4.0f },
	{ 23.0f, 0.0f, 2.0f },
	{ -8.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00216D08
static D3DVECTOR g_armedFormation5[6] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 25.0f, 0.0f, -3.0f },
	{ -25.0f, 0.0f, -3.0f },
	{ 14.0f, 0.0f, 8.0f },
	{ -14.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00216D50
static D3DVECTOR * g_armedFormations[5] = { g_armedFormation1, g_armedFormation2, g_armedFormation3, g_armedFormation4, g_armedFormation5 };

// Address: 0x00216D64
static int g_armedTypeFlags = 0x2239;

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00216D68
static ColliderSpherePart g_armedSphereParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_ARMED },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_ARMED }
};
// Address: 0x00216DB0
static ColliderSphere g_armedSphere = { g_armedSphereParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

inline void CSquadEnemy::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000D4470
// Status: matching
// The sound for an event of the owner (the callback that MakeArmed stores in
// it): the events 8, 16 and 17 pick one of a few at random.
int __cdecl PlayArmedSound(int event, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(4);
	int id;
	switch (event) {
	case eENEMYSOUND_WALK:
		group = 0x22;
		id = 0;
		break;
	case eENEMYSOUND_WALKTWO:
		group = 0x22;
		id = 1;
		break;
	case eENEMYSOUND_WALKMANY:
		group = 0x22;
		id = 2;
		break;
	case eENEMYSOUND_NOTICE:
		id = (int)(g_missionPlayer->random->get() * 3.0f);
		break;
	case eENEMYSOUND_ATTACK:
		id = 0xE;
		break;
	case eENEMYSOUND_HIT:
		id = 0x14 - (int)(g_missionPlayer->random->get() * -5.0f);
		break;
	case eENEMYSOUND_BEATEN:
		id = 0x19 - (int)(g_missionPlayer->random->get() * -3.0f);
		break;
	case eENEMYSOUND_ARMOUROFF:
		id = 0x1D;
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, position);
}

// Address: 0x000D4F40
// Status: matching
// Makes the squad of a mission object: one walker and one attack for all, and the members on their places in
// the formation.
void MakeArmed(CMissionObject * owner) {
	CRouteWalker * walk = new CRouteWalker;
	CSquadAttack * state = new CSquadAttack;
	walk->params = &g_armedWalkParams;
	walk->owner = owner;
	state->owner = owner;
	state->params = &g_armedStateParams;
	g_armedStateParams.hopFrames = &walk->params->hopFrames;
	owner->walker = walk;
	owner->attack = state;
	owner->formation = g_armedFormations[owner->memberCount - 1];
	owner->firstMember = NULL;
	owner->callback = PlayArmedSound;
	int * angles = &owner->angles.x;
	PushIdentityMatrix();
	TranslateCoord(&owner->position.x);
	RotateZ(angles[2]);
	RotateY(angles[1] + 0x8000);
	RotateX(angles[0]);
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < (UINT)owner->memberCount; i++) {
		CArmed * member = new CArmed(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_NONE);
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

// The state tables, defined at the end of the file.
extern SquadEnemyState g_armedStateTable[30];
extern SquadEnemyState g_armedAnimationStateTable[30];

// Address: 0x000D4590
// Status: matching
CArmed::CArmed(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags)
	: CSquadEnemy(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ARMED, 0, 0);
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
	this->typeFlags = g_armedTypeFlags;
	this->states = g_armedStateTable;
	this->animationStates = g_armedAnimationStateTable;
	this->pose1 = NewAnimation(this->animations[0], 1);
	this->pose2 = NewAnimation(this->animations[0], 1);
	this->blendPose = NewAnimation(this->animations[0], 1);
	PoseTreeAtTime(this->model->meshes, this->pose1, 0, this->animation, 0.0f);
	this->bodyQuery.collider = g_collisionManager.createColliderSphere(&g_armedSphere);
	this->colliderTemplate = &g_armedSphere;
	this->sweepFrom.w = 4.0f;
	this->sweepTo.w = 4.0f;
	if (lpParent->flags & eOBJECTFLAG_TAGGABLE) {
		this->tag = g_lpTagManager.AddTag(&g_armedTag, -1, -1, TRUE, 0.5f, 1, this->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
		this->flags |= eMEMBERFLAG_ARMOURED;
	}
	this->point = g_pointRegistry.AddPoint(ePOINTTYPE_ENEMY, FALSE, -1, -1);
	if (this->point != -1) {
		g_pointRegistry.SetPointEnabled(this->point, FALSE);
	}
}

// Address: 0x000D47B0
// Status: matching
CArmed::~CArmed() {
}

// Address: 0x000D47D0
// Status: matching
void CArmed::Reset() {
	CSquadEnemy::Reset();
	this->armour = 1;
}

// Address: 0x000D47F0
// Status: matching
// Symbol: ?WaitForPlayer@CArmed@@UAEXXZ
// Slot 17, the body of CSquadEnemy's (CSquadEnemy). The linker keeps this
// copy, so the vtables of the whole family point here.
void CArmed::WaitForPlayer() {
	if (!(this->flags & eMEMBERFLAG_HIDDEN)) {
		if (this->point != -1) {
			g_pointRegistry.SetPointEnabled(this->point, 1);
		}
	}
	if (this->flags & eMEMBERFLAG_LEAVES) {
		this->state = STATE_KEEP_FORMATION;
		this->animation_state = ANIMATION_WALK;
		return;
	}
	if (!(this->flags & eMEMBERFLAG_WAITS)) {
		this->state = STATE_WAIT_FOR_ANIM_END;
		this->animation_state = ANIMATION_NOTICE;
		return;
	}
	this->HandleContacts();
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

// Address: 0x000D4860
// Status: matching
// The contacts while the armour is on: a player who does not boost only pushes the member aside; one who
// boosts bounces it away and breaks the armour (the second model), after which it is an ordinary CSquadEnemy.
void CArmed::HandleContacts() {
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
				if (this->armour == 0 && this->TryGrabPlayer()) {   // never TRUE: armour is not 0 here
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
			this->model->LoadMeshMatrix(0);
			SpawnFadingModel(eFADINGMODEL_ARMOUR);
			EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ARMED, 0, 0);
			this->model = (CLayeredModel *)file->models[1];
			this->flags &= ~eMEMBERFLAG_ARMOURED;
			this->armour = 0;
			this->model->LoadMeshMatrix(0xB);
			TransformVertex(&forward.x, NULL);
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

// Address: 0x000D5150
// Status: matching
// CArmed::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018AFB0
// Status: matching
// Symbol: _$E1
// Address: 0x00257CF0
SquadEnemyState g_armedStateTable[30] = {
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

// Address: 0x0018B1A0
// Status: matching
// Symbol: _$E3
// Address: 0x00257DE0
SquadEnemyState g_armedAnimationStateTable[30] = {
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

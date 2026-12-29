/* JSRF Decompilation: JSRF/Actor/CKeikan.cpp
Object 0x000E1B00-0x000E206D: the mission object CKeikan (vtable
0x001CE840, 0x3CC bytes), one of a squad that the factory 0x000E1E40 makes for
a mission object, the sound callback that the factory stores in its owner, and
the factory. It is the sibling of CArmed (CArmed) with other
parameters and no override of a slot but the destructor.
*/

#include "CKeikan.hpp"
#include "../Files/Files.hpp"

// The mark of the tag (an absolute pointer to it is in the tag) and the tag
// that the squad registers
// Address: 0x00217E38
static TagMarkSource g_keikanTagMark = {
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
	{ 0.0f, 24.067516f, 0.0f },
	{ 0.0f, 14.110692f, 0.0f }
};

// Address: 0x00217EE0
static TagData g_keikanTag = {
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
	{ 0.0f, 24.067516f, 0.0f },
	{ { &g_keikanTagMark }, 1 },
	(eTAGTYPE)0, 0, { 0 }, { 0 }, { 0 }
};

// Address: 0x00217F98
static RouteWalkerParams g_keikanWalkParams = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 4.0f,
	7.0f, 100.0f, 300.0f, 600.0f, 0.05f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0x12C
};

// Address: 0x00217FF4
static MissionStateParams g_keikanStateParams = { 0xF0, 0xB4, 0x258, 200.0f, NULL };

// The places of the members of a squad of 1 to 5 (one more than the members)
// Address: 0x00218008
static D3DVECTOR g_keikanFormation1[2] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00218020
static D3DVECTOR g_keikanFormation2[3] = {
	{ -10.0f, 0.0f, -10.0f },
	{ 10.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00218044
static D3DVECTOR g_keikanFormation3[4] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 15.0f, 0.0f, 8.0f },
	{ -15.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00218074
static D3DVECTOR g_keikanFormation4[5] = {
	{ 8.0f, 0.0f, -10.0f },
	{ -23.0f, 0.0f, -4.0f },
	{ 23.0f, 0.0f, 2.0f },
	{ -8.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x002180B0
static D3DVECTOR g_keikanFormation5[6] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 25.0f, 0.0f, -3.0f },
	{ -25.0f, 0.0f, -3.0f },
	{ 14.0f, 0.0f, 8.0f },
	{ -14.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x002180F8
static D3DVECTOR * g_keikanFormations[5] = { g_keikanFormation1, g_keikanFormation2, g_keikanFormation3, g_keikanFormation4, g_keikanFormation5 };

// Address: 0x0021810C
static int g_keikanTypeFlags = 0x2239;

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00218110
static ColliderSpherePart g_keikanColliderParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 0 },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 0 }
};
// Address: 0x00218158
static ColliderSphere g_keikanCollider = { g_keikanColliderParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

// Inline: folded into 0x000B3DE0 (slot 15, inherited; the vtable needs a copy)
inline void CSquadEnemy::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Slots 36 and 38: copies of slots 32 and 27 that the linker folded.
inline void CSquadEnemy::LandRight() {
	if (this->animationPhase == 2) {
		this->state = 0x11;
		this->counter = 0;
	}
}

inline void CSquadEnemy::LandLeft() {
	if (this->animationPhase == 2) {
		this->state = 0xC;
		this->counter = 0;
	}
}

// Address: 0x000E1B00
// Status: matching
// The sound for an event of the owner (the callback that MakeKeikan stores in
// it): the events 8, 16 and 17 pick one of a few at random.
int __cdecl PlayKeikanSound(int event, D3DVECTOR * soundPosition) {
	int sound = g_missionGeometry->GetSoundGroup(0);
	int id;
	switch (event) {
	case 0:
		sound = 0x22;
		id = 0;
		break;
	case 1:
		sound = 0x22;
		id = 1;
		break;
	case 2:
		sound = 0x22;
		id = 2;
		break;
	case 8:
		id = (int)(g_missionPlayer->random->get() * 3.0f);
		break;
	case 12:
		id = 0xE;
		break;
	case 16:
		id = 0x14 - (int)(g_missionPlayer->random->get() * -5.0f);
		break;
	case 17:
		id = 0x19 - (int)(g_missionPlayer->random->get() * -3.0f);
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(sound, id, soundPosition);
}

// State tables in the original data (not defined here).
extern SquadEnemyState g_keikanStateTable[];
extern SquadEnemyState g_keikanAnimationStateTable[];

// Address: 0x000E1C10
// Status: matching
CKeikan::CKeikan(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags)
	: CSquadEnemy(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KEIKAN, 0, 0);
	this->model = (EnemyModel *)file->models[0];
	this->file = (AnimationTable *)file->animations;
	this->animationPhase = 0;
	this->animation_state = this->lastAnimationState = 6;
	this->animation = this->file->entries[15];
	this->secondFrame = 0.0f;
	this->frame = 0.0f;
	this->overlayFrame = 0.0f;
	this->blendFrame = 0.0f;
	this->state = 0;
	this->flags |= 0x101;
	this->sphere = this->model->wholeMesh->sphere;
	this->typeFlags = g_keikanTypeFlags;
	this->states = g_keikanStateTable;
	this->animationStates = g_keikanAnimationStateTable;
	this->pose1 = NewAnimation(this->file->entries[0], 1);
	this->pose2 = NewAnimation(this->file->entries[0], 1);
	this->blendPose = NewAnimation(this->file->entries[0], 1);
	PoseTreeAtTime(this->model->meshes, this->pose1, 0, this->animation, 0.0f);
	this->bodyQuery.collider = g_collisionManager.createColliderSphere(&g_keikanCollider);
	this->colliderTemplate = &g_keikanCollider;
	this->sweepFrom.w = 4.0f;
	this->sweepTo.w = 4.0f;
	if (lpParent->flags & 0x4000) {
		this->tag = g_lpTagManager.AddTag(&g_keikanTag, -1, -1, TRUE, 0.1f, 1, this->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
	}
	this->point = g_pointRegistry.AddPoint(1, FALSE, -1, -1);
	if (this->point != -1) {
		g_pointRegistry.SetPointEnabled(this->point, FALSE);
	}
}

// Address: 0x000E1E20
// Status: matching
CKeikan::~CKeikan() {
}

// Address: 0x000E1E40
// Status: matching
// The node calls and copies go through the member and the plain prev pointer:
// member->Update (not through a converted node pointer, which loads the vtable
// after the pushes), prev = member directly after it (node in ebx), and the
// position read as prev->position each time (a named position pointer makes
// the origin copy alias-conservative and swaps ebx and edi).
void MakeKeikan(CMissionObject * owner) {
	CRouteWalker * walk = new CRouteWalker;
	CSquadAttack * state = new CSquadAttack;
	walk->params = &g_keikanWalkParams;
	walk->owner = owner;
	state->owner = owner;
	state->params = &g_keikanStateParams;
	g_keikanStateParams.hopFrames = &walk->params->hopFrames;
	owner->walker = walk;
	owner->attack = state;
	owner->formation = g_keikanFormations[owner->memberCount - 1];
	owner->firstMember = NULL;
	owner->callback = PlayKeikanSound;
	int * angles = &owner->angles.x;
	PushIdentityMatrix();
	TranslateCoord(&owner->position.x);
	RotateZ(angles[2]);
	RotateY(angles[1] + 0x8000);
	RotateX(angles[0]);
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < (UINT)owner->memberCount; i++) {
		CKeikan * member = new CKeikan(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)0);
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

// Address: 0x000E2050
// Status: matching
// CKeikan::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018B390
// Status: matching
// Symbol: _$E1
// Address: 0x00257FC0
SquadEnemyState g_keikanStateTable[] = {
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

// Address: 0x0018B580
// Status: matching
// Symbol: _$E3
// Address: 0x00257ED0
SquadEnemyState g_keikanAnimationStateTable[] = {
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

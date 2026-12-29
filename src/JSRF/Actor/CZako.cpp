/* JSRF Decompilation: JSRF/Actor/CZako.cpp
Object 0x000F46B0-0x000F4C7D: the mission object CZako (vtable
0x001CF0E0, 0x3CC bytes), one of a squad that the factory 0x000F4A50 makes for
a mission object, the sound callback that the factory stores in its owner, and
the factory. It is the sibling of CKeikan (CKeikan) with other
parameters and other sounds.
*/

#include "CZako.hpp"
#include "../Files/Files.hpp"

// The mark of the tag (an absolute pointer to it is in the tag) and the tag
// that the squad registers
// Address: 0x0021B2F0
static TagMarkSource g_zakoTagMark = {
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
	{ 0.0f, 24.055166f, 0.0f },
	{ 0.0f, 14.125756f, 0.0f }
};

// Address: 0x0021B398
static TagData g_zakoTag = {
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
	{ 0.0f, 24.055166f, 0.0f },
	{ { &g_zakoTagMark }, 1 },
	(eTAGTYPE)0, 0, { 0 }, { 0 }, { 0 }
};

// Address: 0x0021B450
static RouteWalkerParams g_zakoParams = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 3.0f,
	5.0f, 100.0f, 300.0f, 600.0f, 0.05f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0xB4
};

// Address: 0x0021B4AC
static MissionStateParams g_zakoStateParams = { 0xF0, 0xB4, 0x258, 200.0f, NULL };

// The places of the members of a squad of 1 to 5 (one more than the members)
// Address: 0x0021B4C0
static D3DVECTOR g_zakoFormation1[2] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x0021B4D8
static D3DVECTOR g_zakoFormation2[3] = {
	{ -10.0f, 0.0f, -10.0f },
	{ 10.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x0021B4FC
static D3DVECTOR g_zakoFormation3[4] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 15.0f, 0.0f, 8.0f },
	{ -15.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x0021B52C
static D3DVECTOR g_zakoFormation4[5] = {
	{ 8.0f, 0.0f, -10.0f },
	{ -23.0f, 0.0f, -4.0f },
	{ 23.0f, 0.0f, 2.0f },
	{ -8.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x0021B568
static D3DVECTOR g_zakoFormation5[6] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 25.0f, 0.0f, -3.0f },
	{ -25.0f, 0.0f, -3.0f },
	{ 14.0f, 0.0f, 8.0f },
	{ -14.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x0021B5B0
static D3DVECTOR * g_zakoFormations[5] = { g_zakoFormation1, g_zakoFormation2, g_zakoFormation3, g_zakoFormation4, g_zakoFormation5 };

// Address: 0x0021B5C4
static int g_zakoTypeFlags = 0x2239;

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x0021B5C8
static ColliderSpherePart g_zakoBodyParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 3 },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 3 }
};
// Address: 0x0021B610
static ColliderSphere g_zakoBody = { g_zakoBodyParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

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

// Address: 0x000F46B0
// Status: matching
// The sound for an event of the owner (the callback that MakeZako stores in
// it): the events 10 and 16 pick one of a few at random.
int __cdecl PlayZakoSound(int event, D3DVECTOR * position) {
	int group = g_missionGeometry->GetSoundGroup(3);
	int id;
	switch (event) {
	case 10:
		id = 6 - (int)(g_missionPlayer->random->get() * -2.0f);
		break;
	case 12:
		id = 0xC;
		break;
	case 16:
		id = 0x10 - (int)(g_missionPlayer->random->get() * -3.0f);
		break;
	case 17:
		id = 0x13;
		break;
	case 18:
		id = 0x19;
		break;
	case 0:
		group = 0x22;
	case 8:
		id = 0;
		break;
	case 1:
		group = 0x22;
		id = 1;
		break;
	case 2:
		group = 0x22;
		id = 2;
		break;
	default:
		return -1;
	}
	if (id == -1) {
		return -1;
	}
	return g_missionPlayer->RequestSound(group, id, position);
}

// State tables in the original data (not defined here).
extern SquadEnemyState g_zakoStateTable[30];
extern SquadEnemyState g_zakoAnimationStateTable[30];

// Address: 0x000F4820
// Status: matching
CZako::CZako(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags)
	: CSquadEnemy(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ZAKO, 0, 0);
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
	this->typeFlags = g_zakoTypeFlags;
	this->states = g_zakoStateTable;
	this->animationStates = g_zakoAnimationStateTable;
	this->pose1 = NewAnimation(this->file->entries[0], 1);
	this->pose2 = NewAnimation(this->file->entries[0], 1);
	this->blendPose = NewAnimation(this->file->entries[0], 1);
	PoseTreeAtTime(this->model->meshes, this->pose1, 0, this->animation, 0.0f);
	this->bodyQuery.collider = g_collisionManager.createColliderSphere(&g_zakoBody);
	this->colliderTemplate = &g_zakoBody;
	this->sweepFrom.w = 4.0f;
	this->sweepTo.w = 4.0f;
	if (lpParent->flags & 0x4000) {
		this->tag = g_lpTagManager.AddTag(&g_zakoTag, -1, -1, TRUE, 0.5f, 1, this->m_ActID, -1);
		g_lpTagManager.SetTagActive(this->tag, FALSE);
	}
	this->point = g_pointRegistry.AddPoint(1, FALSE, -1, -1);
	if (this->point != -1) {
		g_pointRegistry.SetPointEnabled(this->point, FALSE);
	}
}

// Address: 0x000F4A30
// Status: matching
CZako::~CZako() {
}

// Address: 0x000F4A50
// Status: matching
// Makes the squad of a mission object.
// The node calls and copies go through the member and the plain prev pointer:
// member->Update (not through a converted node pointer, which loads the vtable
// after the pushes), prev = member directly after it (node in ebx), and the
// position read as prev->position each time (a named position pointer makes
// the origin copy alias-conservative and swaps ebx and edi).
void MakeZako(CMissionObject * owner) {
	CRouteWalker * walk = new CRouteWalker;
	CSquadAttack * state = new CSquadAttack;
	walk->params = &g_zakoParams;
	walk->owner = owner;
	state->owner = owner;
	state->params = &g_zakoStateParams;
	g_zakoStateParams.hopFrames = &walk->params->hopFrames;
	owner->walker = walk;
	owner->attack = state;
	owner->formation = g_zakoFormations[owner->memberCount - 1];
	owner->firstMember = NULL;
	owner->callback = PlayZakoSound;
	int * angles = &owner->angles.x;
	PushIdentityMatrix();
	TranslateCoord(&owner->position.x);
	RotateZ(angles[2]);
	RotateY(angles[1] + 0x8000);
	RotateX(angles[0]);
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < (UINT)owner->memberCount; i++) {
		CZako * member = new CZako(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)0);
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

// Address: 0x000F4C60
// Status: matching
// CZako::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018C1D0
// Status: matching
// Symbol: _$E1
// Address: 0x00258598
SquadEnemyState g_zakoStateTable[30] = {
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

// Address: 0x0018C3C0
// Status: matching
// Symbol: _$E3
// Address: 0x00258688
SquadEnemyState g_zakoAnimationStateTable[30] = {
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

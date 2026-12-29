/* JSRF Decompilation: JSRF/Actor/CKeikan2.cpp
Object 0x000E3090-0x000E34EF: the mission object CKeikan2 (vtable
0x001CEBA0, 0x3CC bytes), one of a squad that the factory 0x000E32C0 makes for
a mission object, the sound callback that the factory stores in its owner, and
the factory. Like CKeikan (CKeikan) it overrides no slot but the
destructor.
*/

#include "CKeikan2.hpp"
#include "../Files/Files.hpp"

// Address: 0x00218700
static RouteWalkerParams g_keikan2WalkParams = {
	0x12C, 0.9259259f, 1.1574074f, 0.1388889f, 0.023148147f, 0.015277779f, 40.0f, 20.0f, 20.0f, 10.0f, 4.0f,
	7.0f, 100.0f, 300.0f, 600.0f, 0.05f, 1.3888888f, 80.0f, 0x30, 0x1555, 0x38E, 0, 0xB4
};

// Address: 0x0021875C
static MissionStateParams g_keikan2StateParams = { 0xF0, 0xB4, 0x258, 200.0f, NULL };

// The places of the members of a squad of 1 to 5 (one more than the members)
// Address: 0x00218770
static D3DVECTOR g_keikan2Formation1[2] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x00218788
static D3DVECTOR g_keikan2Formation2[3] = {
	{ -10.0f, 0.0f, -10.0f },
	{ 10.0f, 0.0f, -10.0f },
	{ 0.0f, 0.0f, 15.0f }
};
// Address: 0x002187AC
static D3DVECTOR g_keikan2Formation3[4] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 15.0f, 0.0f, 8.0f },
	{ -15.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x002187DC
static D3DVECTOR g_keikan2Formation4[5] = {
	{ 8.0f, 0.0f, -10.0f },
	{ -23.0f, 0.0f, -4.0f },
	{ 23.0f, 0.0f, 2.0f },
	{ -8.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00218818
static D3DVECTOR g_keikan2Formation5[6] = {
	{ 0.0f, 0.0f, -10.0f },
	{ 25.0f, 0.0f, -3.0f },
	{ -25.0f, 0.0f, -3.0f },
	{ 14.0f, 0.0f, 8.0f },
	{ -14.0f, 0.0f, 8.0f },
	{ 0.0f, 0.0f, 33.0f }
};
// Address: 0x00218860
static D3DVECTOR * g_keikan2Formations[5] = { g_keikan2Formation1, g_keikan2Formation2, g_keikan2Formation3, g_keikan2Formation4, g_keikan2Formation5 };

// Address: 0x00218874
static int g_keikan2TypeFlags = 0x2239;

// The sphere of the collider: two parts of radius 4 and a bound of 9
// Address: 0x00218878
static ColliderSpherePart g_keikan2ColliderParts[2] = {
	{ { 0.0f, 14.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 0x1C },
	{ { 0.0f, 4.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 0.0f }, 1, 0x1C }
};
// Address: 0x002188C0
static ColliderSphere g_keikan2Collider = { g_keikan2ColliderParts, 2, { 0.0f, 9.0f, 0.0f, 9.0f } };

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

// Address: 0x000E3090
// Status: matching
// The sound for an event of the owner (the callback that MakeKeikan2 stores in
// it): the events 0 to 2 are three sounds of one kind.
int __cdecl PlayKeikan2Sound(int event, D3DVECTOR * soundPosition) {
	g_missionGeometry->GetSoundGroup(0x1C);
	int id = -1;
	switch (event) {
	case 0:
		id = 0;
		break;
	case 1:
		id = 1;
		break;
	case 2:
		id = 2;
		break;
	}
	if (id != -1) {
		return g_missionPlayer->RequestSound(0x22, id, soundPosition);
	}
	return -1;
}

// State tables in the original data (not defined here).
extern SquadEnemyState g_keikan2AnimationStateTable[30];
extern SquadEnemyState g_keikan2StateTable[30];

// Address: 0x000E30E0
// Status: matching
CKeikan2::CKeikan2(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags)
	: CSquadEnemy(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_KEIKAN, 0, 0);
	this->model = (EnemyModel *)file->models[1];
	this->file = (AnimationTable *)file->animations;
	this->animationPhase = 0;
	this->animation_state = this->lastAnimationState = 6;
	this->animation = this->file->entries[15];
	this->secondFrame = 0.0f;
	this->frame = 0.0f;
	this->overlayFrame = 0.0f;
	this->blendFrame = 0.0f;
	this->state = 0;
	this->flags |= 0x1101;
	this->sphere = this->model->wholeMesh->sphere;
	this->typeFlags = g_keikan2TypeFlags;
	this->states = g_keikan2StateTable;
	this->animationStates = g_keikan2AnimationStateTable;
	this->pose1 = NewAnimation(this->file->entries[0], 1);
	this->pose2 = NewAnimation(this->file->entries[0], 1);
	this->blendPose = NewAnimation(this->file->entries[0], 1);
	PoseTreeAtTime(this->model->meshes, this->pose1, 0, this->animation, 0.0f);
	this->bodyQuery.collider = g_collisionManager.createColliderSphere(&g_keikan2Collider);
	this->colliderTemplate = &g_keikan2Collider;
	this->sweepFrom.w = 4.0f;
	this->sweepTo.w = 4.0f;
	this->point = g_pointRegistry.AddPoint(1, FALSE, -1, -1);
}

// Address: 0x000E32A0
// Status: matching
CKeikan2::~CKeikan2() {
}

// Address: 0x000E32C0
// Status: matching
// The node calls and copies go through the member and the plain prev pointer:
// member->Update (not through a converted node pointer, which loads the vtable
// after the pushes), prev = member directly after it (node in ebx), and the
// position read as prev->position each time (a named position pointer makes
// the origin copy alias-conservative and swaps ebx and edi).
void MakeKeikan2(CMissionObject * owner) {
	CRouteWalker * walk = new CRouteWalker;
	CSquadAttack * state = new CSquadAttack;
	walk->params = &g_keikan2WalkParams;
	walk->owner = owner;
	state->owner = owner;
	state->params = &g_keikan2StateParams;
	g_keikan2StateParams.hopFrames = &walk->params->hopFrames;
	owner->walker = walk;
	owner->attack = state;
	owner->formation = g_keikan2Formations[owner->memberCount - 1];
	owner->firstMember = NULL;
	owner->callback = PlayKeikan2Sound;
	int * angles = &owner->angles.x;
	PushIdentityMatrix();
	TranslateCoord(&owner->position.x);
	RotateZ(angles[2]);
	RotateY(angles[1] + 0x8000);
	RotateX(angles[0]);
	CMissionMember * prev = NULL;
	for (UINT i = 0; i < (UINT)owner->memberCount; i++) {
		CKeikan2 * member = new CKeikan2(owner, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), (eACTFLAG)0);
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

// Address: 0x000E34D0
// Status: matching
// CKeikan2::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0018BB50
// Status: matching
// Symbol: _$E1
// Address: 0x00258380
SquadEnemyState g_keikan2StateTable[30] = {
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

// Address: 0x0018BD40
// Status: matching
// Symbol: _$E3
// Address: 0x00258290
SquadEnemyState g_keikan2AnimationStateTable[30] = {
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

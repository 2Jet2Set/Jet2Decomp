/* JSRF Decompilation: JSRF/Actor/Missile.cpp
CMissile, a missile that flies straight and then homes on the player.
*/

#include "Missile.hpp"
#include "../Files/Files.hpp"

// Address: 0x00218E04
static ColliderSpherePart g_missileSphereParts[1] = {
	{ { { 0.0f, 0.0f, -9.0f }, 3.0f }, { 0.0f, 0.0f, 0.0f }, eCOLLIDERTYPE_ENEMY, eENEMY_EFFECT }
};
// Address: 0x00218E28
static ColliderSphere g_missileSphere = { g_missileSphereParts, 1, { { 0.0f, 0.0f, -9.0f }, 3.0f } };

// Where the trail leaves the missile
// Address: 0x00218E40
static D3DVECTOR g_missileTip = { 0.0f, 0.0f, 24.0f };

// By STATE_*
// Address: 0x00218E4C
MissileState g_missileStates[6] = {
	&CMissile::Start, &CMissile::FlyStraight, &CMissile::HomeIn,
	&CMissile::Burst, &CMissile::FadeTrail, &CMissile::Nop0Arg
};

// The way that the models of the trail point
// Address: 0x00218E64
static D3DVECTOR g_trailAxis = { 0.0f, 0.0f, 1.0f };

// Address: 0x000E69E0
// Status: matching
CMissile::CMissile(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction, int objectId)
	: CActBase(lpParent, ActID, Flags) {
	this->segmentEnd = *position;
	this->segmentStart = *position;
	this->movedPlace = *position;
	this->place = *position;
	this->direction = *direction;
	this->speed = 0.0f;
	g_missionGeometry->TurnTowards(this->angles, direction, 0x8000);
	memcpy(this->segmentAngles, this->angles, sizeof(this->angles));
	this->state = STATE_START;
	this->contactFlags = 0;
	this->counter = 0;
	this->trailIndex = 0;
	this->wobble = 0;
	this->wobbleAngle = 0;
	this->wobbleRoll = (int)(g_fRng.get() * 65536.0f);
	this->objectId = objectId;
	this->fade = 1.0f;
	PushIdentityMatrix();
	TranslateCoord(&this->place.x);
	RotateY(this->angles[1] + 0x8000);
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	D3DVECTOR place;
	TransformVertex(&place.x, &g_missileTip.x);
	PopMatrix();
	D3DVECTOR * trail = this->trail;
	for (int i = 0; i < 95; i++) {
		trail[i] = place;
	}
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_HARRIER, 0, 0);
	this->bodyModel = file->models[2];
	this->headModel = file->models[4];
	this->segmentModel = file->models[5];
	this->endModel = file->models[6];
	memset(&this->query, 0, sizeof(this->query));
	this->query.mask = eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_WALL | eSURFACE_STEP | eSURFACE_SLIDE | eSURFACE_WALLRIDE;
	this->body.collider = g_collisionManager.createColliderSphere(&g_missileSphere);
	this->body.results = NULL;
	this->body.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->body.mask2 = 1 << eCOLLIDERTYPE_PLAYER;
	this->handle = -1;
}

// Address: 0x000E7450
// Status: matching
// CMissile::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000E7470
// Status: matching
void CMissile::Exec0Default() {
	(this->*g_missileStates[this->state])();
	if (!(this->contactFlags & CONTACT_TOUCHED)) {
		PushIdentityMatrix();
		TranslateCoord(&this->segmentEnd.x);
		RotateY(this->segmentAngles[1] + 0x8000);
		RotateX(this->segmentAngles[0]);
		RotateZ(this->segmentAngles[2]);
		this->QueueMoveQueries();
		if (IsSoundPlaying(this->handle)) {
			g_missionPlayer->MoveRequest(this->handle, &this->segmentEnd);
		} else {
			// a defect: the handle isn't kept, so another copy of the sound starts in each frame
			g_missionPlayer->RequestSound(0x2A, 3, &this->segmentEnd);
		}
		TransformVertex(&this->trail[this->trailIndex].x, &g_missileTip.x);
		if ((UINT)++this->trailIndex >= 0x5F) {
			this->trailIndex = 0;
		}
		PopMatrix();
	}
}

// Address: 0x000E7540
// Status: matching
void CMissile::Exec1Default() {
	if (!(this->contactFlags & CONTACT_TOUCHED)) {
		this->StopAtContact();
	}
}

// Address: 0x000E7550
// Status: matching
void CMissile::DrawListDefault(unsigned phase) {
	D3DVECTOR place;
	switch (phase) {
	case eDRAWPHASE_SORTED2:
		this->headModel->alphaOverride = this->fade;
		this->segmentModel->alphaOverride = this->fade;
		this->endModel->alphaOverride = this->fade;
		this->DrawTrail();
		break;
	case eDRAWPHASE_DEPTH2:
		TranslateCoord(&this->segmentEnd.x);
		TransformVertex(&place.x, NULL);
		this->m_fZ = place.z;
		break;
	case eDRAWPHASE_OPAQUE1:
		if (!(this->contactFlags & CONTACT_TOUCHED)) {
			TranslateCoord(&this->segmentEnd.x);
			RotateY(this->segmentAngles[1] + 0x8000);
			RotateX(this->segmentAngles[0]);
			RotateZ(this->segmentAngles[2]);
			this->bodyModel->Draw(0, 0);
		}
		break;
	}
}

// Address: 0x000E7620
// Status: matching
void CMissile::HomeIn() {
	if (this->speed < 1.6203704f) {
		this->speed += 0.027777778f;
		if (this->speed > 1.6203704f) {
			this->speed = 1.6203704f;
		}
	}
	this->MoveTowardPlayer();
}

// Address: 0x000E6C30
// Status: matching
CMissile::~CMissile() {
	StopSound(this->handle);
	if (this->body.collider != NULL) {
		g_collisionManager.freeCollider(this->body.collider);
	}
}

// Address: 0x000E6CA0
// Status: matching
void CMissile::Start() {
	this->counter = 0;
	this->state = STATE_FLY_STRAIGHT;
}

// Address: 0x000E6CC0
// Status: matching
void CMissile::FlyStraight() {
	if (this->speed < 1.6203704f) {
		this->speed += 0.027777778f;
		if (this->speed > 1.6203704f) {
			this->speed = 1.6203704f;
		}
	}
	vAddProd(&this->movedPlace, &this->direction, this->speed);
	this->segmentEnd.x = this->movedPlace.x;
	this->segmentEnd.y = this->movedPlace.y;
	this->segmentEnd.z = this->movedPlace.z;
	if (++this->counter > 0x3C) {
		this->counter = 0;
		this->state = STATE_HOME_IN;
	}
}

// Address: 0x000E6D50
// Status: matching
void CMissile::Burst() {
	MakeExplosion(NULL, &this->place, eEXPLOSION_SMALL);
	this->state = STATE_FADE_TRAIL;
	g_missionPlayer->RequestSound(0x2A, 4, &this->segmentEnd);
	this->counter = 0;
}

inline void CMissile::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000E6D90
// Status: matching
void CMissile::FadeTrail() {
	this->fade -= 0.016949153f;
	if (this->fade < 0.0f) {
		this->fade = 0.0f;
	}
	this->counter++;
	if (this->counter > 0x3C) {
		this->state = STATE_DONE;
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
	}
}

// Address: 0x000E6DF0
// Status: matching
void CMissile::QueueMoveQueries() {
	D3DVECTOR segment[2];
	segment[0] = this->segmentStart;
	segment[1] = this->segmentEnd;
	g_collisionManager.PointsBounds(&this->query.bounds, segment, 2);
	g_collisionManager.addQuery(&this->query, this->objectId);
	g_collisionManager.TransformSphereCollider(this->body.collider, &g_missileSphere);
	g_collisionManager.addColliderSphereQuery(&this->body);
}

// Address: 0x000E6E80
// Status: matching
void CMissile::StopAtContact() {
	SegmentHits probe;
	void * hit;
	if (this->body.results == NULL) {
		if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
			if (g_collisionManager.TraceSegment(&this->query.results, &this->segmentStart, &this->segmentEnd, &probe, eSURFACEMASK_ALL, -1)) {
				if (g_collisionManager.NearestContact(&probe, &hit) == 0) {
					this->movedPlace = ((SegmentStageHit *)hit)->point;
				} else {
					this->movedPlace = ((SegmentObjectHit *)hit)->point;
				}
				DWORD flags = this->contactFlags | CONTACT_TOUCHED;
				this->state = STATE_BURST;
				this->contactFlags = flags;
			}
		}
	} else {
		DWORD flags = this->contactFlags | CONTACT_TOUCHED;
		this->state = STATE_BURST;
		this->contactFlags = flags;
	}
	this->place = this->movedPlace;
	this->segmentStart = this->segmentEnd;
}

// Address: 0x000E6F70
// Status: matching
// The head, the meshes of segmentModel from point to point, five times over, and the end
void CMissile::DrawTrail() {
	int newest = this->trailIndex - 1;
	if (newest < 0) {
		newest = 0x5E;
	}
	int older = newest - 1;
	if (older < 0) {
		older = 0x5E;
	}
	CModel * model = this->segmentModel;
	UINT drawn = 0;
	MGLROTATE rotation;
	D3DVECTOR direction;
	rotation.angle = 0;
	rotation.axis[0] = 0.0f;
	rotation.axis[1] = 1.0f;
	rotation.axis[2] = 0.0f;
	vDiff(&direction, &this->trail[older], &this->trail[newest]);
	vNormalized(&direction, &direction);
	float cosine = vDot(&direction, &g_trailAxis);
	if (FAbs(cosine) < 0.999f) {
		vVecProd((D3DVECTOR *)rotation.axis, &g_trailAxis, &direction);
		vNormalized((D3DVECTOR *)rotation.axis, (D3DVECTOR *)rotation.axis);
		rotation.angle = ACos(cosine);
	} else if (cosine < 0.0f) {
		rotation.angle = 0x8000;
	}
	PushMatrix();
	TranslateCoord(&this->trail[newest].x);
	Rotate(&rotation);
	StoreMatrix(model->matrices[19].m);
	this->headModel->Draw(0, 0);
	PopMatrix();
	do {
		PushMatrix();
		model->LoadMeshMatrix(0x13);
		StoreMatrix(model->matrices[0].m);
		PopMatrix();
		for (UINT mesh = 1; mesh < 20; mesh++) {
			BOOL turn = TRUE;
			if (drawn < 0x5E) {
				vDiff(&direction, &this->trail[older], &this->trail[newest]);
				// a defect: a length is never negative, so two points in the same place count as well
				turn = vNormalizedEx(&direction, &direction) >= 0.0f;
			}
			if (turn) {
				cosine = vDot(&direction, &g_trailAxis);
				if (FAbs(cosine) < 0.999f) {
					vVecProd((D3DVECTOR *)rotation.axis, &g_trailAxis, &direction);
					vNormalized((D3DVECTOR *)rotation.axis, (D3DVECTOR *)rotation.axis);
					rotation.angle = ACos(cosine);
				} else if (cosine < 0.0f) {
					rotation.axis[0] = rotation.axis[2] = 0.0f;
					rotation.axis[1] = 1.0f;
					rotation.angle = 0x8000;
				} else {
					rotation.axis[0] = rotation.axis[2] = 0.0f;
					rotation.axis[1] = 1.0f;
					rotation.angle = 0;
				}
			}
			PushMatrix();
			TranslateCoord(&this->trail[newest].x);
			Rotate(&rotation);
			TranslateNegativeCoord(&model->meshes[mesh].placement.position.x);
			StoreMatrix(model->matrices[mesh].m);
			PopMatrix();
			drawn++;
			if (--newest < 0) {
				newest = 0x5E;
			}
			if (--older < 0) {
				older = 0x5E;
			}
		}
		model->SetShaderConstants();
		model->DrawAt(model);
	} while (drawn < 0x5F);
	PushMatrix();
	model->LoadMeshMatrix(0x13);
	this->endModel->Draw(0, 0);
	PopMatrix();
}

// Address: 0x000E7260
// Status: matching
// Flies at the player in swings of up to 20, each to another side of its way.
void CMissile::MoveTowardPlayer() {
	D3DVECTOR toPlayer;
	D3DVECTOR vector;
	vDiff(&toPlayer, &g_missionPlayer->playerPosition, &this->place);
	g_missionGeometry->TurnTowards(this->angles, &toPlayer, 0x111);
	g_missionGeometry->DirectionFromAngles(this->angles, &this->direction.x);
	vAddProd(&this->movedPlace, &this->direction, this->speed);
	vector.x = 0.0f;
	vector.y = 1.0f;
	vector.z = 0.0f;
	PushIdentityMatrix();
	RotateY(this->angles[1] + 0x8000);
	RotateX(this->angles[0]);
	RotateZ(this->wobbleRoll);
	TransformNormal(&vector.x, &vector.x);
	PopMatrix();
	vProd(&vector, &vector, this->wobble);
	vSum(&this->segmentEnd, &this->movedPlace, &vector);
	this->wobbleAngle += 0x36;
	if (this->wobbleAngle >= 0x8000) {
		this->wobbleAngle = 0;
		this->wobbleRoll += 0x6000 - (int)(g_fRng.get() * -16384.0f);
		this->wobbleRoll &= 0xFFFF;
	}
	this->wobble = Sin(this->wobbleAngle) * 20.0f;
	vDiff(&vector, &this->segmentEnd, &this->segmentStart);
	g_missionGeometry->TurnTowards(this->segmentAngles, &vector, 0x8000);
}

inline void CMissile::Nop0Arg() {
}

// Address: 0x000E73D0
// Status: matching
void __cdecl SpawnMissile(D3DVECTOR * position, D3DVECTOR * direction, int id) {
	CActBase * parent = g_lpActMan->GetAction(eACTID_MISSION);
	new CMissile(parent, eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_OPAQUE1 | eACTFLAG_SORTED2), position, direction, id);
}

inline void CMissile::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

/* JSRF Decompilation: JSRF/Graffiti/RoboBomb.cpp
CRoboBomb, one of the ten bombs that CPlacedRobo launches.
*/

#include <string.h>
#include "RoboBomb.hpp"
#include "../Files/Files.hpp"

// Address: 0x00219308
// The speed of the bombs of a launch, by column + row * 3
static float g_bombSpeeds[12] = {
	2.08333325f, 4.39814806f, 4.16666651f, 2.31481481f, 4.62962961f, 4.62962961f,
	2.08333325f, 4.39814806f, 4.39814806f, 1.85185182f, 4.39814806f, 4.62962961f
};

// Address: 0x00219338
// The direction of a bomb before it is turned
static D3DVECTOR g_bombStartDirection = { 0.0f, 0.0f, 1.0f };

// Address: 0x00219344
// How far each of the ten bombs is turned up
static int g_bombRises[10] = { -DEG(45), -DEG(32), -DEG(55), -DEG(70), -DEG(40), -DEG(60), -DEG(20), -DEG(30), -DEG(58), -DEG(65) };

// Address: 0x0021936C
// The turn of the whole fan, by column + row * 3
static int g_bombFanTurns[12] = { DEG(90), -DEG(170), -DEG(10), DEG(180), -DEG(80), DEG(80), -DEG(90), DEG(10), DEG(170), 0, DEG(100), -DEG(100) };

// Address: 0x000EB290
// Status: matching
CRoboBomb::CRoboBomb(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction)
	: CActBase(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0);
	this->model = file->models[3];
	this->target = *position;
	this->position = *position;
	this->direction = *direction;
	this->fall = direction->y * 2.7777777f;
	this->state = STATE_FLIES;
	this->counter = 0;
	this->timer = 0;
	memset(this->angles, 0, sizeof(this->angles));
	memset(&this->query, 0, sizeof(this->query));
	this->radius = 4.0f;
	this->query.mask = eSURFACEMASK_ENEMYFLOORS | eSURFACEMASK_ENEMYWALLS;
}

// Address: 0x000EB390
// Status: matching
void CRoboBomb::DrawListDefault(unsigned phase) {
	TranslateCoord(&this->position);
	RotateCoord(this->angles, 0);
	this->model->Draw(0, 0);
}

// Address: 0x000EB3C0
// Status: matching
// Queues the query for what the bomb touches.
void CRoboBomb::PutQueryBox() {
	PushMatrix();
	TranslateCoord(&this->target);
	D3DVECTOR top;
	top.x = 0.0f;
	top.y = this->radius;
	top.z = 0.0f;
	TransformVertex(&this->corner, &top);
	g_collisionManager.makeAABB(&this->query.bounds, &this->corner, 1, this->radius);
	g_collisionManager.addQuery(&this->query, -1);
	PopMatrix();
}

// Address: 0x000EB440
// Status: matching
// Stops the bomb at the nearest contact with the stage and moves it out of it.
void CRoboBomb::MoveOutOfContact() {
	if (this->query.results.stageResultCnt > 0 || this->query.results.objectResultCnt > 0) {
		SegmentHits hits;
		if (g_collisionManager.TraceSphere(&this->query.results, &this->corner, this->radius, &hits, eSURFACEMASK_ALL, -1)) {
			float nearest = 1000.0f;
			SegmentStageHit * best = NULL;
			int kind = 0;
			// a defect: the contacts with objects are not looked at, so kind is never 2
			SegmentStageHit * hit = hits.stage;
			for (UINT n = hits.stageCnt; n > 0; n--, hit++) {
				if (hit->distance < nearest) {
					best = hit;
					nearest = hit->distance;
					kind = 1;
				}
			}
			if (kind == 1) {
				vAdd(&this->target, &best->offset);
				this->state = STATE_LIES;
			} else if (kind == 2) {
				vAdd(&this->target, &((SegmentObjectHit *)best)->offset);
				this->state = STATE_LIES;
			}
			g_missionPlayer->RequestSound(eSFXFILE_E_ROBO, 5, &this->target);
		}
	}
	this->position = this->target;
}

// Address: 0x000EB540
// Status: matching
// Throws ten bombs in a fan. The column and the row pick its turn and its speed.
void __cdecl SpawnRoboBombs(D3DVECTOR * position, int column, int row) {
	CRoboBomb * piece;
	CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
	int angle = -DEG(30);
	for (UINT i = 0; i < 10; i++) {
		D3DVECTOR direction;
		PushIdentityMatrix();
		RotateY(g_bombFanTurns[column + row * 3]);
		RotateY(angle);
		RotateX(g_bombRises[i]);
		TransformNormal(&direction, &g_bombStartDirection);
		PopMatrix();
		piece = new CRoboBomb(mission, eACTID_NOTINDEXED, eACTFLAG_OPAQUE1, position, &direction);
		piece->speed = g_bombSpeeds[column + row * 3];
		angle += DEG(6);
	}
}

// Address: 0x000EB630
// Status: matching
// The bomb flies and falls, for 600 frames at most, lies for three seconds and explodes.
// The frames are tested with <: the other way round the function compiles differently.
void CRoboBomb::Exec0Default() {
	switch (this->state) {
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	case STATE_LIES:
		if (++this->counter > 0xB4) {
			MakeExplosion(NULL, &this->position, eEXPLOSION_SMALL);
			g_missionPlayer->RequestSound(eSFXFILE_E_ROBO, 6, &this->position);
			this->state = STATE_ENDS;
		}
		break;
	case STATE_FLIES:
		if (++this->timer < 0x258) {
			this->direction.y = 0.0f;
			vMultNorm(&this->direction, &this->direction, this->speed);
			this->direction.y = this->fall;
			vSum(&this->target, &this->position, &this->direction);
			if (this->fall > -2.3148148f) {
				this->fall -= 0.055555556f;
			}
			if (this->speed > 0.9259259f) {
				this->speed *= 0.98f;
			}
			this->PutQueryBox();
			this->angles[0] += 0x258;
			this->angles[1] += 0x4B0;
			this->angles[2] += 0x708;
		} else {
			this->state = STATE_ENDS;
		}
		break;
	}
}

// Address: 0x000EB740
// Status: matching
void CRoboBomb::Exec1Default() {
	if (this->state == STATE_FLIES) {
		this->MoveOutOfContact();
	}
}

inline void CRoboBomb::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CRoboBomb::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

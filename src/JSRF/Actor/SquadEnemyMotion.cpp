/* JSRF Decompilation: JSRF/Actor/SquadEnemyMotion.cpp
Object 0x000C7240-0x000CBCCF (this file holds the first part, up to
0x000C941F): the class CSquadEnemy (vtable 0x001CE1C8, 77 slots), an enemy
of the mission that keeps its place in a formation, dives at the player and clings to them. It derives
from CActBase and from CMissionMember (vtable 0x001CE1B8) at
offset 0x44; its second vtable 0x001CE1C0 (slots 0x000C6090, 0x000C9EB0) is the member's, stored over 0x001CE1B8 by the constructor.

Slots 17 (0x000D47F0), 27 and 38 (0x000C7CD0), 32 and 36 (0x000C7DB0) are
inline functions: the linker folded copies into one body. Slot 15 is folded
into 0x000B3DE0 like the other classes. The class has no scalar deleting
destructor of its own in this file: 0x000C87B0 is the compiler's.
*/

#include <string.h>
#include "CSquadEnemy.hpp"
#include "CRouteWalker.hpp"
#include "../Core/KeyframeAnimation.hpp"

// Address: 0x002162F8
// The animation that PlayTagged switches to, by the index of the current one in the file
static int g_squadEnemyTaggedAnimations[0x28] = { 0, 1, 32, 32, 32, 32, 32, 32, 32, 32, 0, 0, 1, 1, 32, 32, 32, 32, 32, 32, 1, 1, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 32, 1, 1, 1, 1, 32, 32, 32 };

// Address: 0x000C9420
// Status: matching
// Queues the queries of the frame. The body sphere goes in unless the member lies still; one that is thrown
// can knock others over with it. A member that dives or lies has a query at
// each of its three feet; any other that moves has one for the floor, one at its middle and one along its step.
void CSquadEnemy::UpdateCollisionQueries() {
	UINT flags = this->flags;
	if (flags & eMEMBERFLAG_HIDDEN) {
		this->bodyQuery.results = NULL;
	}
	if (flags & (eMEMBERFLAG_CLINGS | eMEMBERFLAG_HIDDEN)) {
		this->queries[0].results.objectResultCnt = 0;
		this->queries[0].results.stageResultCnt = 0;
		this->queries[1].results.objectResultCnt = 0;
		this->queries[1].results.stageResultCnt = 0;
		this->queries[2].results.objectResultCnt = 0;
		this->queries[2].results.stageResultCnt = 0;
	} else {
		if ((flags & (eMEMBERFLAG_DIVES | eMEMBERFLAG_THROWN)) && !(flags & eMEMBERFLAG_GETSUP) && this->state != STATE_AIRBORNE) {
			if (this->speed != 0.0f) {
				g_collisionManager.TransformSphereCollider(this->bodyQuery.collider, this->colliderTemplate);
				if (this->flags & eMEMBERFLAG_THROWN) {
					this->bodyQuery.mask1 = 1 << eCOLLIDERTYPE_KNOCKEDENEMY;
					this->bodyQuery.collider->parts[0].type = eCOLLIDERTYPE_KNOCKEDENEMY;
					this->bodyQuery.collider->parts[1].type = eCOLLIDERTYPE_KNOCKEDENEMY;
				} else {
					this->bodyQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
					this->bodyQuery.collider->parts[0].type = eCOLLIDERTYPE_ENEMY;
					this->bodyQuery.collider->parts[1].type = eCOLLIDERTYPE_ENEMY;
				}
				g_collisionManager.addColliderSphereQuery(&this->bodyQuery);
			} else {
				this->bodyQuery.results = NULL;
			}
		} else {
			g_collisionManager.TransformSphereCollider(this->bodyQuery.collider, this->colliderTemplate);
			this->bodyQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
			this->bodyQuery.collider->parts[0].type = eCOLLIDERTYPE_ENEMY;
			this->bodyQuery.collider->parts[1].type = eCOLLIDERTYPE_ENEMY;
			g_collisionManager.addColliderSphereQuery(&this->bodyQuery);
		}
		if (this->flags & eMEMBERFLAG_DIVES) {
			D3DVECTOR points[2];
			D3DVECTOR * source = &this->feet[0];
			points[1] = *source;
			points[0] = *source;
			points[0].y += 3.0f;
			g_collisionManager.PointsBounds(&this->queries[3].bounds, points, 2);
			g_collisionManager.addQuery(&this->queries[3], this->m_ActID);
			source = &this->feet[1];
			points[1] = *source;
			points[0] = *source;
			points[0].y += 3.0f;
			g_collisionManager.PointsBounds(&this->queries[4].bounds, points, 2);
			g_collisionManager.addQuery(&this->queries[4], this->m_ActID);
			source = &this->feet[2];
			points[1] = *source;
			points[0] = *source;
			points[0].y += 3.0f;
			g_collisionManager.PointsBounds(&this->queries[5].bounds, points, 2);
			g_collisionManager.addQuery(&this->queries[5], this->m_ActID);
			PushMatrix();
			this->model->LoadMeshMatrix(0xB);
			TransformVertex(&this->sweepFrom.x, NULL);
			PopMatrix();
			g_collisionManager.makeAABB(&this->queries[1].bounds, (D3DVECTOR *)&this->sweepFrom, 1, this->sweepFrom.w);
			g_collisionManager.addQuery(&this->queries[1], this->m_ActID);
			return;
		}
		if ((this->flags & eMEMBERFLAG_INAIR) || this->speed != 0.0f || this->fall != 0.0f) {
			D3DVECTOR points[2];
			D3DVECTOR * position = &this->position;
			D3DVECTOR * draw = &this->nextPosition;
			points[0] = *position;
			points[0].y += 3.0f;
			points[1] = *draw;
			points[1].y -= 1.0f;
			g_collisionManager.PointsBounds(&this->queries[0].bounds, points, 2);
			g_collisionManager.addQuery(&this->queries[0], -1);
			PushMatrix();
			this->model->LoadMeshMatrix(8);
			TransformVertex(&this->sweepFrom.x, NULL);
			PopMatrix();
			g_collisionManager.makeAABB(&this->queries[1].bounds, (D3DVECTOR *)&this->sweepFrom, 1, this->sweepFrom.w);
			g_collisionManager.addQuery(&this->queries[1], -1);
			points[0] = *position;
			points[0].y += this->sweepTo.w;
			points[1] = *draw;
			points[1].y += this->sweepTo.w;
			g_collisionManager.makeAABB(&this->queries[2].bounds, points, 2, this->sweepTo.w);
			g_collisionManager.addQuery(&this->queries[2], -1);
			return;
		}
		this->queries[0].results.objectResultCnt = 0;
		this->queries[0].results.stageResultCnt = 0;
		this->queries[1].results.objectResultCnt = 0;
		this->queries[1].results.stageResultCnt = 0;
		this->queries[2].results.objectResultCnt = 0;
		this->queries[2].results.stageResultCnt = 0;
	}
}

// Address: 0x000C9860
// Status: matching
void CSquadEnemy::ResolveSweptSphere() {
	if (this->queries[1].results.stageResultCnt > 0 || this->queries[1].results.objectResultCnt > 0) {
		SegmentHits hits;
		if (g_collisionManager.TraceSweptSphere(&this->queries[1].results, (D3DVECTOR *)&this->sweepFrom, (D3DVECTOR *)&this->sweepTo, this->sweepFrom.w, &hits, eSURFACEMASK_ALL, 0, -1)) {
			D3DVECTOR target;
			D3DVECTOR toTarget;
			D3DVECTOR toSphere;
			D3DVECTOR cross;
			target.x = this->sweepTo.x;
			target.y = this->sweepTo.y;
			target.z = this->sweepTo.z;
			float nearest = 10000.0f;
			for (UINT i = 0; i < hits.stageCnt; i++) {
				if ((hits.stage[i].flags & eSURFACEMASK_ENEMYWALLS) && nearest > hits.stage[i].distance) {
					nearest = hits.stage[i].distance;
					D3DVECTOR * normal = &hits.stage[i].normal;
					this->contactNormal = *normal;
					vAddProd(&target, normal, this->sweepFrom.w + 2.0f);
				}
			}
			for (UINT i = 0; i < hits.objectCnt; i++) {
				if ((hits.object[i].flags & eSURFACEMASK_ENEMYWALLS) && nearest > hits.object[i].distance) {
					nearest = hits.object[i].distance;
					D3DVECTOR * normal = &hits.object[i].normal;
					this->contactNormal = *normal;
					vAddProd(&target, normal, this->sweepFrom.w + 2.0f);
				}
			}
			float nearestLow = 10000.0f;
			for (UINT i = 0; i < hits.stageCnt; i++) {
				SegmentStageHit * hit = &hits.stage[i];
				if ((hit->flags & eSURFACEMASK_ENEMYFLOORS) && nearestLow > hit->distance) {
					D3DVECTOR point = hit->point;
					vAddProd(&point, &hit->normal, this->sweepFrom.w);
					target.y = point.y;
					nearestLow = hit->distance;
				}
			}
			for (UINT i = 0; i < hits.objectCnt; i++) {
				SegmentObjectHit * hit = &hits.object[i];
				if ((hit->flags & eSURFACEMASK_ENEMYFLOORS) && nearestLow > hit->distance) {
					D3DVECTOR point = hit->point;
					vAddProd(&point, &hit->normal, this->sweepFrom.w);
					target.y = point.y;
					nearestLow = hit->distance;
				}
			}
			this->sweepTo.x = target.x;
			this->sweepTo.y = target.y;
			this->sweepTo.z = target.z;
			vDiff(&toTarget, &target, &this->nextPosition);
			float length = vNorm(&toTarget);
			vDiff(&toSphere, &target, (D3DVECTOR *)&this->sweepFrom);
			this->angles.x -= ATan(toSphere.y, length);
			toSphere.y = 0.0f;
			vVecProd(&cross, &toTarget, &toSphere);
			if (cross.y >= 0.0f) {
				this->angles.y += ATan(vNorm(&toSphere), length);
			} else {
				this->angles.y -= ATan(vNorm(&toSphere), length);
			}
		}
	}
	this->position = this->nextPosition;
}

// Address: 0x000C9BB0
// Status: matching
void CSquadEnemy::AddSweepQuery() {
	this->sweepFrom = this->sweepTo;
	PushMatrix();
	this->model->LoadMeshMatrix(7);
	TransformVertex(&this->sweepTo.x, NULL);
	PopMatrix();
	D3DVECTOR points[2];
	points[0].x = this->sweepFrom.x;
	points[0].y = this->sweepFrom.y;
	points[0].z = this->sweepFrom.z;
	points[1].x = this->sweepTo.x;
	points[1].y = this->sweepTo.y;
	points[1].z = this->sweepTo.z;
	g_collisionManager.makeAABB(&this->queries[1].bounds, points, 2, this->sweepFrom.w);
	g_collisionManager.addQuery(&this->queries[1], -1);
	g_collisionManager.TransformSphereCollider(this->bodyQuery.collider, this->colliderTemplate);
	this->bodyQuery.mask1 = 1 << eCOLLIDERTYPE_ENEMY;
	this->bodyQuery.collider->parts[0].type = eCOLLIDERTYPE_ENEMY;
	this->bodyQuery.collider->parts[1].type = eCOLLIDERTYPE_ENEMY;
	g_collisionManager.addColliderSphereQuery(&this->bodyQuery);
}

// Address: 0x000C9CC0
// Status: matching
// Moves one frame ahead along the heading and lets the fall go on. The result is always 0.
float CSquadEnemy::MoveForward() {
	if (this->flags & eMEMBERFLAG_ATWALL) {
		this->speed = 0.0f;
	}
	D3DVECTOR forward;
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &forward.x);
	this->nextPosition.x = forward.x * this->speed + this->nextPosition.x;
	float y = this->nextPosition.y;
	this->nextPosition.y = y + this->verticalSpeed;
	this->nextPosition.z = forward.z * this->speed + this->nextPosition.z;
	RouteWalkerParams * config = this->walker->params;
	this->verticalSpeed = this->verticalSpeed - config->fallStep;
	float limit = -this->walker->params->maxFallSpeed;
	if (this->verticalSpeed < limit) {
		this->verticalSpeed = limit;
	}
	return 0.0f;
}

// Address: 0x000C9D70
// Status: matching
void CSquadEnemy::FaceTarget() {
	int * angles = &this->angles.x;
	this->prevHeading = angles[1];
	if (!(this->flags & eMEMBERFLAG_ATTACKS)) {
		CMissionObject * mission = this->walker->owner;
		if (!(mission->flags & eOBJECTFLAG_CHASES)) {
			*angles = g_missionGeometry->MoveAngleTowards(*angles, mission->angles.x, this->walker->params->turnStep);
			angles[1] = g_missionGeometry->MoveAngleTowards(angles[1], this->walker->owner->angles.y, this->walker->params->turnStep);
			return;
		}
	}
	D3DVECTOR direction;
	direction.x = g_missionPlayer->playerPosition.x - this->position.x;
	direction.y = g_missionPlayer->playerPosition.y - this->position.y;
	direction.z = g_missionPlayer->playerPosition.z - this->position.z;
	g_missionGeometry->TurnTowards(angles, &direction, this->walker->params->turnStep);
}

// Address: 0x000C9E40
// Status: matching
void CSquadEnemy::ApproachSpeed(float targetSpeed) {
	RouteWalkerParams * config = this->walker->params;
	float accel = config->accelStep;
	if (this->flags & eMEMBERFLAG_LEAVES) {
		targetSpeed = config->walkSpeed + config->walkSpeed;
		accel = accel * 4.0f;
	}
	if (this->speed < targetSpeed) {
		this->speed = accel + this->speed;
		if (this->speed > targetSpeed) {
			this->speed = targetSpeed;
		}
	} else if (this->speed > targetSpeed) {
		this->speed = this->speed - config->decelStep;
	}
}

// Address: 0x000C9EB0
// Status: matching
// Leaves the squad; once the owner is beaten it also deletes the owner.
void CSquadEnemy::RemoveFromOwner() {
	CSquadAttack * machine = (CSquadAttack *)this->walker->owner->attack;
	if (machine->current == this) {
		machine->current = this->next;
	}
	CMissionMember::RemoveFromOwner();
	if ((this->owner->flags & eOBJECTFLAG_BEATEN) && this->owner != NULL) {   // the null test comes after the use
		CMissionObject * owner = this->owner;
		owner->SetDelete(owner);
		owner->SetDeleteChild(owner->m_lpChild);
	}
	g_missionGeometry->ShowDefeatedCount();
}

// Address: 0x000C9F10
// Status: matching
// The randomized z stays on the FPU stack (a local) while x is computed.
void CSquadEnemy::AimDive() {
	D3DVECTOR target = this->aimPoint;
	D3DVECTOR direction;
	if (this->walker->owner->flags & eOBJECTFLAG_SAMEWAY) {
		target.x = (g_missionPlayer->random->get() * 40.0f - 20.0f) + target.x;
		float z = g_missionPlayer->random->get() * 40.0f - 20.0f + target.z;
		direction.y = 0.0f;
		direction.x = target.x - this->nextPosition.x;
		direction.z = z - this->nextPosition.z;
		float squares = direction.x * direction.x + direction.z * direction.z;
		float length = FSqrt(squares);
		this->speed = length / (float)this->walker->params->hopFrames;
		g_missionGeometry->TurnTowards(&this->angles.x, &direction, 0x71C);
	} else {
		direction.y = 0.0f;
		direction.x = target.x - this->nextPosition.x;
		direction.z = target.z - this->nextPosition.z;
		this->speed = this->walker->params->hopDistance / (float)this->walker->params->hopFrames;
		g_missionGeometry->TurnTowards(&this->angles.x, &direction, 0x2AAA);
	}
	if (this->speed > 1.8518518f) {
		this->speed = 1.85185182f;
	}
	this->verticalSpeed = (float)this->walker->params->hopFrames * this->walker->params->fallStep * 0.5f + this->fall;
}

// Address: 0x000CA070
// Status: matching
// Notes that the player touches the body.
void CSquadEnemy::MarkPlayerContact() {
	UINT flags = this->flags;
	if (!(flags & eMEMBERFLAG_TOUCHED)) {
		for (ColliderResult * hit = this->bodyQuery.results; hit != NULL; hit = hit->next) {
			if (hit->otherType == eCOLLIDERTYPE_PLAYER) {
				this->flags = flags | eMEMBERFLAG_TOUCHED;
				return;
			}
		}
	}
}

// Address: 0x000CA0A0
// Status: matching
// The second loop adds the first record of the objects every time: the original
// does not advance its pointer.
void CSquadEnemy::PushAwayFromContacts(CollisionQuery * query, D3DVECTOR4 * sphere) {
	SegmentHits hits;
	if (g_collisionManager.TraceSphere(&query->results, (D3DVECTOR *)sphere, sphere->w, &hits, eSURFACEMASK_ALL, -1)) {
		D3DVECTOR sum = { 0.0f, 0.0f, 0.0f };
		SegmentStageHit * stage = hits.stage;
		for (UINT i = 0; i < hits.stageCnt; i++) {
			vAdd(&sum, &stage[i].offset);
		}
		SegmentObjectHit * object = hits.object;
		for (UINT i = 0; i < hits.objectCnt; i++) {
			vAdd(&sum, &object->offset);
		}
		vProd(&sum, &sum, 1.0f / (float)(hits.objectCnt + hits.stageCnt));
		vAdd(&this->nextPosition, &sum);
		this->contactNormal = sum;
		this->flags |= eMEMBERFLAG_ATWALL;
	}
}

// Address: 0x000CA1C0
// Status: matching
// Stops the step at the first contact of the swept sphere, 1 off it, and keeps its normal.
void CSquadEnemy::StopAtSweepContact(CollisionQuery * query, D3DVECTOR4 * sphere) {
	SegmentHits hits;
	void * hit;
	D3DVECTOR points[2];
	points[0] = this->position;
	points[0].y = points[0].y + sphere->w;
	points[1] = this->nextPosition;
	points[1].y = points[1].y + sphere->w;
	if (g_collisionManager.TraceSweptSphere(&query->results, &points[0], &points[1], sphere->w, &hits, eSURFACEMASK_ALL, 0, -1)) {
		D3DVECTOR target;
		D3DVECTOR * normal;
		if (g_collisionManager.NearestContact(&hits, &hit) == 0) {
			target = ((SegmentStageHit *)hit)->point;
			normal = &((SegmentStageHit *)hit)->normal;
			vAddProd(&target, normal, sphere->w + 1.0f);
			this->nextPosition.x = target.x;
			this->nextPosition.z = target.z;
			this->contactNormal = *normal;
		} else {
			target = ((SegmentObjectHit *)hit)->point;
			normal = &((SegmentObjectHit *)hit)->normal;
			vAddProd(&target, normal, sphere->w + 1.0f);
			this->nextPosition.x = target.x;
			this->nextPosition.z = target.z;
			this->contactNormal = *normal;
		}
		this->flags |= eMEMBERFLAG_ATWALL;
	}
}

// The horizontal difference a - b (y cleared), as WalkToPlace writes it.
static inline void FlatDiff(D3DVECTOR * out, const D3DVECTOR * a, const D3DVECTOR * b) {
	out->x = a->x - b->x;
	out->y = 0.0f;
	out->z = a->z - b->z;
}

// Address: 0x000CA2F0
// Status: matching
// Walks toward its place in the formation (origin) and, near it, turns toward the player. Returns the
// horizontal distance less the speed.
float CSquadEnemy::WalkToPlace() {
	this->flags &= ~eMEMBERFLAG_INPLACE;
	D3DVECTOR direction;
	float * pace = &this->speed;   // the pointer keeps the reads below in the original's order
	FlatDiff(&direction, &this->origin, &this->nextPosition);
	float distance = direction.x * direction.x + direction.z * direction.z;
	distance = FSqrt(distance);
	CRouteWalker * walker = this->walker;
	RouteWalkerParams * config = walker->params;
	if (distance < config->followDistance) {
		float speed = walker->owner->speed;
		if (distance < this->arriveDistance) {
			this->arriveDistance = config->leaveDistance;
			*pace = speed;
			distance = distance - 1.0f;
			if (distance < 0.0f) {
				distance = 0.0f;
			}
			if (distance < speed) {
				*pace = distance;
			}
			FlatDiff(&direction, &g_missionPlayer->playerPosition, &this->nextPosition);
		} else {
			this->arriveDistance = config->arriveDistance;
			if (speed < *pace) {
				*pace = *pace - walker->params->decelStep;
				if (*pace < 0.0f) {
					*pace = 0.0f;
				}
			} else if (*pace == 0.0f) {
				FlatDiff(&direction, &g_missionPlayer->playerPosition, &this->nextPosition);
			}
		}
	} else if (!(this->flags & eMEMBERFLAG_INAIR)) {
		this->arriveDistance = config->arriveDistance;
		float target;
		if (walker->owner->flags & eOBJECTFLAG_CHASES) {
			target = walker->params->chaseSpeed;
		} else {
			target = walker->params->walkSpeed;
		}
		float faster = target + walker->params->catchUpSpeed;
		if (faster < distance - walker->params->placeDistance) {
			target = faster;
		}
		this->ApproachSpeed(target);
	}
	if (distance < this->walker->params->placeDistance) {
		this->flags |= eMEMBERFLAG_INPLACE;
	}
	Angles angles;
	if (this->turnTimer <= 0) {
	if (this->flags & eMEMBERFLAG_ATWALL) {
		g_missionGeometry->TurnTowards(&angles.x, &this->motion, 0x8000);
		if (vDist(&this->position, &this->turnStart) > 2.0f) {
			g_missionGeometry->TurnToSide(&this->contactNormal.x, &angles.x, 1);
		} else {
			g_missionGeometry->TurnToSide(&this->contactNormal.x, &angles.x, this->turnSide);
			this->turnSide = this->turnSide == 0;
		}
		this->turnTimer = rint(12.0f);
		this->turnStart = this->position;
	} else {
		angles = this->angles;
		int heading = ATan(direction.x, direction.z);
		int turn = g_missionGeometry->AngleDifference(angles.y, heading);
		turn = max(turn, -turn);
		if (this->turnSpeed > turn) {
			this->turnSpeed = turn;
		} else {
			this->turnSpeed = g_missionGeometry->MoveAngleTowards(this->turnSpeed, turn, this->walker->params->turnAccel);
			if (this->turnSpeed > this->walker->params->turnStep) {
				this->turnSpeed = this->walker->params->turnStep;
			}
		}
		angles.y = g_missionGeometry->MoveAngleTowards(angles.y, heading, this->turnSpeed);
	}
	} else {
		angles = this->angles;
		this->turnTimer--;
	}
	g_missionGeometry->DirectionFromAngles(&angles.x, &direction.x);
	this->angles.y = angles.y;
	this->nextPosition.x = direction.x * *pace + this->nextPosition.x;
	this->nextPosition.y = this->fall + this->nextPosition.y;
	this->nextPosition.z = direction.z * *pace + this->nextPosition.z;
	return distance - *pace;
}

// Address: 0x000CA6B0
// Status: matching
// Places the three vectors at 0x108 on the ground (queries 3 to 5) or lets each
// fall with its own speed at 0xF0, then sets the draw position and the angles
// from the triangle they make.
void CSquadEnemy::PlaceFeet() {
	void * hit;
	D3DVECTOR axis;
	D3DVECTOR from;
	D3DVECTOR to;
	D3DVECTOR middle;
	SegmentHits hits;
	D3DVECTOR feet[3];
	this->flags |= eMEMBERFLAG_INAIR;
	for (int i = 0; i < 3; i++) {
		CollisionQuery * query = &this->queries[3 + i];
		D3DVECTOR * source = &this->feet[i];
		if (query->results.stageResultCnt > 0 || query->results.objectResultCnt > 0) {
			to = *source;
			from = *source;
			from.y = from.y + 3.0f;
			if (g_collisionManager.TraceSegment(&query->results, &from, &to, &hits, eSURFACEMASK_ALL, -1)) {
				if (g_collisionManager.NearestContact(&hits, &hit) == 0) {
					feet[i] = ((SegmentStageHit *)hit)->point;
					this->flags &= ~eMEMBERFLAG_ONOBJECT;
				} else {
					feet[i] = ((SegmentObjectHit *)hit)->point;
					this->flags |= eMEMBERFLAG_ONOBJECT;
				}
				this->footFall[i] = 0.0f;
				this->flags &= ~eMEMBERFLAG_INAIR;
				continue;
			}
		}
		feet[i] = *source;
		feet[i].y = feet[i].y + this->footFall[i];
		this->footFall[i] = this->footFall[i] - this->walker->params->fallStep;
		if (this->footFall[i] > this->walker->params->maxFallSpeed) {
			this->footFall[i] = this->walker->params->maxFallSpeed;
		}
	}
	vLerp(&middle, &feet[0], &feet[1], 0.5f);
	vLerp(&this->nextPosition, &middle, &feet[2], 0.5f);
	if (this->queries[1].results.stageResultCnt > 0 || this->queries[1].results.objectResultCnt > 0) {
		this->PushAwayFromContacts(&this->queries[1], &this->sweepFrom);
	}
	vDiff(&axis, &middle, &feet[2]);
	g_missionGeometry->TurnTowards(&this->angles.x, &axis, 0x8000);
	vDiff(&axis, &feet[0], &feet[1]);
	PushIdentityMatrix();
	RotateX(-this->angles.x);
	RotateY(-this->angles.y);
	TransformNormal(&axis.x, &axis.x);
	PopMatrix();
	this->angles.z = -ATan(axis.y, axis.x);
}

// Address: 0x000CA920
// Status: matching
// Moves the object to its draw position: on the three vectors (PlaceFeet) while
// it dives or lies, otherwise on the ground found by query 0, falling when there
// is none.
void CSquadEnemy::MoveToNextPosition() {
	this->lastPosition = this->position;
	UINT flags = this->flags;
	if (flags & (eMEMBERFLAG_CLINGS | eMEMBERFLAG_HIDDEN)) {
		return;
	}
	flags &= ~eMEMBERFLAG_ATWALL;
	this->flags = flags;
	if (flags & eMEMBERFLAG_DIVES) {
		this->PlaceFeet();
		this->position = this->nextPosition;
		return;
	}
	if ((flags & eMEMBERFLAG_INAIR) || this->speed != 0.0f || this->fall != 0.0f) {
		BOOL grounded = FALSE;
		if (this->queries[0].results.stageResultCnt > 0 || this->queries[0].results.objectResultCnt > 0) {
			void * hit;
			D3DVECTOR to;
			D3DVECTOR from;
			SegmentHits hits;
			from = this->position;
			from.y = from.y + 3.0f;
			to = this->nextPosition;
			if (!(flags & eMEMBERFLAG_THROWN)) {
				to.y = to.y - 1.0f;
			}
			if (g_collisionManager.TraceSegment(&this->queries[0].results, &from, &to, &hits, eSURFACEMASK_ALL, -1)) {
				if (g_collisionManager.NearestContact(&hits, &hit) == 0) {
					grounded = TRUE;
					this->flags &= ~eMEMBERFLAG_ONOBJECT;
					this->nextPosition = ((SegmentStageHit *)hit)->point;
				} else {
					grounded = TRUE;
					this->flags |= eMEMBERFLAG_ONOBJECT;
					this->nextPosition = ((SegmentObjectHit *)hit)->point;
				}
			}
		}
		if (this->queries[1].results.stageResultCnt > 0 || this->queries[1].results.objectResultCnt > 0) {
			this->PushAwayFromContacts(&this->queries[1], &this->sweepFrom);
		}
		if (this->queries[2].results.stageResultCnt > 0 || this->queries[2].results.objectResultCnt > 0) {
			this->StopAtSweepContact(&this->queries[2], &this->sweepTo);
		}
		if (grounded) {
			vDiff(&this->motion, &this->nextPosition, &this->position);
			flags = this->flags;
			if (!(flags & eMEMBERFLAG_THROWN)) {
				this->fall = this->motion.y;
			}
			this->flags = flags & ~eMEMBERFLAG_INAIR;
		} else {
			flags = this->flags;
			if (!(flags & eMEMBERFLAG_THROWN) && this->fall > 0.0f) {
				this->fall = 0.0f;
			}
			this->fall = this->fall - this->walker->params->fallStep;
			float limit = -this->walker->params->maxFallSpeed;
			if (this->fall < limit) {
				this->fall = limit;
			}
			this->angles.x = 0;
			if (flags & eMEMBERFLAG_INAIR) {
				if (!(flags & eMEMBERFLAG_FATALFALL) && this->fallStartY - this->nextPosition.y > 30.0f) {
					this->state = STATE_START_FATAL_FALL;
					this->flags = flags | eMEMBERFLAG_FATALFALL;
				}
			} else {
				this->flags = flags | eMEMBERFLAG_INAIR;
				this->fallStartY = this->nextPosition.y;
			}
		}
		this->position = this->nextPosition;
		return;
	}
	this->position = this->nextPosition;
}

// Address: 0x000CAC10
// Status: matching
void CSquadEnemy::UpdateAnimation() {
	if (this->flags & eMEMBERFLAG_HIDDEN) {
		return;
	}
	int animationState = this->animation_state;
	if (animationState != this->lastAnimationState) {
		this->animationPhase = eANIMATIONPHASE_START;
		this->lastAnimationState = animationState;
		this->blendFrame = 0.0f;
		this->frame = 0.0f;
		this->blendAnimation = NULL;
		this->overlay = NULL;
		this->usePose2 = 1;
	}
	(this->*this->animationStates[animationState])();
	if (!(this->flags & eMEMBERFLAG_OUTOFVIEW) || this->walker->owner->kind == 10) {
		Motion * pose;
		if (this->usePose2 != 0) {
			pose = this->pose2;
		} else {
			pose = this->pose1;
		}
		if (this->blendAnimation != 0) {
			PoseTreeBlend(this->model->meshes, pose, 0, this->animation, this->frame, this->blendAnimation, this->blendFrame, this->blendWeight);
		} else {
			PoseTreeAtTime(this->model->meshes, pose, 0, this->animation, this->frame);
		}
		if (this->overlay != NULL) {
			PoseTreeOverlaid(this->model->meshes, pose, 0, pose, 0, this->overlay, this->overlayFrame);
		}
		if (this->usePose2 != 0) {
			PoseTreeBlend(this->model->meshes, this->pose1, 0, this->pose1, 0, this->pose2, 0, 0.33f);
		}
	}
}

// Address: 0x000CAD70
// Status: matching
void CSquadEnemy::PlayStand() {
	Motion * limit;
	if (!(this->flags & 0x8000000) || (limit = this->animations[9]) == NULL) {
		this->overlay = NULL;
	} else {
		this->overlay = limit;
		AdvanceMotionFrame(limit, &this->overlayFrame, 0.5f, FALSE);
	}
	if (this->animationPhase == eANIMATIONPHASE_START) {
		PoseTreeAtTime(this->model->meshes, this->blendPose, 0, this->pose1, 0);
		if (this->animations[17] == (Motion *)-1) {
			this->animation = this->animations[15];
		} else {
			this->animation = this->animations[17];
		}
		this->blendWeight = this->blendLeft = 0.8f;
		this->frame = 0.0f;
		this->blendFrame = 0.0f;
		this->blendAnimation = this->blendPose;
		this->animationPhase++;
		return;
	}
	if (this->blendLeft <= 0.0f) {
		this->blendAnimation = NULL;
		AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	} else {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->blendWeight = this->blendLeft;
	}
	if (DistanceSquaredXZ(&this->position, &this->lastPosition) != 0.0f) {
		this->animation_state = ANIMATION_WALK;
	}
}

// Address: 0x000CAED0
// Status: matching
// Walks, with animation 14 blended in by how far the member has moved.
void CSquadEnemy::PlayWalk() {
	float moved;
	Motion * limit;
	if (!(this->flags & 0x8000000) || (limit = this->animations[9]) == NULL) {
		this->overlay = NULL;
	} else {
		this->overlay = limit;
		AdvanceMotionFrame(limit, &this->overlayFrame, 0.5f, FALSE);
	}
	if (this->animationPhase == eANIMATIONPHASE_START) {
		PoseTreeAtTime(this->model->meshes, this->blendPose, 0, this->pose1, 0);
		this->animation = this->animations[39];
		AdvanceMotionFrame(this->animation, &this->secondFrame, 0.5f, FALSE);
		this->blendWeight = this->blendLeft = 0.8f;
		this->blendFrame = 0.0f;
		this->walkBlend = 0.0f;
		this->frame = this->secondFrame;
		this->blendAnimation = this->blendPose;
		this->animationPhase++;
		return;
	}
	moved = DistanceSquaredXZ(&this->position, &this->lastPosition);
	if (moved == 0.0f) {
		this->animation_state = ANIMATION_STAND;
		return;
	}
	if (this->blendLeft > 0.0f) {
		this->blendLeft = this->blendLeft - 0.2f;
		if (this->blendLeft < 0.0f) {
			this->blendLeft = 0.0f;
		}
		this->blendWeight = this->blendLeft;
		this->walkBlend = 0.0f;
		AdvanceMotionFrame(this->animation, &this->secondFrame, 0.35f, FALSE);
	} else {
		this->animation = this->animations[39];
		this->blendAnimation = this->animations[14];
		this->blendFrame = this->frame = this->secondFrame;
		moved = moved * 1.44f;
		if (moved > 1.0f) {
			moved = 1.0f;
		}
		float delta = moved - this->walkBlend;
		if (FAbs(delta) < 0.1f) {
			this->walkBlend = moved;
		} else if (delta > 0.0f) {
			this->walkBlend = this->walkBlend + 0.1f;
		} else {
			this->walkBlend = this->walkBlend - 0.1f;
		}
		this->blendWeight = this->walkBlend;
		AdvanceMotionFrame(this->animation, &this->secondFrame, (this->blendWeight * 0.3f + 0.7f) * 0.5f, FALSE);
	}
}

// Address: 0x000CB130
// Status: matching
void CSquadEnemy::PlayDive() {
	float ratio = (float)this->animation->frames / (float)this->walker->params->hopFrames;
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[18];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, ratio * 0.5f, TRUE);
}

// Address: 0x000CB1A0
// Status: matching
void CSquadEnemy::PlayDiveLanding() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[19];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animation_state = ANIMATION_LIE_AFTER_DIVE;
	}
}

// Address: 0x000CB200
// Status: matching
void CSquadEnemy::PlayLieAfterDive() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[21];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000CB250
// Status: matching
void CSquadEnemy::PlayGetUpAfterDive() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[20];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000CB2A0
// Status: matching
void CSquadEnemy::PlayIdle() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[15];
		this->frame = 0.0f;
		this->overlayFrame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
	if (this->overlay == NULL) {
		if (g_missionPlayer->random->get() < 0.01f) {
			this->overlay = this->animations[16];
		}
	} else if (AdvanceMotionFrame(this->overlay, &this->overlayFrame, 0.5f, TRUE)) {
		this->overlay = NULL;
		this->overlayFrame = 0.0f;
	}
}

// Address: 0x000CB360
// Status: matching
void CSquadEnemy::PlayNotice() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[2];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000CB3B0
// Status: matching
void CSquadEnemy::PlayFlyForwardSoft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[27];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB410
// Status: matching
void CSquadEnemy::PlayFlyForwardHard() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[28];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB470
// Status: matching
void CSquadEnemy::PlayLandForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[29];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB4D0
// Status: matching
void CSquadEnemy::PlayGetUpForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[7];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animation_state = ANIMATION_STAND;
	}
}

// Address: 0x000CB530
// Status: matching
void CSquadEnemy::PlayFlyBackwardSoft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[22];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB590
// Status: matching
void CSquadEnemy::PlayFlyBackwardHard() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[23];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB5F0
// Status: matching
void CSquadEnemy::PlayLandBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[24];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB650
// Status: matching
void CSquadEnemy::PlayGetUpBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[6];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animation_state = ANIMATION_STAND;
	}
}

// Address: 0x000CB6B0
// Status: matching
void CSquadEnemy::PlayFlyRight() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[33];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB720
// Status: matching
void CSquadEnemy::PlayLandRight() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[34];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB790
// Status: matching
void CSquadEnemy::PlayFlyLeft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[35];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB800
// Status: matching
void CSquadEnemy::PlayLandLeft() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[36];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CB870
// Status: matching
void CSquadEnemy::PlayGrab() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		if (this->slot != 1) {
			this->animation = this->animations[38];
		} else {
			this->animation = this->animations[37];
		}
		this->frame = 0.0f;
		PoseTreeAtTime(this->model->meshes, this->blendPose, 0, this->pose1, 0);
		this->blendAnimation = this->blendPose;
		this->blendFrame = 0.0f;
		this->blendWeight = 0.8f;
		this->usePose2 = 0;
		this->animationPhase++;
		return;
	}
	this->blendWeight = this->blendWeight - 0.2f;
	if (this->blendWeight <= 0.0f) {
		this->animation_state = ANIMATION_HOLD;
	}
}

// Address: 0x000CB950
// Status: matching
void CSquadEnemy::PlayHold() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		if (this->slot != 1) {
			this->animation = this->animations[38];
		} else {
			this->animation = this->animations[37];
		}
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000CB9C0
// Status: matching
void CSquadEnemy::PlayDropForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[29];
		this->frame = 11.0f;
		this->usePose2 = 0;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CBA30
// Status: matching
void CSquadEnemy::PlayDropBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[22];
		this->frame = 0.0f;
		this->usePose2 = 0;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animationPhase = eANIMATIONPHASE_OVER;
	}
}

// Address: 0x000CBAA0
// Status: matching
void CSquadEnemy::PlayTagged() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		UINT i = 0;
		Motion ** entry = this->animations;
		do {
			if (this->animation == *entry) {
				this->animation = this->animations[g_squadEnemyTaggedAnimations[i]];
				break;
			}
			i++;
			entry++;
		} while (i < 0x28);
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE)) {
		this->animation_state = ANIMATION_HOLD_LAST_FRAME;
	}
}

// Address: 0x000CBB30
// Status: matching
void CSquadEnemy::HoldLastFrame() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		int last = this->animation->frames;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		this->frame = (float)last - 1.0f;
	}
}

// Address: 0x000CBB70
// Status: matching
void CSquadEnemy::PlayFallForward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[12];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->animation_state = ANIMATION_FALL_FORWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000CBBD0
// Status: matching
void CSquadEnemy::PlayFallForwardLanding() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[13];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// Address: 0x000CBC20
// Status: matching
void CSquadEnemy::PlayFallBackward() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[10];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	if (this->animationPhase == eANIMATIONPHASE_OVER) {
		this->animation_state = ANIMATION_FALL_BACKWARD_LANDING;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, FALSE);
}

// Address: 0x000CBC80
// Status: matching
void CSquadEnemy::PlayFallBackwardLanding() {
	if (this->animationPhase == eANIMATIONPHASE_START) {
		this->animation = this->animations[11];
		this->frame = 0.0f;
		this->animationPhase = eANIMATIONPHASE_PLAYS;
		return;
	}
	AdvanceMotionFrame(this->animation, &this->frame, 0.5f, TRUE);
}

// 0x000C87B0 is the scalar deleting destructor of CSquadEnemy (slot 0): it
// calls the destructor 0x000C7240 and deletes the object when bit 0 of its
// argument is set.

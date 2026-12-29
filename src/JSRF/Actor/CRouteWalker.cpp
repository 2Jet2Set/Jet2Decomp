/* JSRF Decompilation: JSRF/Actor/CRouteWalker.cpp
Object 0x000CBCD0-0x000CD1DF: the state machine CRouteWalker (vtable
0x001CE320) that walks a mission object (CMissionObject) along its route and
over the ground, with its abstract base CMissionComponent (vtable 0x001CE304).


Order. The file is written in the order of the vtable, the helpers behind it.
The states and helpers that call nothing come out first, with the thunks of
the state table at the end of that pass. The scalar deleting destructor of the
base waits for the base's destructor, which is defined behind its class; the
destructor waits for the inline stopSound and the slots 0, 9 and 15 and three
helpers for the helpers they call; the destructor's scalar deleting
destructor and the slots that call those three come last. The constructor
comes out in the second pass too, between 0x000CC600 and the destructor,
though it refers to nothing but its base: it waits as the first function to
use a constructor the compiler writes.
The base's destructor defined behind the constructor in this file gives the
same order, but the other objects that derive from the base expand that
destructor, so it is in the header.
*/

#include <string.h>
#include "CRouteWalker.hpp"
#include "../../MUSASHI/MMath.hpp"


// Address: 0x000CC620
// Status: matching
CRouteWalker::CRouteWalker() {
	this->state = STATE_PLACE_AT_START;
	this->handle = -1;
	memset(&this->direction, 0, sizeof(this->direction));
	memset(&this->floor, 0, sizeof(this->floor));
	this->floor.mask = eSURFACEMASK_ENEMYFLOORS;
	memset(&this->around, 0, sizeof(this->around));
	this->around.mask = eSURFACEMASK_ENEMYWALLS;
	this->radius = 7.0f;
}

// Address: 0x000CD030
// Status: matching
// CRouteWalker::`scalar_deleting_destructor'.

// Address: 0x000CC680
// Status: matching
CRouteWalker::~CRouteWalker() {
	this->stopSound();
}

// Address: 0x000CC600
// Status: matching
// CMissionComponent::`scalar_deleting_destructor'.

// Address: 0x000CC6E0
// Status: matching
// Runs the state function of the current state, then queues the collision
// queries and plays the sound of the moving group (louder with more nodes).
void CRouteWalker::Update() {
	UINT flags = this->owner->flags;
	if (flags & eOBJECTFLAG_OVER) {
		this->stopSound();
		return;
	}
	CMissionMember * node = this->owner->firstMember;
	if (flags & eOBJECTFLAG_LEAVES) {
		for (; node != NULL; node = node->next) {
			node->flags |= eMEMBERFLAG_LEAVES;
		}
		if (this->owner->chainPrev != NULL) {
			this->owner->chainPrev = this->owner->chainNext;
		}
		if (this->owner->chainNext != NULL) {
			this->owner->chainNext = this->owner->chainPrev;
			this->owner->chainNext->target = &g_missionPlayer->playerPosition;
		}
		this->owner->chainPrev = NULL;
		this->owner->chainNext = NULL;
		this->state = STATE_START_LEAVING;
	}
	(this->*g_routeWalkerStates[this->state])();
	if (this->owner->flags & eOBJECTFLAG_OVER) {
		for (node = this->owner->firstMember; node != NULL; node = node->next) {
			node->flags |= eMEMBERFLAG_OVER;
		}
	}
	PushIdentityMatrix();
	UINT count = 0;
	PushMatrix();
	TranslateCoord(&this->owner->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	int i = 0;
	for (node = this->owner->firstMember; node != NULL; node = node->next) {
		TransformVertex(&node->origin.x, &this->owner->formation[i].x);
		if (node->flags & eMEMBERFLAG_INPLACE) {
			count++;
		}
		i++;
	}
	TransformVertex(&this->owner->followPoint.x,&this->owner->formation[this->owner->memberCount].x);
	PopMatrix();
	TranslateCoord(&this->position.x);
	RotateY(this->owner->angles.y + 0x8000);
	this->QueueCollisionQueries();
	if (this->owner->firstMember == NULL && (UINT)this->owner->memberCount > 0) {
		count = this->owner->memberCount;
	}
	if (count > 0) {
		if (this->owner->speed > 0.0f && this->owner->playerDistance < 100.0f) {
			if (this->handle != -1) {
				this->owner->MoveSoundHandle(this->handle, &this->owner->position);
			} else if (count > 3) {
				this->handle = this->owner->RunCallback(eENEMYSOUND_WALKMANY, &this->owner->position);
			} else if (count > 1) {
				this->handle = this->owner->RunCallback(eENEMYSOUND_WALKTWO, &this->owner->position);
			} else {
				this->handle = this->owner->RunCallback(eENEMYSOUND_WALK, &this->owner->position);
			}
		} else {
			count = 0;
		}
	}
	if (count == 0) {
		this->owner->StopSoundHandle(&this->handle);
	}
	PopMatrix();
}

// Address: 0x000CD050
// Status: matching
void CRouteWalker::LateUpdate() {
	this->PlaceOnFloor();
}

// Address: 0x000CBCD0
// Status: matching
// State 0: puts the object at its start.
void CRouteWalker::PlaceAtStart() {
	this->position = this->owner->home;
	this->owner->position = this->owner->home;
	this->owner->verticalSpeed = 0;
	this->owner->speed = 0;
	this->owner->angles = this->owner->homeAngles;
	this->owner->chainNext = NULL;
	this->owner->chainPrev = NULL;
	this->owner->target = &g_missionPlayer->playerPosition;
	this->arriveLimit = this->params->arriveDistance;
	this->owner->timer = 0;
	this->counter = 0;
	this->state = STATE_WAIT_FOR_PLAYER;
	this->owner->flags |= eOBJECTFLAG_HIDDEN | eOBJECTFLAG_WAITS;
}

// Address: 0x000CBD90
// Status: matching
// State 1: shows the members once none of their places is in view, then starts when the player is in the region.
void CRouteWalker::WaitForPlayer() {
	CMissionMember * node;
	if (this->owner->flags & eOBJECTFLAG_HIDDEN) {
		node = this->owner->firstMember;
		while (node != NULL) {
			if (g_missionGeometry->IsSphereInView(&node->sphere, this->params->goneDistance)) {
				return;
			}
			node = node->next;
		}
		this->owner->flags &= ~eOBJECTFLAG_HIDDEN;
		for (node = this->owner->firstMember; node != NULL; node = node->next) {
			node->flags &= ~eMEMBERFLAG_HIDDEN;
		}
	}
	if (this->owner->IsPlayerInRegion()) {
		node = this->owner->firstMember;  // loaded before the flag store, as in the original
		this->owner->flags &= ~eOBJECTFLAG_WAITS;
		for (; node != NULL; node = node->next) {
			node->flags &= ~eMEMBERFLAG_WAITS;
		}
		this->state = STATE_LOCATE_IN_GRAPH;
		this->owner->RunCallback(eENEMYSOUND_NOTICE, &this->owner->position);
	}
}

// Address: 0x000CBE60
// Status: matching
// State 2: looks for the box of the graph that the object is in.
void CRouteWalker::LocateInGraph() {
	this->counter = 0;
	this->owner->startNode = g_graphSearch->FindContainingBox(&this->owner->position.x);
	if (this->owner->startNode < 0) {
		int node = g_graphSearch->FindContainingBox(&this->lastGraphPosition.x);
		if (node < 0) {
			if (this->owner->speed > 0.0f) {
				this->owner->speed -= this->params->decelStep;
				if (this->owner->speed < 0.0f) {
					this->owner->speed = 0.0f;
				}
			}
		} else {
			this->owner->target = &g_graphSearch->graph->nodes[node].center;
			this->state = STATE_APPROACH_TARGET;
		}
	} else {
		int result = this->owner->UpdateRoute();
		if (result == 0) {
			this->state = STATE_WALK_TO_TARGET;
		} else {
			this->state = (result != 1) ? STATE_SLOW_AND_WAIT : STATE_PATROL_ROUTE;
		}
	}
}

// Address: 0x000CBF20
// Status: matching
// State 3: slows down, falls with the object and waits for the end of the time.
void CRouteWalker::SlowAndWait() {
	if (this->owner->speed > 0.0f) {
		this->owner->speed -= this->params->decelStep;
		if (this->owner->speed < 0.0f) {
			this->owner->speed = 0.0f;
		}
	}
	if (this->owner->flags & eOBJECTFLAG_INAIR) {
		this->position.y += this->owner->verticalSpeed;
	}
	if (this->counter++ > this->params->waitFrames) {
		this->state = STATE_LOCATE_IN_GRAPH;
	}
}

// Address: 0x000CC910
// Status: matching
// State 4: walks the route; stops when the player is near and the object may
// be seen (state 9).
void CRouteWalker::PatrolRoute() {
	if (g_missionPlayer->playerBox >= 0 && g_missionGeometry->IsPlayerReachable() && this->params->seeDistance > vDist(&g_missionPlayer->playerPosition, &this->owner->position)) {
		this->state = STATE_CHASE_PLAYER;
		this->owner->flags |= eOBJECTFLAG_CHASES;
		this->IsFacingPlayerDirection();
		if (this->owner->chainPrev == NULL) {
			return;
		}
		this->owner->chainPrev->chainNext = NULL;
		this->owner->chainPrev = NULL;
		this->owner->target = &g_missionPlayer->playerPosition;
		return;
	}
	if (this->counter++ > this->params->waitFrames) {
		this->state = STATE_LOCATE_IN_GRAPH;
	}
	if (this->WalkRoute()) {
		this->RaiseSpeedToLimit(this->params->walkSpeed);
		if (this->owner->chainPrev == NULL) {
			this->owner->timer++;
			this->JoinChain();
			return;
		}
	} else {
		if (this->owner->speed > 0.0f) {
			this->owner->speed -= this->params->decelStep;
			if (this->owner->speed < 0.0f) {
				this->owner->speed = 0.0f;
			}
		}
		this->state = STATE_LOCATE_IN_GRAPH;
	}
}

// Address: 0x000CD060
// Status: matching
// State 5: walks straight to the target in the same box; leaves for state 9 when it is near.
void CRouteWalker::WalkToTarget() {
	if (this->owner->chainPrev == NULL) {
		this->JoinChain();
		this->owner->timer++;
	}
	this->owner->playerDistance = this->StepTowardTarget();
	CMissionObject * owner = this->owner;
	if (owner->playerDistance < 0.0f || owner->startNode != g_graphSearch->FindContainingBox(&owner->target->x)) {
		this->state = STATE_LOCATE_IN_GRAPH;
		goto leave;
	}
	if (owner->chainPrev != NULL) {
		if (owner->playerDistance <= this->params->placeDistance) {
			owner->flags |= eOBJECTFLAG_INPLACE;
			return;
		}
	}
	if (owner->chainPrev != NULL && owner->playerDistance > this->params->placeDistance) {
		goto leave;
	}
	if (owner->playerDistance <= this->params->seeDistance && g_missionGeometry->IsPlayerReachable()) {
		this->state = STATE_CHASE_PLAYER;
		this->owner->flags |= eOBJECTFLAG_CHASES;
		this->IsFacingPlayerDirection();
	}
	return;
leave:
	owner->flags &= ~eOBJECTFLAG_INPLACE;
}

// Address: 0x000CD140
// Status: matching
// State 6.
void CRouteWalker::ApproachTarget() {
	this->RaiseSpeedToLimit(this->params->walkSpeed);
	this->AccelerateTowardTarget();
	this->owner->startNode = g_graphSearch->FindContainingBox(&this->owner->position.x);
	if (this->owner->startNode >= 0) {
		this->state = STATE_LOCATE_IN_GRAPH;
		this->owner->target = &g_missionPlayer->playerPosition;
	}
}

// Address: 0x000CD1A0
// Status: matching
// State 9.
void CRouteWalker::ChasePlayer() {
	if (!(this->owner->flags & eOBJECTFLAG_CHASES)) {
		this->state = STATE_END_CHASE;
		return;
	}
	this->owner->flags |= eOBJECTFLAG_INCHASE;
	if (!(this->owner->flags & eOBJECTFLAG_STAYS)) {
		this->owner->playerDistance = this->StepTowardTarget();
	}
}

// The state functions by state number (states 7, 8, 13 and 15 do not exist)

// Address: 0x000CBF90
// Status: matching
void CRouteWalker::EndChase() {
	this->owner->timer = 0;
	this->owner->flags &= ~eOBJECTFLAG_INCHASE;
	this->owner->flags &= ~eOBJECTFLAG_SAMEWAY;
	this->state = STATE_LOCATE_IN_GRAPH;
}

// Address: 0x000CBFC0
// Status: matching
void CRouteWalker::StartLeaving() {
	if (this->owner->flags & eOBJECTFLAG_HIDDEN) {
		this->owner->flags |= eOBJECTFLAG_OVER;
		this->state = STATE_LEAVE;
		return;
	}
	if (!this->owner->IsInRange(this->params->goneDistance)) {
		this->owner->flags |= eOBJECTFLAG_OVER;
		this->state = STATE_LEAVE;
		return;
	}
	this->owner->flags &= ~eOBJECTFLAG_LEAVES;
	this->state = STATE_LEAVE;
}

// Address: 0x000CCA40
// Status: matching
// State 12.
void CRouteWalker::Leave() {
	CMissionMember * node = this->owner->firstMember;
	if (!(this->owner->flags & eOBJECTFLAG_OVER)) {
		for (; node != NULL; node = node->next) {
			if (!(node->flags & eMEMBERFLAG_OUTOFVIEW)) {
				break;
			}
		}
		if (node == NULL) {
			this->owner->flags |= eOBJECTFLAG_OVER;
		}
		float limit = this->params->walkSpeed;
		if (this->owner->speed < limit + limit) {
			float step = this->params->accelStep;
			this->owner->speed = step + step + this->owner->speed;
			limit = this->params->walkSpeed;
			limit = limit + limit;
			if (limit < this->owner->speed) {
				this->owner->speed = limit;
			}
		}
		if (!this->WalkRoute()) {
			this->owner->flags |= eOBJECTFLAG_OVER;
			this->owner->speed = 0.0f;
		}
	}
}

// Address: 0x000CC020
// Status: matching
void CRouteWalker::WaitIdle() {
	if (++this->counter > this->params->idleFrames) {
		this->state = STATE_LOCATE_IN_GRAPH;
	}
}

// Address: 0x00216398
RouteWalkerState g_routeWalkerStates[16] = {
	&CRouteWalker::PlaceAtStart, &CRouteWalker::WaitForPlayer, &CRouteWalker::LocateInGraph, &CRouteWalker::SlowAndWait,
	&CRouteWalker::PatrolRoute, &CRouteWalker::WalkToTarget, &CRouteWalker::ApproachTarget, NULL,
	NULL, &CRouteWalker::ChasePlayer, &CRouteWalker::EndChase, &CRouteWalker::StartLeaving,
	&CRouteWalker::Leave, NULL, &CRouteWalker::WaitIdle, NULL
};

// Address: 0x000CCAE0
// Status: matching
// Moves one frame toward the owner's target: speeds up while it is far, near it takes the speed of the object
// ahead in the chain or of the player. Returns the distance left, or -1 when the step would leave the graph.
float CRouteWalker::StepTowardTarget() {
	D3DVECTOR * target = this->owner->target;
	D3DVECTOR direction;
	direction.x = target->x - this->position.x;
	direction.y = 0.0f;
	float * speed = &this->owner->speed;
	direction.z = target->z - this->position.z;
	float distance = direction.x * direction.x + direction.z * direction.z;
	distance = FSqrt(distance);
	float slowest;
	float nearLimit;
	if (this->owner->chainPrev != NULL) {
		slowest = this->owner->chainPrev->speed;
		nearLimit = this->params->followDistance;
	} else {
		slowest = FAbs(g_missionPlayer->playerSpeed);
		nearLimit = this->params->nearDistance;
	}
	if (distance < nearLimit) {
		if (distance < this->arriveLimit) {
			this->arriveLimit = this->params->leaveDistance;
			if (slowest > this->params->chaseSpeed) {
				*speed = this->params->chaseSpeed;
			} else {
				*speed = slowest;
			}
			if (distance < *speed) {
				*speed = distance;
			}
		} else {
			this->arriveLimit = this->params->arriveDistance;
			if (slowest < *speed) {
				*speed -= this->params->decelStep;
				if (*speed < slowest) {
					*speed = slowest;
				}
			}
		}
	} else {
		this->arriveLimit = this->params->arriveDistance;
		if (this->owner->flags & eOBJECTFLAG_CHASES) {
			this->RaiseSpeedToLimit(this->params->chaseSpeed);
		} else {
			this->RaiseSpeedToLimit(this->params->walkSpeed);
		}
	}
	if (*speed < 0.0f) {
		*speed = 0.0f;
	}
	if (this->owner->flags & eOBJECTFLAG_ATWALL) {
		g_missionGeometry->TurnToSide(&this->contactNormal.x, &this->owner->angles.x, 1);
	} else {
		g_missionGeometry->TurnTowards(&this->owner->angles.x, &direction, this->params->turnStep);
	}
	g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &direction.x);
	D3DVECTOR next;
	next.x = direction.x * *speed + this->position.x;
	next.y = this->owner->verticalSpeed + this->position.y;
	next.z = direction.z * *speed + this->position.z;
	int node = g_graphSearch->FindContainingBox(&next.x);
	if (node < 0) {
		return -1.0f;
	}
	this->lastGraphPosition = this->owner->position;
	this->owner->startNode = node;
	this->position = next;
	this->heading = direction;
	return distance - *speed;
}

// Address: 0x000CCD10
// Status: matching
// The move of StepTowardTarget toward the same point without the changes of speed
// except the rise to the limit.
void CRouteWalker::AccelerateTowardTarget() {
	D3DVECTOR * target = this->owner->target;
	D3DVECTOR direction;
	direction.x = target->x - this->position.x;
	direction.y = 0.0f;
	float * speed = &this->owner->speed;
	direction.z = target->z - this->position.z;
	this->RaiseSpeedToLimit(this->params->walkSpeed);
	if (this->owner->flags & eOBJECTFLAG_ATWALL) {
		g_missionGeometry->TurnToSide(&this->contactNormal.x, &this->owner->angles.x, 1);
	} else {
		g_missionGeometry->TurnTowards(&this->owner->angles.x, &direction, this->params->turnStep);
	}
	g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &direction.x);
	D3DVECTOR next;
	next.x = direction.x * *speed + this->position.x;
	next.y = this->owner->verticalSpeed + this->position.y;
	next.z = direction.z * *speed + this->position.z;
	this->position = next;
	this->heading = direction;
}

// Address: 0x000CCE00
// Status: matching
// Puts the object on the floor under its step, or lets it fall, and pushes it away from what it touches.
void CRouteWalker::PlaceOnFloor() {
	D3DVECTOR from;
	CMissionObject * owner = this->owner;
	if (owner->speed == 0.0f && owner->verticalSpeed == 0.0f && !(owner->flags & eOBJECTFLAG_INAIR)) {
		owner->angles.x = 0;
	} else {
		BOOL onGround = FALSE;
		if (this->floor.results.stageResultCnt > 0 || this->floor.results.objectResultCnt > 0) {
			SegmentHits probe;
			from = owner->position;
			from.y += 3.0f;
			D3DVECTOR to = this->position;
			to.y -= 1.0f;
			if (g_collisionManager.TraceSegment(&this->floor.results, &from, &to, &probe, eSURFACEMASK_ALL, -1)) {
				void * hit;
				if (g_collisionManager.NearestContact(&probe, &hit) == 0) {
					this->position = ((SegmentStageHit *)hit)->point;
					this->contactNormal = ((SegmentStageHit *)hit)->normal;
				} else {
					this->position = ((SegmentObjectHit *)hit)->point;
					this->contactNormal = ((SegmentObjectHit *)hit)->normal;
				}
				onGround = TRUE;
			}
		}
		this->owner->flags &= ~eOBJECTFLAG_ATWALL;
		if (this->around.results.stageResultCnt > 0) {
			this->PushAwayFromContacts();
		} else if (this->around.results.objectResultCnt > 0) {
			this->PushAwayFromContacts();
		}
		if (onGround) {
			vDiff(&this->owner->movement,&this->position, &this->owner->position);
			this->owner->verticalSpeed = this->owner->movement.y;
			this->owner->flags &= ~eOBJECTFLAG_INAIR;
		} else {
			if (this->owner->verticalSpeed > 0.0f) {
				this->owner->verticalSpeed = 0.0f;
			}
			this->owner->verticalSpeed -= this->params->fallStep;
			float limit = -this->params->maxFallSpeed;
			if (this->owner->verticalSpeed < limit) {
				this->owner->verticalSpeed = limit;
			}
			this->owner->angles.x = 0;
			this->owner->flags |= eOBJECTFLAG_INAIR;
		}
	}
	this->owner->position = this->position;
}

// Address: 0x000CC040
// Status: matching
// Walks toward the next point of the route; TRUE while the route goes on.
BOOL CRouteWalker::WalkRoute() {
	CMissionObject * owner = this->owner;
	RouteStep * route = owner->route;
	D3DVECTOR * target = route->point;
	if (route->node < 0) {
		return FALSE;
	}
	D3DVECTOR direction;
	direction.x = target->x - this->position.x;
	direction.y = 0.0f;
	direction.z = target->z - this->position.z;
	g_missionGeometry->TurnTowards(&owner->angles.x, &direction, this->params->turnStep);
	float distance = direction.x * direction.x + direction.z * direction.z;
	g_missionGeometry->DirectionFromAngles(&this->owner->angles.x, &direction.x);
	D3DVECTOR * position = &this->position;
	position->x += direction.x * owner->speed;
	position->y += this->owner->verticalSpeed;
	position->z += direction.z * owner->speed;
	this->heading = direction;
	if ((int)g_graphSearch->FindContainingBox(&this->owner->position.x) >= 0) {
		this->lastGraphPosition = this->owner->position;
	}
	if (owner->speed * owner->speed >= distance) {
		this->owner->startNode = route->node;
		this->owner->route = route->next;
		if (this->owner->route->node < 0) {
			owner->speed = 0.0f;
		}
		RouteStep * next = this->owner->route;
		if (next->kind == 4) {
			return FALSE;
		}
		if (next->next->node < 0) {
			return FALSE;
		}
	}
	return TRUE;
}

// Address: 0x000CC1A0
// Status: matching
// Joins the chain of the objects of its kind that stand in the same box of the
// graph: the one that is nearer to the player goes first.
void CRouteWalker::JoinChain() {
	CMissionObject * owner = this->owner;
	MissionObjectNode * node = g_missionPlayer->lists[owner->kind];
	if (node == NULL) {
		return;
	}
	while (node->object == owner
		|| (node->object->flags & (eOBJECTFLAG_INCHASE | eOBJECTFLAG_LEAVES | eOBJECTFLAG_STAYS | eOBJECTFLAG_CHASES | eOBJECTFLAG_WAITS))
		|| node->object->chainPrev != NULL || node->object->startNode != owner->startNode) {
		node = node->next;
		if (node == NULL) {
			return;
		}
	}
	float ownDistance = vDist(&owner->position, &g_missionPlayer->playerPosition);
	float otherDistance = vDist(&node->object->position, &g_missionPlayer->playerPosition);
	CMissionObject * first;
	CMissionObject * second;
	if (otherDistance >= ownDistance) {
		first = this->owner;
		second = node->object;
	} else {
		first = node->object;
		second = this->owner;
	}
	while (first->chainNext != NULL) {
		first = first->chainNext;
	}
	first->chainNext = second;
	second->chainPrev = first;
	second->target = &first->followPoint;
}

// Address: 0x000CC270
// Status: matching
// Queues the two collision queries of a frame, a box around the step of the
// object and a sphere around its position, unless it stands still on the ground.
void CRouteWalker::QueueCollisionQueries() {
	D3DVECTOR steps[2];
	CMissionObject * owner = this->owner;
	if (owner->speed == 0.0f && owner->verticalSpeed == 0.0f && !(owner->flags & eOBJECTFLAG_INAIR)) {
		this->floor.results.objectResultCnt = 0;
		this->floor.results.stageResultCnt = 0;
		this->around.results.objectResultCnt = 0;
		this->around.results.stageResultCnt = 0;
		return;
	}
	{
		steps[0] = owner->position;
		steps[0].y += 3.0f;
		steps[1] = this->position;
		steps[1].y -= 1.0f;
		g_collisionManager.PointsBounds(&this->floor.bounds, steps, 2);
		g_collisionManager.addQuery(&this->floor, -1);
	}
	{
		steps[0].x = 0.0f;
		steps[0].y = 7.0f;
		steps[0].z = 0.0f;
		TransformVertex(&this->center.x, &steps[0].x);
	}
	g_collisionManager.makeAABB(&this->around.bounds, &this->center, 1, this->radius);
	g_collisionManager.addQuery(&this->around, -1);
}

// Address: 0x000CC390
// Status: matching
// Pushes the object away from the stage and the objects that touch the sphere around it, by the average of
// their offsets.
void CRouteWalker::PushAwayFromContacts() {
	SegmentHits contacts;
	D3DVECTOR sum;
	if (g_collisionManager.TraceSphere(&this->around.results, &this->center, this->radius, &contacts, eSURFACEMASK_ALL, -1)) {
		UINT i;
		sum.x = 0.0f;
		sum.y = 0.0f;
		sum.z = 0.0f;
		SegmentStageHit * stage = contacts.stage;
		for (i = 0; i < contacts.stageCnt; i++, stage++) {
			vAdd(&sum, &stage->offset);
		}
		SegmentObjectHit * object = contacts.object;
		for (i = 0; i < contacts.objectCnt; i++, object++) {
			vAdd(&sum, &object->offset);
		}
		vProd(&sum, &sum, 1.0f / (float)(contacts.stageCnt + contacts.objectCnt));
		vAdd(&this->position, &sum);
		this->contactNormal = sum;
		this->owner->flags |= eOBJECTFLAG_ATWALL;
	}
}

// Address: 0x000CC4B0
// Status: matching
// Keep the final owner lookup before the limit adjustment: its lifetime across
// the params access preserves the original register allocation.
// Raises the speed of the object by a step toward the limit.
void CRouteWalker::RaiseSpeedToLimit(float limit) {
	if (this->owner->speed < limit) {
		this->owner->speed += this->params->accelStep;
		if (this->owner->speed > limit) {
			this->owner->speed = limit;
		}
	}
	CMissionObject * owner = this->owner;
	if (owner->chainPrev != NULL) {
		if (owner->flags & eOBJECTFLAG_INPLACE) {
			owner->speed = owner->chainPrev->speed;
			return;
		}
		owner->speed += this->params->accelStep;
		CMissionObject * current = this->owner;
		limit += this->params->catchUpSpeed;
		if (limit < current->speed) {
			current->speed = limit;
		}
	}
}

// Address: 0x000CC540
// Status: matching
// Notes whether the object faces the direction that the player moves in.
BOOL CRouteWalker::IsFacingPlayerDirection() {
	if (vDot(&g_missionPlayer->moveVector, &this->heading) > 0.85f) {
		this->owner->flags |= eOBJECTFLAG_SAMEWAY;
		return TRUE;
	}
	return FALSE;
}

// Stops the sound, if one is playing.
inline void CRouteWalker::stopSound() {
	if (this->handle != -1) {
		this->owner->StopSoundHandle(&this->handle);
	}
}

void CMissionComponent::DrawFreezeCam(unsigned phase) {
}

void CMissionComponent::LateUpdate() {
}

// Address: 0x000CC5E0
// Status: matching
// Symbol: ??_9@$BDE@AE
// The thunk of a pointer to the virtual member at offset 0x34 of the vtable, for the state table.

// Address: 0x000CC5F0
// Status: matching
// Symbol: ??_9@$BDI@AE
// The same for offset 0x38. Nothing calls it.

/* JSRF Decompilation: JSRF/Player/PlayerCollision.cpp
What the player touches: the searches for the ground, for rails and for lips, the sweeps of the body, the
queries for enemies, players, tags, talk characters and lock-on points, and the spraying.
*/

#include <string.h>
#include "PlayerCollision.hpp"
#include "../Stage/CPointRegistry.hpp" // RegisteredPoint, PointQuery
#include "../../MUSASHI/MMath.hpp"

float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vSub(D3DVECTOR * u, D3DVECTOR * v);

// Address: 0x000870B0
// Status: matching
// Finds the water at a point (from 5 above to 1 below it, in the frame of the angles) and keeps the point on its
// surface and its attribute.
void CPlayer::FindWater(D3DVECTOR * position, int * angles) {
	float up[3];
	float down[3];
	D3DVECTOR to;
	D3DVECTOR from;
	SegmentHits probe;
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(angles[1]);
	up[0] = 0.0f;
	up[1] = 5.0f;
	up[2] = 0.0f;
	TransformVertex(&from.x, up);
	down[0] = 0.0f;
	down[1] = -1.0f;
	down[2] = 0.0f;
	TransformVertex(&to.x, down);
	PopMatrix();
	if (g_collisionManager.TraceSegment(&this->stageQuery.results, &from, &to, &probe, eSURFACE_WATER, -1)) {
		void * hit;
		if (g_collisionManager.NearestContact(&probe, &hit)) {
			this->waterPoint = ((SegmentObjectHit *)hit)->point;
			this->waterAttribute = ((SegmentObjectHit *)hit)->attribute;
		} else {
			this->waterPoint = ((SegmentStageHit *)hit)->point;
			this->waterAttribute = ((SegmentStageHit *)hit)->attribute;
		}
		this->inWater = 1;
	}
}

// Address: 0x000871C0
// Status: matching
void CPlayer::AddStageQuery() {
	g_collisionManager.makeAABB(&this->stageQuery.bounds, &this->position, 1, this->stageQueryRadius);
	this->stageQuery.mask = eSURFACEMASK_FLOORS | eSURFACEMASK_WALLS | eSURFACE_STEP | eSURFACE_WATER | eSURFACE_RAILS;
	g_collisionManager.addQuery(&this->stageQuery, -1);
}

// Address: 0x00087200
// Status: matching
// Traces from from to position against the stage. On a hit it moves position to the point hit, takes the
// angles, the flags and the attribute of the surface, and returns TRUE.
BOOL CPlayer::HitStage(D3DVECTOR * position, int * angles, D3DVECTOR * from) {
	BOOL result = FALSE;
	SegmentHits probe;
	if (vDist(from, position) > 0.0f) {
		int mask = this->ignoreHalfpipe ? eSURFACEMASK_FLOORS & ~eSURFACE_HALFPIPE : eSURFACEMASK_FLOORS;
		if (g_collisionManager.TraceSegment(&this->stageQuery.results, from, position, &probe, mask, -1)) {
			void * hit;
			D3DVECTOR normal;
			D3DVECTOR point;
			UINT flags;
			UINT attribute;
			if (g_collisionManager.NearestContact(&probe, &hit)) {
				point = ((SegmentObjectHit *)hit)->point;
				normal = ((SegmentObjectHit *)hit)->normal;
				attribute = ((SegmentObjectHit *)hit)->attribute;
				flags = ((SegmentObjectHit *)hit)->flags;
				MakePlane((float *)&this->groundPlane, (float *)&((SegmentObjectHit *)hit)->vertices[3], (float *)&((SegmentObjectHit *)hit)->vertices[4], (float *)&((SegmentObjectHit *)hit)->vertices[5]);
			} else {
				point = ((SegmentStageHit *)hit)->point;
				normal = ((SegmentStageHit *)hit)->normal;
				attribute = ((SegmentStageHit *)hit)->attribute;
				flags = ((SegmentStageHit *)hit)->flags;
				MakePlane((float *)&this->groundPlane, (float *)&((SegmentStageHit *)hit)->vertices[0], (float *)&((SegmentStageHit *)hit)->vertices[1], (float *)&((SegmentStageHit *)hit)->vertices[2]);
			}
			if (flags & eSURFACE_SLIDE) {
				this->slopeAngle = 0;
				this->slideSlopeAngle = this->SlopeAngle(angles[1], &normal);
				this->angleFromUp = 0;
				angles[0] = 0;
				angles[2] = 0;
			} else {
				this->slopeAngle = this->SlopeAngle(angles[1], &normal);
				this->slideSlopeAngle = 0;
				this->angleFromUp = this->AngleFromUp(&normal);
				angles[0] = this->Pitch(&normal);
				angles[2] = this->Roll(&normal);
			}
			this->downHeading = this->DownHeading(angles);
			this->surfaceFlags = flags;
			this->stageAttribute = attribute;
			*position = point;
			result = TRUE;
		}
	}
	return result;
}

// Address: 0x000873F0
// Status: matching
void CPlayer::AddGroundStageQuery() {
	g_collisionManager.makeAABB(&this->stageQuery.bounds, &this->position, 1, this->stageQueryRadius);
	this->stageQuery.mask = eSURFACEMASK_FLOORS | eSURFACEMASK_WALLS | eSURFACE_WATER | eSURFACE_RAILS;
	g_collisionManager.addQuery(&this->stageQuery, -1);
}

// Address: 0x00087430
// Status: matching
// Takes the side of the rail the player grinds on, whether it gives the bonus of a point rail, and its flags.
void CPlayer::TakeRailSide() {
	D3DVECTOR from;
	D3DVECTOR to;
	D3DVECTOR d;
	if (this->railBackwards) {
		this->PathPoint(&from, this->railPath->nodes, this->railSegment, this->railPath->nodeCnt);
		this->PathPoint(&to, this->railPath->nodes, this->railSegment - 1, this->railPath->nodeCnt);
		vDiff(&d, &to, &from);
	} else {
		this->PathPoint(&from, this->railPath->nodes, this->railSegment - 1, this->railPath->nodeCnt);
		this->PathPoint(&to, this->railPath->nodes, this->railSegment, this->railPath->nodeCnt);
		vDiff(&d, &to, &from);
	}
	int angle = ATan(d.x, d.z);
	this->railSide = AngleDiff(angle, this->angles[1]) < 0;
	if (this->railPath->flags & eGRINDPATH_POINT) {
		this->hasPointRailBonus = TRUE;
	} else {
		this->hasPointRailBonus = FALSE;
	}
	this->railFlags = this->railPath->flags;
}

// Address: 0x00087530
// Status: matching
// As TakeRailSide, for a rail of an object.
void CPlayer::TakeObjectRailSide() {
	D3DVECTOR from;
	D3DVECTOR to;
	D3DVECTOR d;
	if (this->railBackwards) {
		this->PathPoint(&from, this->railObjectPath->nodes[0], this->railSegment, this->railObjectPath->nodeCnt);
		this->PathPoint(&to, this->railObjectPath->nodes[0], this->railSegment - 1, this->railObjectPath->nodeCnt);
		vDiff(&d, &to, &from);
	} else {
		this->PathPoint(&from, this->railObjectPath->nodes[0], this->railSegment - 1, this->railObjectPath->nodeCnt);
		this->PathPoint(&to, this->railObjectPath->nodes[0], this->railSegment, this->railObjectPath->nodeCnt);
		vDiff(&d, &to, &from);
	}
	int angle = ATan(d.x, d.z);
	this->railSide = AngleDiff(angle, this->angles[1]) < 0;
	if (this->railObjectPath->flags & eGRINDPATH_POINT) {
		this->hasPointRailBonus = TRUE;
	} else {
		this->hasPointRailBonus = FALSE;
	}
	this->railFlags = this->railObjectPath->flags;
}

// Address: 0x00087630
// Status: matching
void CPlayer::AddStageQueries() {
	g_collisionManager.makeAABB(&this->stageQuery.bounds, &this->position, 1, this->stageQueryRadius);
	this->stageQuery.mask = eSURFACEMASK_FLOORS | eSURFACEMASK_WALLS | eSURFACE_WATER | eSURFACE_RAILS;
	g_collisionManager.addQuery(&this->stageQuery, -1);
	if (this->lipQueryOn) {
		g_collisionManager.makeAABB(&this->lipQuery.bounds, &this->lipPoint, 1, this->stageQueryRadius);
		this->lipQuery.mask = eSURFACEMASK_FLOORS | eSURFACEMASK_WALLS | eSURFACE_WATER | eSURFACE_RAILS;
		g_collisionManager.addQuery(&this->lipQuery, -1);
	}
}

// Address: 0x000876C0
// Status: matching
// Looks for a rail near the segment from `from` to point and takes the nearest: its point, rail and
// segment, and the way along it.
BOOL CPlayer::FindRail(D3DVECTOR * point, D3DVECTOR * from, BOOL wantsHandplant) {
	float forward[3];
	D3DVECTOR dir;
	GrindPathHits hits;
	D3DVECTOR segment[2];
	PushIdentityMatrix();
	RotateY(this->lipHeading);
	forward[0] = 0.0f;
	forward[1] = 0.0f;
	forward[2] = 1.0f;
	if (!(this->speedForwards >= 0.0f)) {
		forward[2] = -1.0f;
	}
	TransformNormal(&dir.x, forward);
	dir.y = 0.0f;
	PopMatrix();
	UINT mask = wantsHandplant ? eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_RAILBACKS | eFINDRAILS_LIPS
	                           : eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_RAILBACKS;
	if ((vDist(from, point) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, from, point, this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0, mask, -1)) ||   // a defect: segment is never set
	    (vDist(&segment[0], &segment[1]) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, &segment[0], &segment[1], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0, mask, -1))) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->railPath = hits.stage[i].path;
				this->railSegment = hits.stage[i].segment;
				this->railT = hits.stage[i].t;
				if (this->speedForwards >= 0.0f) {
					this->railBackwards = hits.stage[i].backwards;
				} else {
					this->railBackwards = hits.stage[i].backwards == FALSE;
				}
				this->TakeRailSide();
				found = TRUE;
				this->railOnStage = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->railObjectPath = hits.object[i].rail;
					this->railSegment = hits.object[i].segment;
					this->railT = hits.object[i].t;
					if (this->speedForwards >= 0.0f) {
						this->railBackwards = hits.object[i].backwards;
					} else {
						this->railBackwards = hits.object[i].backwards == FALSE;
					}
					this->TakeObjectRailSide();
					this->railObjectId = hits.object[i].id;
					this->railOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x000879D0
// Status: matching
// As FindRail for the lips of halfpipes.
BOOL CPlayer::FindLip(D3DVECTOR * point, D3DVECTOR * from) {
	float forward[3];
	D3DVECTOR dir;
	GrindPathHits hits;
	D3DVECTOR segment[2];
	PushIdentityMatrix();
	RotateY(this->lipHeading);
	forward[0] = 0.0f;
	forward[1] = 0.0f;
	forward[2] = 1.0f;
	if (!(this->speedForwards >= 0.0f)) {
		forward[2] = -1.0f;
	}
	TransformNormal(&dir.x, forward);
	dir.y = 0.0f;
	PopMatrix();
	if ((vDist(from, point) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, from, point, this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS, -1)) ||   // as in FindRail, segment is never set
	    (vDist(&segment[0], &segment[1]) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, &segment[0], &segment[1], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS, -1))) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->lipPath = hits.stage[i].path;
				this->lipSegment = hits.stage[i].segment;
				this->lipT = hits.stage[i].t;
				if (this->speedForwards >= 0.0f) {
					this->lipBackwards = hits.stage[i].backwards;
				} else {
					this->lipBackwards = hits.stage[i].backwards == FALSE;
				}
				this->lipOnStage = TRUE;
				found = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->lipObjectPath = hits.object[i].rail;
					this->lipSegment = hits.object[i].segment;
					this->lipT = hits.object[i].t;
					if (this->speedForwards >= 0.0f) {
						this->lipBackwards = hits.object[i].backwards;
					} else {
						this->lipBackwards = hits.object[i].backwards == FALSE;
					}
					this->lipObjectId = hits.object[i].id;
					this->lipOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00087C70
// Status: matching
// Looks for the lip of a halfpipe at the player's side: on the segment from `from` to probePoints[14], then on
// the one between probePoints[15] and [16].
BOOL CPlayer::FindSideLip(D3DVECTOR * from, D3DVECTOR * point, int * angles) {
	D3DVECTOR dir;
	GrindPathHits hits;
	D3DVECTOR points[3];
	PushIdentityMatrix();
	TranslateCoord(&point->x);
	TransformVertex(&points[0].x, &this->probePoints[14].x);
	TransformVertex(&points[1].x, &this->probePoints[15].x);
	TransformVertex(&points[2].x, &this->probePoints[16].x);
	PopMatrix();
	if (vDist(from, &points[0]) > 0.0f &&
	    g_collisionManager.FindRails(&this->stageQuery.results, from, &points[0], this->stats->move[this->invincible].railSearchRadius, &hits, NULL, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_LIPS, -1)) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->lipPath = hits.stage[i].path;
				this->lipSegment = hits.stage[i].segment;
				this->lipT = hits.stage[i].t;
				this->lipBackwards = hits.stage[i].backwards;
				this->lipOnStage = TRUE;
				found = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->lipObjectPath = hits.object[i].rail;
					this->lipSegment = hits.object[i].segment;
					this->lipT = hits.object[i].t;
					this->lipBackwards = hits.object[i].backwards;
					this->lipObjectId = hits.object[i].id;
					this->lipOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	vDiff(&dir, &points[0], from);
	vNormalized(&dir, &dir);
	if (g_collisionManager.FindRails(&this->stageQuery.results, &points[1], &points[2], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_LIPS, -1)) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->lipPath = hits.stage[i].path;
				this->lipSegment = hits.stage[i].segment;
				this->lipT = hits.stage[i].t;
				this->lipBackwards = hits.stage[i].backwards;
				this->lipOnStage = TRUE;
				found = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->lipObjectPath = hits.object[i].rail;
					this->lipSegment = hits.object[i].segment;
					this->lipT = hits.object[i].t;
					this->lipBackwards = hits.object[i].backwards;
					this->lipObjectId = hits.object[i].id;
					this->lipOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00087FE0
// Status: matching
// As HitStage, with a mask of its own.
BOOL CPlayer::HitStageDefault(D3DVECTOR * position, int * angles, D3DVECTOR * from) {
	BOOL result = FALSE;
	SegmentHits probe;
	if (vDist(from, position) > 0.0f &&
	    g_collisionManager.TraceSegment(&this->stageQuery.results, from, position, &probe, eSURFACEMASK_FLOORS, -1)) {
		void * hit;
		D3DVECTOR normal;
		D3DVECTOR point;
		UINT flags;
		UINT attribute;
		if (g_collisionManager.NearestContact(&probe, &hit)) {
			point = ((SegmentObjectHit *)hit)->point;
			normal = ((SegmentObjectHit *)hit)->normal;
			attribute = ((SegmentObjectHit *)hit)->attribute;
			flags = ((SegmentObjectHit *)hit)->flags;
			MakePlane((float *)&this->groundPlane, (float *)&((SegmentObjectHit *)hit)->vertices[3], (float *)&((SegmentObjectHit *)hit)->vertices[4], (float *)&((SegmentObjectHit *)hit)->vertices[5]);
		} else {
			point = ((SegmentStageHit *)hit)->point;
			normal = ((SegmentStageHit *)hit)->normal;
			attribute = ((SegmentStageHit *)hit)->attribute;
			flags = ((SegmentStageHit *)hit)->flags;
			MakePlane((float *)&this->groundPlane, (float *)&((SegmentStageHit *)hit)->vertices[0], (float *)&((SegmentStageHit *)hit)->vertices[1], (float *)&((SegmentStageHit *)hit)->vertices[2]);
		}
		if (flags & eSURFACE_SLIDE) {
			this->slopeAngle = 0;
			this->slideSlopeAngle = this->SlopeAngle(angles[1], &normal);
			this->angleFromUp = 0;
			angles[0] = 0;
			angles[2] = 0;
		} else {
			this->slopeAngle = this->SlopeAngle(angles[1], &normal);
			this->slideSlopeAngle = 0;
			this->angleFromUp = this->AngleFromUp(&normal);
			angles[0] = this->Pitch(&normal);
			angles[2] = this->Roll(&normal);
		}
		this->downHeading = this->DownHeading(angles);
		this->surfaceFlags = flags;
		this->stageAttribute = attribute;
		*position = point;
		result = TRUE;
	}
	return result;
}

// Address: 0x000881C0
// Status: matching
// Maps p from triangle a to triangle b by its coordinates along the edges, and returns the way
// from p to the mapped point.
void CPlayer::MapBetweenTriangles(D3DVECTOR * out, D3DVECTOR * a, D3DVECTOR * b, D3DVECTOR * p) {
	D3DVECTOR d;
	D3DVECTOR e1;
	D3DVECTOR e2;
	D3DVECTOR f1;
	D3DVECTOR f2;
	D3DVECTOR q;
	float det;
	float inv;
	float u;
	float v;
	e1.x = a[1].x - a[0].x;
	e1.y = a[1].y - a[0].y;
	e1.z = a[1].z - a[0].z;
	e2.x = a[2].x - a[0].x;
	e2.y = a[2].y - a[0].y;
	e2.z = a[2].z - a[0].z;
	d.x = p->x - a[0].x;
	d.y = p->y - a[0].y;
	d.z = p->z - a[0].z;
	det = e2.z * e1.x - e2.x * e1.z;
	if (ABS(det) > 1.0f) {
		inv = 1.0f / det;
		u = (d.x * e2.z - d.z * e2.x) * inv;
		v = (d.z * e1.x - d.x * e1.z) * inv;
	} else {
		det = e2.y * e1.x - e2.x * e1.y;
		if (ABS(det) > 1.0f) {
			inv = 1.0f / det;
			u = (d.x * e2.y - d.y * e2.x) * inv;
			v = (d.y * e1.x - d.x * e1.y) * inv;
		} else {
			det = e2.z * e1.y - e2.y * e1.z;
			if (ABS(det) > 1.0f) {
				inv = 1.0f / det;
				u = (d.y * e2.z - d.z * e2.y) * inv;
				v = (d.z * e1.y - d.y * e1.z) * inv;
			}   // a defect: u and v stay unset for a triangle too small in all three
		}
	}
	f1.x = b[1].x - b[0].x;
	f1.y = b[1].y - b[0].y;
	f1.z = b[1].z - b[0].z;
	f2.x = b[2].x - b[0].x;
	f2.y = b[2].y - b[0].y;
	f2.z = b[2].z - b[0].z;
	q.x = f1.x * u + f2.x * v + b[0].x;
	q.y = f1.y * u + f2.y * v + b[0].y;
	q.z = f1.z * u + f2.z * v + b[0].z;
	out->x = q.x - p->x;
	out->y = q.y - p->y;
	out->z = q.z - p->z;
}

// Address: 0x00088400
// Status: matching
// The turn between the (horizontal) directions of two triangles, seen in the
// frame of the angles.
int CPlayer::TriangleTurn(D3DVECTOR * a, D3DVECTOR * b, int * angles) {
	D3DVECTOR rb;
	D3DVECTOR ra;
	float da[3];
	float db[3];
	da[0] = (a[1].x - a[0].x) + (a[2].x - a[0].x);
	da[1] = (a[1].y - a[0].y) + (a[2].y - a[0].y);
	da[2] = (a[1].z - a[0].z) + (a[2].z - a[0].z);
	db[0] = (b[1].x - b[0].x) + (b[2].x - b[0].x);
	db[1] = (b[1].y - b[0].y) + (b[2].y - b[0].y);
	db[2] = (b[1].z - b[0].z) + (b[2].z - b[0].z);
	PushIdentityMatrix();
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(0x8000);
	TransposeMatrix();
	TransformNormal(&ra.x, da);
	TransformNormal(&rb.x, db);
	PopMatrix();
	ra.y = 0.0f;
	rb.y = 0.0f;
	if (vNorm(&ra) > 0.001f && vNorm(&rb) > 0.001f) {
		return AngleDiff(xyToAngle(-ra.x, -ra.z), xyToAngle(-rb.x, -rb.z));
	}
	return 0;
}

// Address: 0x00088550
// Status: matching
// Drops the contacts whose normal is too short or more than 80 degrees from up. Returns the new count.
UINT CPlayer::DropSteepContacts(CollisionContact * contacts, UINT count) {
	D3DVECTOR up;
	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	for (UINT i = 0; i < count; i++) {
		if (vNorm(&contacts[i].plane.normal) > 0.1f) {
			D3DVECTOR n;
			n.x = contacts[i].plane.normal.x;
			n.y = contacts[i].plane.normal.y;
			n.z = contacts[i].plane.normal.z;
			vNormalized(&n, &n);
			if (vDot(&n, &up) > 0.17365) {
				continue;
			}
		}
		// a defect: it reads one contact past the end, and the one moved to i is not looked at
		for (UINT j = i; j < count; j++) {
			contacts[j] = contacts[j + 1];
		}
		count--;
	}
	return count;
}

// Address: 0x00088620
// Status: matching
// Sweeps a sphere from `from` to `to` and gathers what it touches in contacts, at most 20. A triangle joins
// the contact whose plane it shares, or makes a new one; objects are skipped while skating to a target. A
// contact wholly behind another goes. Of two behind each other the ceiling goes, else the one that faces the
// sweep less (the deeper one when there is hardly any sweep). Returns the new count.
UINT CPlayer::SweepSphere(D3DVECTOR * from, D3DVECTOR * to, D3DVECTOR * ref, CollisionContact * contacts, UINT count, UINT mask, float radius) {
	SegmentHits hits;
	UINT j;
	CollisionPlane plane;
	if (g_collisionManager.TraceSweptSphere(&this->stageQuery.results, from, to, radius, &hits, mask, ref, -1)) {
		SegmentStageHit * stage = hits.stage;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (stage[i].distance > 0.0f) {
				MakePlane((float *)&plane, (float *)&stage[i].vertices[0], (float *)&stage[i].vertices[1], (float *)&stage[i].vertices[2]);
				for (j = 0; j < count; j++) {
					if (this->IsSamePlane(&contacts[j].plane, &plane, stage[i].vertices)) {
						for (UINT k = 0; k < 3; k++) {
							UINT used = contacts[j].pointCount;
							UINT m;
							for (m = 0; m < contacts[j].pointCount; m++) {
								if (contacts[j].points[m].x == stage[i].vertices[k].x &&
								    contacts[j].points[m].y == stage[i].vertices[k].y &&
								    contacts[j].points[m].z == stage[i].vertices[k].z) {
									break;
								}
							}
							if (m >= used && used < 20) {
								contacts[j].points[used] = stage[i].vertices[k];
								contacts[j].pointCount++;
							}
						}
						if (contacts[j].depth < stage[i].distance) {
							contacts[j].depth = stage[i].distance;
						}
						break;
					}
				}
				if (j == count && count < 20) {
					contacts[count].plane = plane;
					contacts[count].depth = stage[i].distance;
					contacts[count].flags = stage[i].flags;
					contacts[count].attribute = stage[i].attribute;
					contacts[count].points[0] = stage[i].vertices[0];
					contacts[count].points[1] = stage[i].vertices[1];
					contacts[count].points[2] = stage[i].vertices[2];
					contacts[count].pointCount = 3;
					contacts[count].madeBySphere = 1;
					count++;
				}
			}
		}
		if (!this->IsSkatingToTarget()) {
			SegmentObjectHit * objects = hits.object;
			for (i = 0; i < hits.objectCnt; i++) {
				if (objects[i].distance > 0.0f) {
					MakePlane((float *)&plane, (float *)&objects[i].vertices[3], (float *)&objects[i].vertices[4], (float *)&objects[i].vertices[5]);
				for (j = 0; j < count; j++) {
						if (this->IsSamePlane(&contacts[j].plane, &plane, &objects[i].vertices[3])) {
							for (UINT k = 0; k < 3; k++) {
								UINT used = contacts[j].pointCount;
								UINT m;
								for (m = 0; m < contacts[j].pointCount; m++) {
									if (contacts[j].points[m].x == objects[i].vertices[k + 3].x &&
									    contacts[j].points[m].y == objects[i].vertices[k + 3].y &&
									    contacts[j].points[m].z == objects[i].vertices[k + 3].z) {
										break;
									}
								}
								if (m >= used && used < 20) {
									contacts[j].points[used] = objects[i].vertices[k + 3];
									contacts[j].pointCount++;
								}
							}
							if (contacts[j].depth < objects[i].distance) {
								contacts[j].depth = objects[i].distance;
							}
							break;
						}
					}
					if (j == count && count < 20) {
						contacts[count].plane = plane;
						contacts[count].depth = objects[i].distance;
						contacts[count].flags = objects[i].flags;
						contacts[count].attribute = objects[i].attribute;
						contacts[count].points[0] = objects[i].vertices[3];
						contacts[count].points[1] = objects[i].vertices[4];
						contacts[count].points[2] = objects[i].vertices[5];
						contacts[count].pointCount = 3;
						contacts[count].madeBySphere = 1;
						count++;
					}
				}
			}
		}
	}
	UINT i;
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (this->AllBehindPlane(&contacts[i].plane, contacts[j].points, contacts[j].pointCount)) {
				if (!this->AllBehindPlane(&contacts[j].plane, contacts[i].points, contacts[i].pointCount)) {
					count--;
					for (UINT n = j; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				}
			} else if (this->AllBehindPlane(&contacts[j].plane, contacts[i].points, contacts[i].pointCount)) {
				count--;
				for (UINT n = i; n < count; n++) {
					contacts[n] = contacts[n + 1];
				}
				i--;
				break;
			}
		}
	}
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (this->AllBehindPlane(&contacts[i].plane, contacts[j].points, contacts[j].pointCount) &&
			    this->AllBehindPlane(&contacts[j].plane, contacts[i].points, contacts[i].pointCount)) {
				if ((contacts[i].flags & eSURFACE_CEILING) && !(contacts[j].flags & eSURFACE_CEILING)) {
					count--;
					for (UINT n = i; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				} else if ((contacts[j].flags & eSURFACE_CEILING) && !(contacts[i].flags & eSURFACE_CEILING)) {
					count--;
					for (UINT n = j; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				} else {
					D3DVECTOR d;
					UINT k = j;
					vDiff(&d, to, from);
					if (vNorm(&d) < 0.005f) {
						if (!(contacts[i].depth < contacts[j].depth)) {
							k = i;
						}
					} else {
						vNormalized(&d, &d);
						float a = vDot(&d, &contacts[i].plane.normal);
						if (!(vDot(&d, &contacts[j].plane.normal) > a)) {
							k = i;
						}
					}
					count--;
					for (UINT n = k; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
				}
				i--;
				break;
			}
		}
	}
	return count;
}

// Address: 0x00088F30
// Status: matching
// SweepSphere for the five body points, swept from to[n] back to from[n]: takes the triangles more than radius
// away from to[n], with a negative depth. Contacts that SweepSphere made (madeBySphere) are not weighed against
// each other again. Returns the new count.
UINT CPlayer::SweepBody(D3DVECTOR * from, D3DVECTOR * to, CollisionContact * contacts, UINT count, UINT mask, float radius) {
	SegmentHits hits;
	UINT j;
	CollisionPlane plane;
	for (UINT n = 0; n < 5; n++) {
		if (g_collisionManager.TraceSweptSphere(&this->stageQuery.results, &to[n], &from[n], radius, &hits, mask, 0, -1)) {
			SegmentStageHit * stage = hits.stage;
			UINT i;
			for (i = 0; i < hits.stageCnt; i++) {
				MakePlane((float *)&plane, (float *)&stage[i].vertices[0], (float *)&stage[i].vertices[1], (float *)&stage[i].vertices[2]);
				float depth = radius - DistanceToPlane(NULL, (float *)&to[n], (float *)&plane);
				if (depth < 0.0f) {
					for (j = 0; j < count; j++) {
						if (this->IsSamePlane(&contacts[j].plane, &plane, stage[i].vertices)) {
							// a defect: this is the record behind the last contact, not contacts[j]
							if (contacts[count].madeBySphere == 0) {
								for (UINT k = 0; k < 3; k++) {
									UINT used = contacts[j].pointCount;
									UINT m;
									for (m = 0; m < contacts[j].pointCount; m++) {
										if (contacts[j].points[m].x == stage[i].vertices[k].x &&
										    contacts[j].points[m].y == stage[i].vertices[k].y &&
										    contacts[j].points[m].z == stage[i].vertices[k].z) {
											break;
										}
									}
									if (m >= used && used < 20) {
										contacts[j].points[used] = stage[i].vertices[k];
										contacts[j].pointCount++;
									}
								}
								if (contacts[j].depth < depth) {
									contacts[j].depth = depth;
								}
							}
							break;
						}
					}
					if (j == count && count < 20) {
						contacts[count].plane = plane;
						contacts[count].depth = depth;
						contacts[count].flags = stage[i].flags;
						contacts[count].attribute = stage[i].attribute;
						contacts[count].points[0] = stage[i].vertices[0];
						contacts[count].points[1] = stage[i].vertices[1];
						contacts[count].points[2] = stage[i].vertices[2];
						contacts[count].madeBySphere = 0;
						contacts[count].pointCount = 3;
						count++;
					}
				}
			}
			if (!this->IsSkatingToTarget()) {
				SegmentObjectHit * objects = hits.object;
				for (i = 0; i < hits.objectCnt; i++) {
					MakePlane((float *)&plane, (float *)&objects[i].vertices[3], (float *)&objects[i].vertices[4], (float *)&objects[i].vertices[5]);
					float depth = radius - DistanceToPlane(NULL, (float *)&to[n], (float *)&plane);
					if (depth < 0.0f) {
						for (j = 0; j < count; j++) {
							if (this->IsSamePlane(&contacts[j].plane, &plane, &objects[i].vertices[3])) {
								if (contacts[count].madeBySphere == 0) {   // as above
									for (UINT k = 0; k < 3; k++) {
										UINT used = contacts[j].pointCount;
										UINT m;
										for (m = 0; m < contacts[j].pointCount; m++) {
											if (contacts[j].points[m].x == objects[i].vertices[k + 3].x &&
											    contacts[j].points[m].y == objects[i].vertices[k + 3].y &&
											    contacts[j].points[m].z == objects[i].vertices[k + 3].z) {
												break;
											}
										}
										if (m >= used && used < 20) {
											contacts[j].points[used] = objects[i].vertices[k + 3];
											contacts[j].pointCount++;
										}
									}
									if (contacts[j].depth < depth) {
										contacts[j].depth = depth;
									}
								}
								break;
							}
						}
						if (j == count && count < 20) {
							contacts[count].depth = depth;
							contacts[count].plane = plane;
							contacts[count].flags = objects[i].flags;
							contacts[count].attribute = objects[i].attribute;
							contacts[count].points[0] = objects[i].vertices[3];
							contacts[count].points[1] = objects[i].vertices[4];
							contacts[count].points[2] = objects[i].vertices[5];
							contacts[count].madeBySphere = 0;
							contacts[count].pointCount = 3;
							count++;
						}
					}
				}
			}
		}
	}
	UINT i;
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (contacts[i].madeBySphere != 0) {
				if (contacts[j].madeBySphere == 0 &&
				    this->AllBehindPlane(&contacts[i].plane, contacts[j].points, contacts[j].pointCount)) {
					count--;
					for (UINT n = j; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				}
			} else if (this->AllBehindPlane(&contacts[i].plane, contacts[j].points, contacts[j].pointCount)) {
				if (!this->AllBehindPlane(&contacts[j].plane, contacts[i].points, contacts[i].pointCount)) {
					count--;
					for (UINT n = j; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				}
			} else if (this->AllBehindPlane(&contacts[j].plane, contacts[i].points, contacts[i].pointCount)) {
				count--;
				for (UINT n = i; n < count; n++) {
					contacts[n] = contacts[n + 1];
				}
				i--;
				break;
			}
		}
	}
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (contacts[i].madeBySphere == 0 &&
			    this->AllBehindPlane(&contacts[i].plane, contacts[j].points, contacts[j].pointCount)) {
				if ((contacts[i].flags & eSURFACE_CEILING) && !(contacts[j].flags & eSURFACE_CEILING)) {
					count--;
					for (UINT n = i; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				} else if ((contacts[j].flags & eSURFACE_CEILING) && !(contacts[i].flags & eSURFACE_CEILING)) {
					count--;
					for (UINT n = j; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
					i--;
					break;
				} else {
					D3DVECTOR d;
					UINT k;
					vDiff(&d, to, from);
					if (vNorm(&d) < 0.005f) {
						if (!(contacts[i].depth < contacts[j].depth)) {
							k = i;
						} else {
							k = j;
						}
					} else {
						vNormalized(&d, &d);
						float a = vDot(&d, &contacts[i].plane.normal);
						if (!(vDot(&d, &contacts[j].plane.normal) > a)) {
							k = i;
						} else {
							k = j;
						}
					}
					count--;
					for (UINT n = k; n < count; n++) {
						contacts[n] = contacts[n + 1];
					}
				}
				i--;
				break;
			}
		}
	}
	return count;
}

// Address: 0x00089950
// Status: matching
// The push out of the contacts (by their count), seen through the plane
// frame when one is given.
void CPlayer::PushOut(D3DVECTOR * out, CollisionContact * contacts, UINT count, CollisionPlane * plane) {
	D3DVECTOR push;
	D3DVECTOR zero;
	D3DVECTOR copy;
	D3DVECTOR b;
	D3DVECTOR a;
	switch (count) {
	case 0:
		return;
	case 1:
		this->ContactPush(&push, contacts);
		break;
	case 2:
		this->PushOut2(&push, contacts);
		break;
	case 3:
		this->PushOut3(&push, contacts);
		break;
	default:
		this->SumPushes(&push, contacts, count);
		break;
	}
	if (plane != NULL) {
		zero.x = 0.0f;
		zero.y = 0.0f;
		zero.z = 0.0f;
		copy = push;
		DistanceToPlane((float *)&a, (float *)&zero, (float *)plane);
		DistanceToPlane((float *)&b, (float *)&copy, (float *)plane);
		push.x = b.x - a.x;
		push.y = b.y - a.y;
		push.z = b.z - a.z;
	}
	*out = push;
}

// Address: 0x00089A60
// Status: matching
// Places the player's cylinder collider and queues its query.
void CPlayer::QueueCylinder() {
	PushMatrix();
	TranslateCoord(&this->position.x);
	RotateX(this->drawAngles[0]);
	RotateZ(this->drawAngles[2]);
	RotateY(this->drawAngles[1] + 0x8000);
	g_collisionManager.TransformCylinderCollider(this->colliderCylinder1, this->colliderCylinderTemplate);
	g_collisionManager.addColliderCylinderQuery(&this->cylinderQuery);
	PopMatrix();
}

// Address: 0x00089AD0
// Status: matching
// The kind of the last contact with an enemy or a manikin, by the part of the player it touches: left gives
// 4, right 5, any other 1; no contact gives 0.
UINT CPlayer::EnemyContactKind() {
	UINT mask = 0;
	ColliderResult * contact = this->sphereQuery.results;
	if (contact != NULL) {
		do {
			if ((contact->otherType == eCOLLIDERTYPE_ENEMY || contact->otherType == eCOLLIDERTYPE_MANIKIN) && contact->otherCondition != 2) {
				mask = 1 << contact->selfPart;   // a defect: set, not added, so the tests for two parts never hold
			}
			contact = contact->next;
		} while (contact != NULL);
		if (mask != 0) {
			if (mask == 1 << ePLAYERPART_LEFT) {
				return ePLAYERBUMP_LEFT;
			}
			if (mask == 1 << ePLAYERPART_RIGHT) {
				return ePLAYERBUMP_RIGHT;
			}
			if (mask == ((1 << ePLAYERPART_FRONT) | (1 << ePLAYERPART_LEFT))) {
				return ePLAYERBUMP_FRONTLEFT;
			}
			if (mask == ((1 << ePLAYERPART_FRONT) | (1 << ePLAYERPART_RIGHT))) {
				return ePLAYERBUMP_FRONTRIGHT;
			}
			if (mask == ((1 << ePLAYERPART_REAR) | (1 << ePLAYERPART_LEFT))) {
				return ePLAYERBUMP_REARLEFT;
			}
			return mask == ((1 << ePLAYERPART_REAR) | (1 << ePLAYERPART_RIGHT)) ? ePLAYERBUMP_REARRIGHT : ePLAYERBUMP_FRONTORREAR;
		}
	}
	return ePLAYERBUMP_NONE;
}

// Address: 0x00089B50
// Status: matching
// Whether the cylinder touches an enemy or a manikin.
BOOL CPlayer::CylinderTouchesEnemy() {
	ColliderResult * contact;
	for (contact = this->cylinderQuery.results; contact != NULL; contact = contact->next) {
		if ((contact->otherType == eCOLLIDERTYPE_ENEMY || contact->otherType == eCOLLIDERTYPE_MANIKIN) && contact->otherCondition != 2) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00089B90
// Status: matching
// As EnemyContactKind, for the contacts with players.
UINT CPlayer::PlayerContactKind() {
	UINT mask = 0;
	ColliderResult * contact = this->sphereQuery.results;
	if (contact != NULL) {
		do {
			if (contact->otherType == eCOLLIDERTYPE_PLAYER) {
				mask = 1 << contact->selfPart;   // as in EnemyContactKind
			}
			contact = contact->next;
		} while (contact != NULL);
		if (mask != 0) {
			if (mask == 1 << ePLAYERPART_LEFT) {
				return ePLAYERBUMP_LEFT;
			}
			if (mask == 1 << ePLAYERPART_RIGHT) {
				return ePLAYERBUMP_RIGHT;
			}
			if (mask == ((1 << ePLAYERPART_FRONT) | (1 << ePLAYERPART_LEFT))) {
				return ePLAYERBUMP_FRONTLEFT;
			}
			if (mask == ((1 << ePLAYERPART_FRONT) | (1 << ePLAYERPART_RIGHT))) {
				return ePLAYERBUMP_FRONTRIGHT;
			}
			if (mask == ((1 << ePLAYERPART_REAR) | (1 << ePLAYERPART_LEFT))) {
				return ePLAYERBUMP_REARLEFT;
			}
			return mask == ((1 << ePLAYERPART_REAR) | (1 << ePLAYERPART_RIGHT)) ? ePLAYERBUMP_REARRIGHT : ePLAYERBUMP_FRONTORREAR;
		}
	}
	return ePLAYERBUMP_NONE;
}

// Address: 0x00089C10
// Status: matching
// Asks which tag the player stands in.
void CPlayer::QueueTagLookup() {
	this->tagQuery.position.x = this->position.x;
	this->tagQuery.position.y = this->position.y;
	this->tagQuery.position.z = this->position.z;
	this->tagQuery.ownerActID = this->m_ActID;
	g_lpTagManager.AddTagQuery(&this->tagQuery);
}

// Address: 0x00089C50
// Status: matching
// The mark of the tag the player stands in that is not the player's yet (a tag excluded from
// the progress has one), or -1.
int CPlayer::TagUnderPlayer(CSysTagManagerChild * tag) {
	if (tag->excludeFromTagProgress) {
		if (tag->stamina > 0.0f && IsInVolume(&this->position, tag->marks[0].volume.points)) {
			return 0;
		}
	} else {
		for (UINT i = 0; i < tag->GMarkCnt; i++) {
			if (((tag->frontTagState >> (i * 3)) & 7) != this->controllerIndex &&
			    IsInVolume(&this->position, tag->marks[i].volume.points)) {
				return i;
			}
		}
	}
	return -1;
}

// Address: 0x00089D10
// Status: matching
// Moves the tag on the player's back to 25 above the player.
void CPlayer::PlaceBackTag() {
	float offset[3];
	D3DVECTOR point;
	if (this->hasBackTag && g_lpTagManager.FindTag(this->backTagId) != NULL) {
		if (!g_lpTagManager.IsTagActive(this->backTagId)) {
			g_lpTagManager.SetTagActive(this->backTagId, TRUE);
		}
		offset[0] = 0.0f;
		offset[1] = 25.0f;
		offset[2] = 0.0f;
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		RotateX(this->angles[0]);
		RotateZ(this->angles[2]);
		RotateY(this->angles[1] + 0x8000);
		g_lpTagManager.RefreshTag(this->backTagId);
		TransformVertex(&point.x, offset);
		PopMatrix();
		g_lpTagManager.SetTagPosition(this->backTagId, &point);
	}
}

// Address: 0x00089E00
// Status: matching
// Follows the graffiti stamina of the tag on the player's back.
void CPlayer::FollowTagStamina() {
	if (this->hasBackTag) {
		CSysTagManagerChild * tag = g_lpTagManager.FindTag(this->backTagId);
		if (tag != NULL && tag->stamina > 0.0f) {
			if (this->gStamina > tag->stamina) {
				if (!this->gStaminaFalling) {
					if (g_lpTagManager.IsTagActive(this->backTagId)) {
						this->PlayReactionVoice1();
					}
					this->gStaminaFalling = 1;
				}
			} else {
				this->gStaminaFalling = 0;
			}
			this->gStamina = tag->stamina;
		}
	}
}

// Address: 0x00089EB0
// Status: matching
// The spray animation for a target point, by its height and distance in the player's frame, else by its side
// and angle; the one straight ahead when none fits. facingBackwards selects the second table.
int CPlayer::SprayAnimation(D3DVECTOR * target) {
	D3DVECTOR local;
	PushMatrix();
	TranslateCoord(&this->position.x);
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1] + 0x8000);
	InverseMatrix();
	TransformVertex(&local.x, &target->x);
	PopMatrix();
	int angle = xyToAngle(-local.x, -local.z);
	float distance = FSqrt(local.z * local.z + local.x * local.x);
	if (this->facingBackwards) {
		if (local.y < 5.0f && distance < 20.0f) {
			if (angle > 0x4000 && distance > 5.0f) {
				return ePLAYERMOTION_SPRAY;
			}
			if (angle < -0x4000 && distance > 5.0f) {
				return ePLAYERMOTION_SPRAY;
			}
			return ePLAYERMOTION_SPRAYLOW;
		}
		if (local.y > 20.0f && distance < 20.0f) {
			if (angle > 0x4000 && distance > 5.0f) {
				return ePLAYERMOTION_SPRAY;
			}
			if (angle < -0x4000 && distance > 5.0f) {
				return ePLAYERMOTION_SPRAY;
			}
			return ePLAYERMOTION_SPRAYHIGH;
		}
		if (angle > 0x5555) {
			return ePLAYERMOTION_SPRAY;
		}
		if (angle < -0x5555) {
			return ePLAYERMOTION_SPRAY;
		}
		if (angle > 0x2AAA) {
			return ePLAYERMOTION_SPRAYLEFT;
		}
		if (angle < -0x2AAA) {
			return ePLAYERMOTION_SPRAYRIGHT;
		}
		return angle < 0 ? ePLAYERMOTION_SPRAYBEHINDRIGHT : ePLAYERMOTION_SPRAYBEHINDLEFT;
	}
	if (local.y < 5.0f && distance < 20.0f) {
		if (angle > 0x4000 && distance > 5.0f) {
			return ePLAYERMOTION_SPRAYBEHINDRIGHT;
		}
		if (angle < -0x4000 && distance > 5.0f) {
			return ePLAYERMOTION_SPRAYBEHINDLEFT;
		}
		return ePLAYERMOTION_SPRAYLOW;
	}
	if (local.y > 20.0f && distance < 20.0f) {
		if (angle > 0x4000 && distance > 5.0f) {
			return ePLAYERMOTION_SPRAYBEHINDRIGHT;
		}
		if (angle < -0x4000 && distance > 5.0f) {
			return ePLAYERMOTION_SPRAYBEHINDLEFT;
		}
		return ePLAYERMOTION_SPRAYHIGH;
	}
	if (angle > 0x2AAA) {
		return angle > 0x5555 ? ePLAYERMOTION_SPRAYBEHINDRIGHT : ePLAYERMOTION_SPRAYRIGHT;
	}
	if (angle < -0x2AAA) {
		return angle < -0x5555 ? ePLAYERMOTION_SPRAYBEHINDLEFT : ePLAYERMOTION_SPRAYLEFT;
	}
	return ePLAYERMOTION_SPRAY;
}

// Address: 0x0008A1A0
// Status: matching
// Makes the paint effect at a point.
void CPlayer::CreatePaintEffect(D3DVECTOR * position) {
	CEffectManager * child = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (child != NULL) {
		child->CreateEffect(eEFFECT_PAINTMARK, position, NULL);
	}
}

// Address: 0x0008A1D0
// Status: matching
// The heading along the edge of the tag being sprayed that the upright plane through the player and the tag's
// normal crosses (or, past its ends, along the first or the last edge); yaw when there is none.
int CPlayer::FollowTagOutline(int yaw) {
	D3DVECTOR up;
	D3DVECTOR hit;
	D3DVECTOR planePoint[2];
	D3DVECTOR edge[2];
	D3DVECTOR normal;
	SegmentRecord line;
	CollisionPlane plane;
	int angle;
	BOOL found = FALSE;
	if (this->tagOutline != NULL) {
		up.x = 0.0f;
		up.y = 1.0f;
		up.z = 0.0f;
		if (vNorm(&this->tagOutline->normal) < 0.5f) {
			return yaw;
		}
		vNormalized(&normal, &this->tagOutline->normal);
		if (ABS(vDot(&normal, &up)) > 0.95f) {
			return yaw;
		}
		vSum(&planePoint[0], &this->position, &this->tagOutline->normal);
		vCopy(&planePoint[1], &this->position);
		planePoint[1].y += 50.0f;
		MakePlane((float *)&plane, (float *)&this->position, (float *)&planePoint[0], (float *)&planePoint[1]);
		for (UINT i = 0; i < 4; i++) {
			MakeSegment((float *)&line, (float *)&this->tagOutline->points[i], (float *)&this->tagOutline->points[i + 1]);
			if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)&plane) && IsPointBetween((float *)&line, (float *)&hit)) {
				angle = ATan(line.direction.x, line.direction.z);
				found = TRUE;
				break;
			}
		}
		if (!found) {
			MakeLine((float *)&line, (float *)&this->tagOutline->points[1], (float *)&this->tagOutline->points[0]);
			if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)&plane)) {
				vDiff(&edge[0], &this->tagOutline->points[0], &this->tagOutline->points[1]);
				vDiff(&edge[1], &hit, &this->tagOutline->points[1]);
				if (vDot(&edge[0], &edge[1]) > 0.0f) {
					angle = ATan(line.direction.x, line.direction.z);
					found = TRUE;
				}
			}
		}
		if (!found) {
			MakeLine((float *)&line, (float *)&this->tagOutline->points[3], (float *)&this->tagOutline->points[4]);
			if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)&plane)) {
				vDiff(&edge[0], &this->tagOutline->points[4], &this->tagOutline->points[3]);
				vDiff(&edge[1], &hit, &this->tagOutline->points[3]);
				if (vDot(&edge[0], &edge[1]) > 0.0f) {
					angle = ATan(line.direction.x, line.direction.z);
					found = TRUE;
				}
			}
		}
		if (found) {
			if (ABS(AngleDiff(yaw, angle)) >= 0x4000) {
				angle += 0x8000;
			}
			((CPlayerInput *)this->getParentAction())->latestStickAngle = angle;
			return angle;
		}
	}
	return yaw;
}

// Address: 0x0008A4A0
// Status: matching
// Looks for a talk character at the player while it is in play.
void CPlayer::UpdateTalkTrigger(int canStart) {
	if (this->IsInPlay()) {
		this->talkTrigger.position.x = this->position.x;
		this->talkTrigger.position.y = this->position.y;
		this->talkTrigger.position.z = this->position.z;
		if (this->GetButtons() & ePLAYERBUTTON_SPRAYPRESSED) {
			g_talkRegistry.AddTalkTrigger(&this->talkTrigger, 1, this->talking, canStart, this->talkCharacter);
		} else {
			g_talkRegistry.AddTalkTrigger(&this->talkTrigger, 0, this->talking, canStart, this->talkCharacter);
		}
	} else {
		memset(&this->talkTrigger, 0, sizeof(this->talkTrigger));
	}
}

// Address: 0x0008A530
// Status: matching
// Sets up the player's sphere query: the id of each part (player, controller
// and state), and what the player can pick up.
void CPlayer::SetupSphereQuery() {
	UINT id;
	if (this->IsTalkWaitOrTurn()) {
		id = ((this->team << 8 | this->controllerIndex) << 16) | ePLAYERCONDITION_TALKING << 8;
	} else if (this->invincible) {
		id = ((this->team << 8 | this->controllerIndex) << 16) | ePLAYERCONDITION_INVINCIBLE << 8;
	} else if (this->boostTimer > 0) {
		id = ((this->team << 8 | this->controllerIndex) << 16) | ePLAYERCONDITION_BOOSTING << 8;
	} else {
		id = (this->team << 8 | this->controllerIndex) << 16;
	}
	this->sphereQuery.mask1 = 1 << eCOLLIDERTYPE_PLAYER;
	for (UINT i = 0; i < this->colliderSphere1->partCnt; i++) {
		this->colliderSphere1->parts[i].type = eCOLLIDERTYPE_PLAYER;
		this->colliderSphere1->parts[i].subtype = g_sphereColliderPartIds[i] | id;
	}
	this->sphereQuery.mask2 = (1 << eCOLLIDERTYPE_PLAYER) | (1 << eCOLLIDERTYPE_ENEMY) | (1 << eCOLLIDERTYPE_SLAM) |
		(1 << eCOLLIDERTYPE_TRAIN) | (1 << eCOLLIDERTYPE_EXPLOSION) | (1 << eCOLLIDERTYPE_FIRE) |
		(1 << eCOLLIDERTYPE_SHOT) | (1 << eCOLLIDERTYPE_BARRICADE) | (1 << eCOLLIDERTYPE_MANIKIN) |
		(1 << eCOLLIDERTYPE_BALL);
	if (!this->IsAutoskating()) {
		this->sphereQuery.mask1 |= (1 << eCOLLIDERTYPE_TAKESSOULS) | (1 << eCOLLIDERTYPE_TAKESTAPES);
		this->sphereQuery.mask2 |= (1 << eCOLLIDERTYPE_GRAFFITISOUL) | (1 << eCOLLIDERTYPE_MYSTERYTAPE);
	}
	if (this->cans < this->cansMax) {
		this->sphereQuery.mask1 |= 1 << eCOLLIDERTYPE_TAKESCANS;
		this->sphereQuery.mask2 |= 1 << eCOLLIDERTYPE_CAN;
	}
	if (this->stamina < this->staminaMax) {
		this->sphereQuery.mask1 |= 1 << eCOLLIDERTYPE_TAKESSTAMINACANS;
		this->sphereQuery.mask2 |= 1 << eCOLLIDERTYPE_STAMINACAN;
	}
	if (this->heldItem < ITEM_BOOSTDASH && this->heldItem != ITEM_BALL) {
		this->sphereQuery.mask1 |= 1 << eCOLLIDERTYPE_TAKESVSITEMS;
		this->sphereQuery.mask2 |= 1 << eCOLLIDERTYPE_VSITEM;
	}
	this->sphereQuery.mask1 |= 1 << eCOLLIDERTYPE_TAKESFLAGS;
	this->sphereQuery.mask2 |= 1 << eCOLLIDERTYPE_FLAG;
	PushMatrix();
	TranslateCoord(&this->position.x);
	RotateX(this->drawAngles[0]);
	RotateZ(this->drawAngles[2]);
	RotateY(this->drawAngles[1]);
	g_collisionManager.TransformSphereCollider(this->colliderSphere1, this->colliderSphereTemplate);
	g_collisionManager.addColliderSphereQuery(&this->sphereQuery);
	PopMatrix();
}

// Address: 0x0008A730
// Status: matching
// Quality: stand-in (a goto past the switch that only shapes the code)
// The side (0 to 11) of a contact with another player, by the part of the other
// and of this one (1 front, 2 rear, 3 left, 4 right) and the way both move; also
// turns contactAngle to face it.
// Any other contact returns an uninitialized result (a defect of the
// original: the value is that of the argument's stack slot).
// Stage case 1 leaves both switches through the common return. A break or
// a direct return instead changes tail merging and the result's scheduling:
// the original clears ebx between the argument pushes and the angle call.
int CPlayer::PlayerContactSide(ColliderResult * contact) {
	float forward[3];
	D3DVECTOR dir;
	int result;
	PushIdentityMatrix();
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1]);
	forward[0] = 0.0f;
	forward[1] = 0.0f;
	forward[2] = 1.0f;
	TransformNormal(&dir.x, forward);
	PopMatrix();
	switch (contact->otherPart) {
	case 1:
		switch (contact->selfPart) {
		case 1:
			result = 0;
			this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			break;
		case 2:
			result = 6;
			this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			break;
		case 3:
			if (vDot(&dir, &contact->normal) < 0.0f) {
				result = 7;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			} else {
				result = 1;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			}
			break;
		case 4:
			if (vDot(&dir, &contact->normal) < 0.0f) {
				result = 8;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			} else {
				result = 2;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
			}
			break;
		}
		break;
	case 2:
		switch (contact->selfPart) {
		case 1:
			result = 3;
			this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			break;
		case 2:
			result = 9;
			this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			break;
		case 3:
			if (vDot(&dir, &contact->normal) < 0.0f) {
				result = 10;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			} else {
				result = 4;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			}
			break;
		case 4:
			if (vDot(&dir, &contact->normal) < 0.0f) {
				result = 11;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			} else {
				result = 5;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
			}
			break;
		}
		break;
	case 3:
	case 4:
		if (vDot(&dir, &contact->otherVelocity) < 0.0f) {
			switch (contact->selfPart) {
			case 1:
				result = 0;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
				goto done;
			case 2:
				result = 6;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
				break;
			case 3:
				result = 1;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
				break;
			case 4:
				result = 2;
				this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
				break;
			}
		} else {
			switch (contact->selfPart) {
			case 1:
				result = 3;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
				break;
			case 2:
				result = 9;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
				break;
			case 3:
				result = 4;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
				break;
			case 4:
				result = 5;
				this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
				break;
			}
		}
		break;
	}
done:
	return result;
}

// Address: 0x0008ABE0
// Status: matching
// As PlayerContactSide for any other contact: by the way the player faces, whether the two move against each
// other, and the part of the player hit.
int CPlayer::ContactSide(ColliderResult * contact) {
	float forward[3];
	D3DVECTOR dir;
	int result;
	PushIdentityMatrix();
	RotateX(this->angles[0]);
	RotateZ(this->angles[2]);
	RotateY(this->angles[1]);
	forward[0] = 0.0f;
	forward[1] = 0.0f;
	forward[2] = 1.0f;
	TransformNormal(&dir.x, forward);
	PopMatrix();
	if (vDot(&contact->normal, &dir) >= 0.0f) {
		if (vDot(&contact->selfVelocity, &contact->otherVelocity) <= 0.0f) {
			switch (contact->selfPart) {
			case ePLAYERPART_FRONT:
			case ePLAYERPART_REAR:
				result = eHITSIDE_FRONT;
				break;
			case ePLAYERPART_LEFT:
				result = eHITSIDE_FRONTLEFT;
				break;
			case ePLAYERPART_RIGHT:
				result = eHITSIDE_FRONTRIGHT;
				break;
			}
			this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
		} else {
			switch (contact->selfPart) {
			case ePLAYERPART_FRONT:
			case ePLAYERPART_REAR:
				result = eHITSIDE_FRONTSAMEWAY;
				break;
			case ePLAYERPART_LEFT:
				result = eHITSIDE_FRONTLEFTSAMEWAY;
				break;
			case ePLAYERPART_RIGHT:
				result = eHITSIDE_FRONTRIGHTSAMEWAY;
				break;
			}
			this->contactAngle = xyToAngle(contact->normal.x, contact->normal.z);
		}
	} else {
		if (vDot(&contact->selfVelocity, &contact->otherVelocity) <= 0.0f) {
			switch (contact->selfPart) {
			case ePLAYERPART_FRONT:
			case ePLAYERPART_REAR:
				result = eHITSIDE_REAR;
				break;
			case ePLAYERPART_LEFT:
				result = eHITSIDE_REARLEFT;
				break;
			case ePLAYERPART_RIGHT:
				result = eHITSIDE_REARRIGHT;
				break;
			}
		} else {
			switch (contact->selfPart) {
			case ePLAYERPART_FRONT:
			case ePLAYERPART_REAR:
				result = eHITSIDE_REARSAMEWAY;
				break;
			case ePLAYERPART_LEFT:
				result = eHITSIDE_REARLEFTSAMEWAY;
				break;
			case ePLAYERPART_RIGHT:
				result = eHITSIDE_REARRIGHTSAMEWAY;
				break;
			}
		}
		this->contactAngle = xyToAngle(-contact->normal.x, -contact->normal.z);
	}
	return result;
}

// Address: 0x0008AE00
// Status: matching
// Draws the item of a vs. pickup: weights by the player's level (rank,
// 1 to 4) from the vs. settings, the second table for a player without a
// camera; ITEM_INVINCIBILITY when they are all zero.
int CPlayer::rollVsItem() {
	MissionStats weights;
	int level = this->rank - 1;
	if (level < 0) {
		level = 0;
	} else if (level > 3) {
		level = 3;
	}
	FillPauseSummary(&weights);
	UINT * table = this->cameraActID < 0 ? weights.itemWeightsWithoutCamera[level] : weights.itemWeightsWithCamera[level];
	UINT total = table[0] + table[1] + table[2] + table[3] + table[4] + table[5] + table[6] + table[7];
	if (total != 0) {
		UINT roll = this->playerRNG(total);
		for (UINT i = 0; i < 8; i++) {
			if (roll < table[i]) {
				return g_vsItems[i];
			}
			roll -= table[i];
		}
	}
	return ITEM_INVINCIBILITY;
}

// Address: 0x0008AEB0
// Status: matching
// Queues the search for a point to lock on to: from the camera along its view, or from above the player along
// its heading when it has no camera.
void CPlayer::QueueLockOn() {
	D3DVECTOR dir;
	CPlayerInput * state = (CPlayerInput *)this->getParentAction();
	if (state->cutsceneActive == 0) {
		PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
		if (camera != NULL) {
			this->lockOnQuery.position = camera->finalEye;
			dir.x = camera->finalTarget.x - camera->finalEye.x;
			dir.y = camera->finalTarget.y - camera->finalEye.y;
			dir.z = camera->finalTarget.z - camera->finalEye.z;
			vNormalized(&dir, &dir);
			this->lockOnQuery.direction = dir;
			this->lockOnQuery.angle = camera->finalFov;
			this->lockOnQuery.maxDistance[ePOINTTYPE_ENEMY] = this->lockOnQuery.maxDistance[ePOINTTYPE_PLAYER] = 350.0f;
			this->lockOnQuery.heightBelow = this->lockOnQuery.heightAbove = 80.0f;
			this->lockOnQuery.keepResult = this->lockedOn;
			this->lockOnQuery.minDistance = 0;
			this->lockOnQuery.segmentStart = this->position;
			dir.x = 0.0f;
			dir.y = 0.0f;
			dir.z = 1.0f;
			PushIdentityMatrix();
			RotateY(this->angles[1]);
			TransformNormal(&this->lockOnQuery.segmentEnd.x, &dir.x);
			PopMatrix();
			this->lockOnQuery.value = this->cameraActID;
			this->lockOnQuery.excludeOwner = this->m_ActID;
			this->lockOnQuery.queryTeam = this->team;
			this->lockOnQuery.typeMask = (1 << ePOINTTYPE_ENEMY) | (1 << ePOINTTYPE_TALKCHARACTER);
			switch (this->heldItem) {
			case ITEM_BOMB1:
			case ITEM_BOMB2:
			case ITEM_BOMB3:
				this->lockOnQuery.typeMask = (1 << ePOINTTYPE_PLAYER) | (1 << ePOINTTYPE_ENEMY) | (1 << ePOINTTYPE_TALKCHARACTER);
				this->lockOnQuery.ownTeamOnly = 0;
				break;
			case ITEM_BALL:
				this->lockOnQuery.ownTeamOnly = 1;
				this->lockOnQuery.typeMask = (1 << ePOINTTYPE_PLAYER) | (1 << ePOINTTYPE_ENEMY) | (1 << ePOINTTYPE_TALKCHARACTER);
				break;
			default:
				if (this->cansGreaterOrEqual(this->stats->cansToBoost)) {
					this->lockOnQuery.typeMask |= 1 << ePOINTTYPE_PLAYER;
					this->lockOnQuery.ownTeamOnly = 0;
				}
				break;
			}
			g_pointRegistry.AddQuery(&this->lockOnQuery);
		} else {
			this->lockOnQuery.position = this->position;
			this->lockOnQuery.segmentStart = this->position;
			this->lockOnQuery.position.y += 12.0f;
			dir.x = 0.0f;
			dir.y = 0.0f;
			dir.z = 1.0f;
			PushIdentityMatrix();
			RotateY(this->angles[1]);
			TransformNormal(&this->lockOnQuery.direction.x, &dir.x);
			TransformNormal(&this->lockOnQuery.segmentEnd.x, &dir.x);
			PopMatrix();
			this->lockOnQuery.maxDistance[ePOINTTYPE_ENEMY] = this->lockOnQuery.maxDistance[ePOINTTYPE_PLAYER] = 350.0f;
			this->lockOnQuery.heightBelow = this->lockOnQuery.heightAbove = 80.0f;
			this->lockOnQuery.keepResult = this->lockedOn;
			this->lockOnQuery.angle = 0x3555;
			this->lockOnQuery.minDistance = 0;
			this->lockOnQuery.value = this->cameraActID;
			this->lockOnQuery.excludeOwner = this->m_ActID;
			this->lockOnQuery.queryTeam = this->team;
			// the mask is set in both arms, in this order: written once it compiles differently
			if (this->heldItem == ITEM_BALL) {
				this->lockOnQuery.typeMask |= 1 << ePOINTTYPE_PLAYER;
				this->lockOnQuery.ownTeamOnly = 1;
			} else {
				this->lockOnQuery.ownTeamOnly = 0;
				this->lockOnQuery.typeMask |= 1 << ePOINTTYPE_PLAYER;
			}
			g_pointRegistry.AddQuery(&this->lockOnQuery);
		}
	}
}

// Address: 0x0008B200
// Status: matching
// Takes the point the search found: the lock-on point and camera mode (locked on while the point is held,
// toggled by the lock button), or for a player without a camera how long it has targeted the same other
// player. Also whether the player's own point (ownLockOnPoint) is targeted.
void CPlayer::TakeLockOn() {
	RegisteredPoint * point;
	CPlayerInput * state = (CPlayerInput *)this->getParentAction();
	if (state->cutsceneActive != 0) {
		return;
	}
	if (g_lpActMan->GetAction(this->cameraActID) != NULL) {
		this->lockOnPointId = this->lockOnQuery.result;
		if (this->lockOnPointId != -1) {
			point = g_pointRegistry.FindPoint(this->lockOnPointId);
			if (point != NULL) {
				this->lockonCamPos = point->position;
			}
		}
		if (this->lockOnPointId != -1 && (point = g_pointRegistry.FindPoint(this->lockOnPointId)) != NULL && point->forcesLockOn) {
			if (!this->lockedOn) {
				this->lockedOn = 1;
				this->placeCameraBehind = 0;
				this->cameraMode = CAMMODE_LOCKON;
			}
		} else if (this->lockedOn && this->cameraMode != CAMMODE_LOCKON) {
			this->lockedOn = 0;
			this->cameraMode = CAMMODE_DEFAULT;
		} else if (this->GetButtons() & ePLAYERBUTTON_CAMERAPRESSED) {
			if (this->lockedOn) {
				this->lockedOn = 0;
				this->cameraMode = CAMMODE_DEFAULT;
			} else if (this->lockOnPointId != -1 && g_pointRegistry.FindPoint(this->lockOnPointId) != NULL) {
				this->lockedOn = 1;
				this->placeCameraBehind = 0;
				this->cameraMode = CAMMODE_LOCKON;
				this->PlayLockOn();
			}
		} else if (this->lockedOn && this->lockOnPointId == -1) {
			this->lockedOn = 0;
			this->cameraMode = CAMMODE_DEFAULT;
		}
	} else {
		if (this->lockOnPointId == this->lockOnQuery.result && this->lockOnPointId != -1 &&
		    (point = g_pointRegistry.FindPoint(this->lockOnPointId)) != NULL) {
			this->lockonCamPos = point->position;
			if (point->team != this->team) {
				this->lockOnFrames++;
			} else {
				this->lockOnFrames = 0;
			}
		} else {
			this->lockOnFrames = 0;
		}
		this->lockOnPointId = this->lockOnQuery.result;
	}
	this->targeted = 0;
	point = g_pointRegistry.FindPoint(this->ownLockOnPoint);
	if (point != NULL && point->enabled && point->pickCount > 0) {
		this->targeted = 1;
	}
}

// Address: 0x0008B3E0
// Status: matching
// Looks ahead for a rail (when pipe skating also one met from behind) and returns 2 when it takes one. Else
// probes the stage under the player and takes the ground there: position, slopes, plane and surface, and on an
// object how far that carried and turned the player since the last frame. Returns 1 on ground, 0 in the air.
int CPlayer::FindRailOrGround(D3DVECTOR * position, int * angles, D3DVECTOR * from, CollisionPlane * plane) {
	SegmentHits probe;
	D3DVECTOR dir;
	D3DVECTOR points[4];
	GrindPathHits hits;
	D3DVECTOR * previous;
	D3DVECTOR * tri;
	D3DVECTOR normal;
	int result;
	D3DVECTOR v;
	UINT attribute;
	UINT flags;
	D3DVECTOR * moved;
	BOOL found;
	float best;
	PushIdentityMatrix();
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(angles[1]);
	{
		float forward[3];
		forward[0] = 0.0f;
		forward[1] = 0.0f;
		forward[2] = 1.0f;
		TransformNormal(&dir.x, forward);
	}
	dir.y = 1.0f;
	PopMatrix();
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(angles[1]);
	TransformVertex(&points[0].x, &this->probePoints[0].x);
	TransformVertex(&points[1].x, &this->probePoints[1].x);
	TransformVertex(&points[2].x, &this->probePoints[2].x);
	if (this->speedForwards >= 0.0f) {
		Translate(0.0f, 0.0f, this->stats->move[this->invincible].stepDistance + this->speedForwards);
	} else {
		Translate(0.0f, 0.0f, this->speedForwards - this->stats->move[this->invincible].stepDistance);
	}
	TransformVertex(&points[3].x, &this->probePoints[0].x);
	PopMatrix();
	result = ePLAYERMOVE_AIR;
	if (vDist(&points[0], &points[3]) > 0.0f && this->leavingHandplant == 0 && this->skipRailSearch == 0) {
		BOOL rail = FALSE;
		if (this->movementState == MOVESTATE_PIPESKATE) {
			D3DVECTOR delta;
			delta.x = points[3].x - points[0].x;
			delta.y = points[3].y - points[0].y;
			delta.z = points[3].z - points[0].z;
			// the radius is read from the next move record; for an invincible player that is unused_0x1D8
			if (g_collisionManager.FindRails(&this->stageQuery.results, &points[0], &points[3], this->stats->move[this->invincible + 1].trickJumpThresh, &hits, &delta, 0,
				eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_RAILBACKS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS, -1)) {
				rail = TRUE;
			}
		} else {
			if (g_collisionManager.FindRails(&this->stageQuery.results, &points[0], &points[3], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
				eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS, -1)) {
				rail = TRUE;
			} else if (g_collisionManager.FindRails(&this->stageQuery.results, &points[1], &points[2], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
				eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS, -1)) {
				rail = TRUE;
			}
		}
		if (rail) {
			found = FALSE;
			best = 100.0f;
			UINT i;
			for (i = 0; i < hits.stageCnt; i++) {
				if (best > hits.stage[i].distance) {
					best = hits.stage[i].distance;
					*position = hits.stage[i].point;
					this->railPath = hits.stage[i].path;
					this->railSegment = hits.stage[i].segment;
					this->railT = hits.stage[i].t;
					this->railBackwards = hits.stage[i].backwards;
					this->TakeRailSide();
					found = TRUE;
					this->railOnStage = TRUE;
				}
			}
			if (!this->IsSkatingToTarget()) {
				for (i = 0; i < hits.objectCnt; i++) {
					if (best > hits.object[i].distance) {
						best = hits.object[i].distance;
						*position = hits.object[i].point;
						this->railObjectPath = hits.object[i].rail;
						this->railSegment = hits.object[i].segment;
						this->railT = hits.object[i].t;
						this->railBackwards = hits.object[i].backwards;
						this->TakeObjectRailSide();
						this->railObjectId = hits.object[i].id;
						this->railOnStage = FALSE;
						found = TRUE;
					}
				}
			}
			if (found) {
				return ePLAYERMOVE_RAIL;
			}
		}
	}
	previous = NULL;
	tri = NULL;
	moved = NULL;
	if (vDist(from, &points[0]) > 0.0f &&
	    g_collisionManager.TraceSegment(&this->stageQuery.results, from, &points[0], &probe, eSURFACEMASK_FLOORS, -1)) {
		void * hit;
		if (g_collisionManager.NearestContact(&probe, &hit)) {
			result = ePLAYERMOVE_GROUND;
			SegmentObjectHit * object = (SegmentObjectHit *)hit;
			v = object->point;
			normal = object->normal;
			attribute = object->attribute;
			flags = object->flags;
			MakePlane((float *)plane, (float *)&object->vertices[3], (float *)&object->vertices[4], (float *)&object->vertices[5]);
			this->groundObjectId = object->objectId;
			// a defect: the second probe below and LandOnGrindSurface pass the two triangles the other way round
			previous = object->vertices;
			tri = &object->vertices[3];
			moved = &object->point;
		} else {
			result = ePLAYERMOVE_GROUND;
			SegmentStageHit * triangle = (SegmentStageHit *)hit;
			v = triangle->point;
			normal = triangle->normal;
			attribute = triangle->attribute;
			flags = triangle->flags;
			MakePlane((float *)plane, (float *)&triangle->vertices[0], (float *)&triangle->vertices[1], (float *)&triangle->vertices[2]);
			this->groundObjectId = -1;
		}
	} else if (g_collisionManager.TraceSegment(&this->stageQuery.results, &points[1], &points[2], &probe, eSURFACEMASK_FLOORS, -1)) {
		void * hit;
		if (g_collisionManager.NearestContact(&probe, &hit)) {
			result = ePLAYERMOVE_GROUND;
			SegmentObjectHit * object = (SegmentObjectHit *)hit;
			v = object->point;
			normal = object->normal;
			attribute = object->attribute;
			flags = object->flags;
			MakePlane((float *)plane, (float *)&object->vertices[3], (float *)&object->vertices[4], (float *)&object->vertices[5]);
			this->groundObjectId = object->objectId;
			previous = &object->vertices[3];
			tri = object->vertices;
			moved = &object->point;
		} else {
			result = ePLAYERMOVE_GROUND;
			SegmentStageHit * triangle = (SegmentStageHit *)hit;
			v = triangle->point;
			normal = triangle->normal;
			attribute = triangle->attribute;
			flags = triangle->flags;
			MakePlane((float *)plane, (float *)&triangle->vertices[0], (float *)&triangle->vertices[1], (float *)&triangle->vertices[2]);
			this->groundObjectId = -1;
		}
	}
	if (result) {
		angles[0] = this->Pitch(&normal);
		angles[2] = this->Roll(&normal);
		this->downHeading = this->DownHeading(angles);
		if (flags & eSURFACE_SLIDE) {
			this->slopeAngle = 0;
			this->slideSlopeAngle = this->SlopeAngle(angles[1], &normal);
			this->angleFromUp = 0;
			angles[0] = 0;
			angles[2] = 0;
		} else {
			int turn = this->SlopeAngle(angles[1], &normal);
			this->slopeAngle = turn;
			if (flags & eSURFACE_THROWSUP) {
				this->slopeAngle = -ABS(turn);
			}
			this->slideSlopeAngle = 0;
			this->angleFromUp = this->AngleFromUp(&normal);
		}
		if (previous != NULL && tri != NULL && moved != NULL) {
			this->MapBetweenTriangles(&this->triangleMove, previous, tri, moved);
			this->triangleTurn = this->TriangleTurn(previous, tri, angles);
		} else {
			this->triangleMove.x = 0.0f;
			this->triangleMove.y = 0.0f;
			this->triangleMove.z = 0.0f;
		}
		this->stageAttribute = attribute;
		this->surfaceFlags = flags;
		*position = v;
	}
	return result;
}

// Address: 0x0008BB60
// Status: matching
// Finds a free place for the player near position: tries eight headings
// (straight on, then alternately 45 degrees more to each side) at the
// player's step distance, and takes the first whose path is clear of the
// stage and whose five body points have no contacts.
void CPlayer::FindFreePlace(D3DVECTOR * position, int * angles) {
	int i;
	BOOL found;
	D3DVECTOR points[8];
	SegmentHits probe;
	CollisionContact contacts[20];
	PushIdentityMatrix();
	TranslateCoord(&position->x);
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(angles[1]);
	TransformVertex(&this->bodyPoints[0].x, &this->probePoints[3].x);
	TransformVertex(&this->bodyPoints[1].x, &this->probePoints[4].x);
	TransformVertex(&this->bodyPoints[2].x, &this->probePoints[5].x);
	TransformVertex(&this->bodyPoints[3].x, &this->probePoints[6].x);
	TransformVertex(&this->bodyPoints[4].x, &this->probePoints[7].x);
	found = FALSE;
	for (i = 0; i < 8; i++) {
		if (found) {
			break;
		}
		PushMatrix();
		int angle = i;
		if (angle != 0) {
			if (angle & 1) {
				angle = ((angle - 1) / 2 + 1) << 13;
			} else {
				angle = -0x2000 - (((angle - 1) / 2) << 13);
			}
		}
		RotateY(angle);
		if (this->speedForwards < 0.0f) {
			TranslateZ(-this->stats->move[this->invincible].stepDistance);
		} else {
			TranslateZ(this->stats->move[this->invincible].stepDistance);
		}
		TransformVertex(&points[0].x, &this->probePoints[0].x);
		TransformVertex(&points[1].x, &this->probePoints[1].x);
		TransformVertex(&points[2].x, &this->probePoints[2].x);
		TransformVertex(&points[3].x, &this->probePoints[3].x);
		TransformVertex(&points[4].x, &this->probePoints[4].x);
		TransformVertex(&points[5].x, &this->probePoints[5].x);
		TransformVertex(&points[6].x, &this->probePoints[6].x);
		TransformVertex(&points[7].x, &this->probePoints[7].x);
		if (!g_collisionManager.TraceSegment(&this->stageQuery.results, &points[1], &points[2], &probe, eSURFACE_NOSTANDING, -1)) {
			PushIdentityMatrix();
			TranslateCoord(&points[0].x);
			RotateX(angles[0]);
			RotateZ(angles[2]);
			RotateY(angles[1]);
			UINT count = this->SweepSphere(&this->bodyPoints[0], &points[3], 0, contacts, 0, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			count = this->SweepSphere(&this->bodyPoints[1], &points[4], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			count = this->SweepSphere(&this->bodyPoints[2], &points[5], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			count = this->SweepSphere(&this->bodyPoints[3], &points[6], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			count = this->SweepSphere(&this->bodyPoints[4], &points[7], 0, contacts, count, eSURFACEMASK_WALLS, this->stats->move[this->invincible].stepDistance);
			PopMatrix();
			if (count == 0) {
				*position = points[0];
				this->slopeAngle = 0;
				this->slideSlopeAngle = 0;
				this->angleFromUp = 0;
				this->pitch = 0;
				found = TRUE;
				angles[0] = 0;
				angles[2] = 0;
			}
		}
		PopMatrix();
	}
	PopMatrix();
}

// Address: 0x0008BF30
// Status: matching
// As FindRail, but the second search is one step (move[].stepDistance) further along the heading, in the
// player's pitch, and the player's height against takeoffY says whether to search up or down.
BOOL CPlayer::FindRailAhead(D3DVECTOR * point, int * angles, D3DVECTOR * from) {
	D3DVECTOR up;
	float forward[3];
	D3DVECTOR dir;
	GrindPathHits hits;
	D3DVECTOR segment[2];
	PushIdentityMatrix();
	TranslateCoord(&from->x);
	RotateY(this->angles[1]);
	RotateX(-this->pitch);
	forward[0] = 0.0f;
	forward[1] = 0.0f;
	forward[2] = 1.0f;
	if (!(this->speedForwards >= 0.0f)) {
		forward[2] = -1.0f;
	}
	TransformNormal(&dir.x, forward);
	dir.y = 0.0f;
	if (this->speedForwards >= 0.0f) {
		Translate(0.0f, 0.0f, this->stats->move[this->invincible].stepDistance);
	} else {
		Translate(0.0f, 0.0f, -this->stats->move[this->invincible].stepDistance);
	}
	TransformVertex(&segment[0].x, NULL);
	PopMatrix();
	PushIdentityMatrix();
	TranslateCoord(&point->x);
	RotateY(this->angles[1]);
	RotateX(-this->pitch);
	if (this->speedForwards >= 0.0f) {
		Translate(0.0f, 0.0f, this->stats->move[this->invincible].stepDistance);
	} else {
		Translate(0.0f, 0.0f, -this->stats->move[this->invincible].stepDistance);
	}
	TransformVertex(&segment[1].x, NULL);
	PopMatrix();
	up.x = 0.0f;
	up.z = 0.0f;
	up.y = -1.0f;
	if (!(this->position.y < this->takeoffY)) {
		up.y = 1.0f;
	}
	UINT mask = this->railFrontOnly ? eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_LIPS
	                                : eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_RAILBACKS | eFINDRAILS_LIPS | eFINDRAILS_LIPBACKS;
	if ((vDist(from, point) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, from, point, this->stats->move[this->invincible].railSearchRadius, &hits, &dir, &up, mask, -1)) ||
	    (vDist(&segment[0], &segment[1]) > 0.0f &&
	     g_collisionManager.FindRails(&this->stageQuery.results, &segment[0], &segment[1], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, &up, mask, -1))) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->railPath = hits.stage[i].path;
				this->railSegment = hits.stage[i].segment;
				this->railT = hits.stage[i].t;
				if (this->speedForwards >= 0.0f) {
					this->railBackwards = hits.stage[i].backwards;
				} else {
					this->railBackwards = hits.stage[i].backwards == FALSE;
				}
				this->TakeRailSide();
				found = TRUE;
				this->railOnStage = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->railObjectPath = hits.object[i].rail;
					this->railSegment = hits.object[i].segment;
					this->railT = hits.object[i].t;
					if (this->speedForwards >= 0.0f) {
						this->railBackwards = hits.object[i].backwards;
					} else {
						this->railBackwards = hits.object[i].backwards == FALSE;
					}
					this->TakeObjectRailSide();
					this->railObjectId = hits.object[i].id;
					this->railOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0008C360
// Status: matching
// As FindSideLip, for rails.
BOOL CPlayer::FindSideRail(D3DVECTOR * from, D3DVECTOR * point, int * angles) {
	D3DVECTOR dir;
	GrindPathHits hits;
	D3DVECTOR points[3];
	PushIdentityMatrix();
	TranslateCoord(&point->x);
	RotateX(angles[0]);
	RotateZ(angles[2]);
	RotateY(angles[1]);
	TransformVertex(&points[0].x, &this->probePoints[14].x);
	TransformVertex(&points[1].x, &this->probePoints[15].x);
	TransformVertex(&points[2].x, &this->probePoints[16].x);
	PopMatrix();
	if (vDist(from, &points[0]) > 0.0f &&
	    g_collisionManager.FindRails(&this->stageQuery.results, from, &points[0], this->stats->move[this->invincible].railSearchRadius, &hits, NULL, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_LIPS, -1)) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->railPath = hits.stage[i].path;
				this->railSegment = hits.stage[i].segment;
				this->railT = hits.stage[i].t;
				this->railBackwards = hits.stage[i].backwards;
				this->TakeRailSide();
				found = TRUE;
				this->railOnStage = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->railObjectPath = hits.object[i].rail;
					this->railSegment = hits.object[i].segment;
					this->railT = hits.object[i].t;
					this->railBackwards = hits.object[i].backwards;
					this->TakeObjectRailSide();
					this->railObjectId = hits.object[i].id;
					this->railOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	vDiff(&dir, &points[0], from);
	vNormalized(&dir, &dir);
	if (g_collisionManager.FindRails(&this->stageQuery.results, &points[1], &points[2], this->stats->move[this->invincible].railSearchRadius, &hits, &dir, 0,
		eFINDRAILS_STAGE | eFINDRAILS_OBJECTS | eFINDRAILS_RAILS | eFINDRAILS_LIPS, -1)) {
		BOOL found = FALSE;
		float best = 100.0f;
		UINT i;
		for (i = 0; i < hits.stageCnt; i++) {
			if (best > hits.stage[i].distance) {
				best = hits.stage[i].distance;
				*point = hits.stage[i].point;
				this->railPath = hits.stage[i].path;
				this->railSegment = hits.stage[i].segment;
				this->railT = hits.stage[i].t;
				this->railBackwards = hits.stage[i].backwards;
				this->TakeRailSide();
				found = TRUE;
				this->railOnStage = TRUE;
			}
		}
		if (!this->IsSkatingToTarget()) {
			for (i = 0; i < hits.objectCnt; i++) {
				if (best > hits.object[i].distance) {
					best = hits.object[i].distance;
					*point = hits.object[i].point;
					this->railObjectPath = hits.object[i].rail;
					this->railSegment = hits.object[i].segment;
					this->railT = hits.object[i].t;
					this->railBackwards = hits.object[i].backwards;
					this->TakeObjectRailSide();
					this->railObjectId = hits.object[i].id;
					this->railOnStage = FALSE;
					found = TRUE;
				}
			}
		}
		if (found) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0008C790
// Status: matching
// Puts the player on the surface under the rail being ridden, with its slopes, and on an object takes over how
// far that moved and turned since the last frame. Returns whether there is a surface.
BOOL CPlayer::LandOnGrindSurface() {
	BOOL result;
	D3DVECTOR * moved;
	UINT flags;
	UINT attribute;
	D3DVECTOR normal;
	D3DVECTOR side;
	D3DVECTOR * current;
	D3DVECTOR * previous;
	float down[3];
	D3DVECTOR dir;
	SegmentHits probe;
	D3DVECTOR point;
	D3DVECTOR seg[2];
	int yaw = ATan(this->railDirection.x, this->railDirection.z);
	{
		float forward[3];
		PushIdentityMatrix();
		RotateY(yaw);
		forward[0] = 0.0f;
		forward[1] = 0.0f;
		forward[2] = 1.0f;
		TransformNormal(&dir.x, forward);
		PopMatrix();
	}
	down[0] = 0.0f;
	down[1] = -1.0f;
	down[2] = 0.0f;
	if (this->railFlags & eGRINDPATH_LIPFLIPPED) {
		if (this->railBackwards) {
			vVecProd(&side, (D3DVECTOR *)down, &dir);
		} else {
			vVecProd(&side, &dir, (D3DVECTOR *)down);
		}
	} else if (this->railBackwards) {
		vVecProd(&side, &dir, (D3DVECTOR *)down);
	} else {
		vVecProd(&side, (D3DVECTOR *)down, &dir);
	}
	vNormalized(&side, &side);
	seg[0] = this->position;
	seg[1] = this->position;
	seg[0].y -= 1.0f;
	seg[0].x += side.x * 5.0f;
	seg[0].y += side.y * 5.0f;
	seg[0].z += side.z * 5.0f;
	seg[1].y -= 1.0f;
	seg[1].x -= side.x * 5.0f;
	seg[1].y -= side.y * 5.0f;
	seg[1].z -= side.z * 5.0f;
	result = FALSE;
	moved = NULL;
	current = NULL;
	previous = NULL;
	if (g_collisionManager.TraceSegment(&this->stageQuery.results, &seg[0], &seg[1], &probe, eSURFACE_HALFPIPE, -1)) {
		void * hit;
		if (g_collisionManager.NearestContact(&probe, &hit)) {
			SegmentObjectHit * object = (SegmentObjectHit *)hit;
			point = object->point;
			normal = object->normal;
			flags = object->flags;
			attribute = object->attribute;
			MakePlane((float *)&this->groundPlane, (float *)&object->vertices[3], (float *)&object->vertices[4], (float *)&object->vertices[5]);
			this->groundObjectId = object->objectId;
			current = &object->vertices[3];
			moved = &object->point;
			previous = object->vertices;
		} else {
			point = ((SegmentStageHit *)hit)->point;
			normal = ((SegmentStageHit *)hit)->normal;
			flags = ((SegmentStageHit *)hit)->flags;
			attribute = ((SegmentStageHit *)hit)->attribute;
			MakePlane((float *)&this->groundPlane, (float *)&((SegmentStageHit *)hit)->vertices[0], (float *)&((SegmentStageHit *)hit)->vertices[1], (float *)&((SegmentStageHit *)hit)->vertices[2]);
			this->groundObjectId = -1;
		}
		this->position = point;
		this->angles[0] = this->Pitch(&normal);
		this->angles[2] = this->Roll(&normal);
		this->downHeading = this->angles[1] = this->DownHeading(&this->angles[0]);
		this->slopeAngle = this->SlopeAngle(this->angles[1], &normal);
		this->slideSlopeAngle = 0;
		this->angleFromUp = this->AngleFromUp(&normal);
		if (current != NULL && previous != NULL && moved != NULL) {
			this->MapBetweenTriangles(&this->triangleMove, current, previous, moved);
			this->triangleTurn = this->TriangleTurn(current, previous, &this->angles[0]);
		} else {
			this->triangleMove.x = 0.0f;
			this->triangleMove.y = 0.0f;
			this->triangleMove.z = 0.0f;
		}
		this->surfaceFlags = flags;
		this->stageAttribute = attribute;
		result = TRUE;
	}
	return result;
}

// Address: 0x0008CB40
// Status: matching
// Moves by the speed along the lip of the halfpipe, as MoveOnPath does along a path. The lip belongs to the stage
// (lipOnStage) or to the object lipObjectId; the place on it is lipSegment and lipT. Past its ends FindSideLip
// looks for another one, and lipQueryOn says whether there is a lip to go on. The new point goes to out and
// lipPoint. Returns the heading.
int CPlayer::MoveAlongLip(D3DVECTOR * out) {
	float length;
	float pos;
	int prev;
	int angle;
	D3DVECTOR * wall;
	D3DVECTOR d;
	D3DVECTOR saved;
	D3DVECTOR ends[2];
	GrindPathNode * points;
	int count;
	wall = &this->lipPoint;
	saved = *wall;
	this->triangleMove.x = 0.0f;
	this->triangleMove.y = 0.0f;
	this->triangleMove.z = 0.0f;
	this->triangleTurn = 0;
	this->contactPush.x = 0;
	this->contactPush.y = 0;
	this->contactPush.z = 0;
	if (this->lipOnStage) {
		points = (this->lipPath)->nodes;
		count = (this->lipPath)->nodeCnt;
	} else {
		ObjectGrindPathNode * object = g_collisionManager.FindGrindPathNode(this->lipObjectId);
		points = object->nodes[object->nodeSet];
		count = object->nodeCnt;
	}
	*out = saved;
	BOOL found = FALSE;
	if (this->lipBackwards) {
		int index = this->lipSegment;
		if (index > 0) {
			this->PathPoint(&ends[0], points, index - 1, count);
			this->PathPoint(&ends[1], points, index, count);
			length = vDist(&ends[0], &ends[1]);
			pos = (1.0f - this->lipT) * length + this->speedForwards;
			prev = index - 1;
			do {
				if (pos > length) {
					pos -= length;
					index--;
					prev--;
					this->PathPoint(&ends[0], points, prev, count);
					this->PathPoint(&ends[1], points, index, count);
					length = vDist(&ends[0], &ends[1]);
				} else if (pos < 0.0f) {
					index++;
					prev++;
					this->PathPoint(&ends[0], points, prev, count);
					this->PathPoint(&ends[1], points, index, count);
					length = vDist(&ends[0], &ends[1]);
					pos += length;
				}
				if (length > 0.0f) {
					this->lipT = 1.0f - pos / length;
				} else {
					this->lipT = 1.0f;
				}
				this->lipSegment = index;
				this->PathPoint(&ends[0], points, prev, count);
				this->PathPoint(&ends[1], points, index, count);
				out->x = (ends[1].x - ends[0].x) * this->lipT + ends[0].x;
				out->y = (ends[1].y - ends[0].y) * this->lipT + ends[0].y;
				out->z = (ends[1].z - ends[0].z) * this->lipT + ends[0].z;
				d.x = ends[0].x - ends[1].x;
				d.z = ends[0].z - ends[1].z;
				angle = ATan(d.x, d.z);
			} while (pos > length || pos < 0.0f);
			found = index > 0 && index < count;
		}
	} else {
		int index = this->lipSegment;
		if (index < count) {
			this->PathPoint(&ends[0], points, index - 1, count);
			this->PathPoint(&ends[1], points, index, count);
			length = vDist(&ends[0], &ends[1]);
			pos = length * this->lipT + this->speedForwards;
			prev = index - 1;
			do {
				if (pos > length) {
					pos -= length;
					index++;
					prev++;
					this->PathPoint(&ends[0], points, prev, count);
					this->PathPoint(&ends[1], points, index, count);
					length = vDist(&ends[0], &ends[1]);
				} else if (pos < 0.0f) {
					index--;
					prev--;
					this->PathPoint(&ends[0], points, prev, count);
					this->PathPoint(&ends[1], points, index, count);
					length = vDist(&ends[0], &ends[1]);
					pos += length;
				}
				if (length > 0.0f) {
					this->lipT = pos / length;
				} else {
					this->lipT = 0.0f;
				}
				this->lipSegment = index;
				this->PathPoint(&ends[0], points, prev, count);
				this->PathPoint(&ends[1], points, index, count);
				out->x = (ends[1].x - ends[0].x) * this->lipT + ends[0].x;
				out->y = (ends[1].y - ends[0].y) * this->lipT + ends[0].y;
				out->z = (ends[1].z - ends[0].z) * this->lipT + ends[0].z;
				d.x = ends[1].x - ends[0].x;
				d.z = ends[1].z - ends[0].z;
				angle = ATan(d.x, d.z);
			} while (pos > length || pos < 0.0f);
			found = index > 0 && index < count;
		}
	}
	if (!found) {
		found = this->FindSideLip(&saved, out, &angle);
	}
	if (found) {
		this->lipQueryOn = 1;
		*wall = *out;
	} else {
		this->lipQueryOn = 0;
	}
	return angle;
}

// Address: 0x0008D040
// Status: matching
// Bumping into an enemy while skating fast: picks the reaction by the kind of the contact, or the next one
// while a reaction runs, and locks it; a cylinder that only touches an enemy gives a voice, once per touch.
void CPlayer::Bump() {
	BOOL contact = FALSE;
	if (this->speedForwards > 1.3888888f) {
		UINT kind = this->EnemyContactKind();
		if (kind != ePLAYERBUMP_NONE) {
			switch (this->currentAnimation) {
			case ePLAYERANIMATION_NEARENEMY2:
				this->requestedAnimation = ePLAYERANIMATION_NEARENEMY2BUMP;
				this->PlayShoutVoice();
				break;
			case ePLAYERANIMATION_NEARENEMY1:
				this->requestedAnimation = ePLAYERANIMATION_NEARENEMY1BUMP;
				this->PlayShoutVoice();
				break;
			default:
				switch (kind) {
				case ePLAYERBUMP_FRONTORREAR:
					this->requestedAnimation = this->playerRNG(100) < 50 ? ePLAYERANIMATION_BUMP1 : ePLAYERANIMATION_BUMP2;
					break;
				case ePLAYERBUMP_FRONTLEFT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPFRONTLEFT;
					break;
				case ePLAYERBUMP_FRONTRIGHT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPFRONTRIGHT;
					break;
				case ePLAYERBUMP_LEFT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPLEFT;
					break;
				case ePLAYERBUMP_RIGHT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPRIGHT;
					break;
				case ePLAYERBUMP_REARLEFT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPREARLEFT;
					break;
				case ePLAYERBUMP_REARRIGHT:
					this->requestedAnimation = ePLAYERANIMATION_BUMPREARRIGHT;
					break;
				}
				break;
			}
			this->animationLocked = 1;
			this->PlayBump();
			int animation;
			if (this->playerRNG(100) < 50) {
				animation = ePLAYERANIMATION_NEARENEMY1;
			} else {
				animation = ePLAYERANIMATION_NEARENEMY2;
			}
			this->bumpAnimation = animation;
			contact = TRUE;
		} else if (this->CylinderTouchesEnemy()) {
			if (!this->bumped) {
				int animation;
				if (this->playerRNG(100) < 50) {
					animation = ePLAYERANIMATION_NEARENEMY1;
				} else {
					animation = ePLAYERANIMATION_NEARENEMY2;
				}
				this->bumpAnimation = animation;
				this->PlayThrowVoice();
			}
			contact = TRUE;
		}
	} else if (this->bumped && this->animationLocked) {
		this->animationLocked = 0;
	}
	this->bumped = contact;
}

// Address: 0x0008D1E0
// Status: matching
// The reaction for a contact with a player (PlayerContactKind).
void CPlayer::BumpPlayer() {
	switch (this->PlayerContactKind()) {
	case 2:
		this->requestedAnimation = ePLAYERANIMATION_BUMPFRONTLEFT;
		break;
	case 3:
		this->requestedAnimation = ePLAYERANIMATION_BUMPFRONTRIGHT;
		break;
	case 4:
		this->requestedAnimation = ePLAYERANIMATION_BUMPLEFT;
		break;
	case 5:
		this->requestedAnimation = ePLAYERANIMATION_BUMPRIGHT;
		break;
	case 6:
		this->requestedAnimation = ePLAYERANIMATION_BUMPREARLEFT;
		break;
	case 7:
		this->requestedAnimation = ePLAYERANIMATION_BUMPREARRIGHT;
		break;
	default:
		this->requestedAnimation = this->playerRNG(100) < 50 ? ePLAYERANIMATION_BUMP1 : ePLAYERANIMATION_BUMP2;
		break;
	}
}

// Address: 0x0008D280
// Status: matching
// Spraying: the button, or a spray held on, readies a can once every sprayDelay. In a tag the player can paint
// it shows where to spray and paints. A tag that does not count for progress loses stamina each frame, or gets it
// back when its own team sprays; any other tag gives up its nearest mark at once. Away from tags a spray held on
// costs a can every 180 frames.
void CPlayer::Spray() {
	BOOL fresh = FALSE;
	BOOL wantSpray = FALSE;
	BOOL sprayed = FALSE;
	BOOL inTag = FALSE;
	CSysTagManagerChild * tag;
	if (this->sprayDelay > 0) {
		this->sprayDelay--;
	}
	if (this->talkTrigger.entered == 0 && this->talking == 0) {
		if ((this->GetButtons() & ePLAYERBUTTON_SPRAY) || this->sprayHeldLong || this->autoskateSpraying) {
			wantSpray = TRUE;
			if (this->sprayDelay == 0) {
				if (this->cansGreaterOrEqual(1)) {
					this->hasSprayCan = TRUE;
					fresh = TRUE;
				} else {
					this->hasSprayCan = FALSE;
				}
				this->sprayDelay = (int)(this->stats->sprayDelay * 60.0f);
			}
		} else {
			this->hasSprayCan = FALSE;
			this->outlineTagId = -1;
		}
	} else {
		this->outlineTagId = -1;
	}
	tag = g_lpTagManager.FindTag(this->tagQuery.tagID);
	if (tag != NULL) {
		if (this->IsComputerPlayer() && this->autoskateNoTag) {
			this->autoskateNoTag = 0;
		}
		int markIndex = this->TagUnderPlayer(tag);
		if (markIndex >= 0) {
			inTag = TRUE;
			PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
			if (!this->tagOverlayShown) {
				if (camera != NULL) {
					SetWindowParts(camera->windowID, eWINDOWPART_TAGSIZE, TRUE);
				}
				this->tagOverlayShown = 1;
			}
			if (tag->excludeFromTagProgress) {
				if (!this->onExcludedTag) {
					this->onExcludedTag = 1;
				}
				this->excludedTagPoint = tag->position;
			} else if (this->onExcludedTag) {
				this->onExcludedTag = 0;
			}
			if (!tag->excludeFromTagProgress) {
				float bestDistance = 1000.0f;
				int best = -1;
				for (UINT i = 0; i < tag->GMarkCnt; i++) {
					DWORD state = tag->frontTagState >> (i * 3);
					if ((state & 7) != this->controllerIndex &&
					    IsInVolume(&this->position, tag->marks[i].volume.points)) {
						float distance;
						if (this->sprayTagId != tag->id) {
							distance = vDist(&tag->marks[i].cameraPosition, &this->position);
						} else {
							distance = vDist(&tag->marks[i].cameraPosition, &this->sprayTarget);
						}
						if (distance < bestDistance) {
							bestDistance = distance;
							best = i;
						}
					}
				}
				UINT overlay = tag->id | best;
				if (this->markOverlayShown) {
					if (overlay != this->markOverlayId) {
						if (camera != NULL) {
							UpdateWindowSprite(camera->windowID, this->markOverlayId, NULL, eWINDOWSPRITE_REMOVE);
						}
						if (best != -1) {
							this->markOverlayId = overlay;
							if (camera != NULL) {
								UpdateWindowSprite(camera->windowID, overlay, &tag->marks[best].position, eWINDOWSPRITE_ADD);
							}
						} else {
							this->markOverlayShown = 0;
						}
					}
				} else if (best != -1) {
					this->markOverlayId = overlay;
					if (camera != NULL) {
						UpdateWindowSprite(camera->windowID, overlay, &tag->marks[best].position, eWINDOWSPRITE_ADD);
					}
					this->markOverlayShown = 1;
				}
				if (best != -1 && this->outlineTagId != tag->id) {
					this->outlineTagId = -1;
				}
			} else if (this->markOverlayShown) {
				this->markOverlayShown = 0;
				if (camera != NULL) {
					UpdateWindowSprite(camera->windowID, this->markOverlayId, NULL, eWINDOWSPRITE_REMOVE);
				}
			}
			this->lastTagType = tag->type;
			this->excludedTagPoint = tag->position;
			this->lastTagKind = tag->targetKind;
			this->lastTagStamina = tag->stamina;
			this->lastTagStaminaMax = tag->maxStamina;
		} else {
			PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
			if (this->tagOverlayShown) {
				if (camera != NULL) {
					SetWindowParts(camera->windowID, eWINDOWPART_TAGSIZE, FALSE);
				}
				this->tagOverlayShown = 0;
			}
			if (this->onExcludedTag) {
				this->onExcludedTag = 0;
			}
			if (this->markOverlayShown) {
				this->markOverlayShown = 0;
				if (camera != NULL) {
					UpdateWindowSprite(camera->windowID, this->markOverlayId, NULL, eWINDOWSPRITE_REMOVE);
				}
			}
			this->outlineTagId = -1;
		}
		if (this->hasSprayCan && !this->CountHolders()) {
			if (tag->excludeFromTagProgress) {
				if (this->team != tag->team) {
					if (tag->stamina > 0.0f) {
						sprayed = TRUE;
						if (fresh) {
							this->sprayingTag = 1;
							this->sprayPlaying = 1;
							this->sprayFrame = 0.0f;
							this->sprayAnimation = this->SprayAnimation(&tag->marks->cameraPosition);
							this->subtractCans(1);
							this->playSpraySound();
							this->tagOutline = NULL;
							this->CreatePaintEffect(&tag->marks->position);
							this->playShortOrLongVoice();
						}
						tag->stamina -= 1.0f;
						tag->rivalOwners &= ~7;
						tag->rivalOwners |= (this->team & 7);
						this->graffitiCamPos.x = tag->marks->cameraPosition.x;
						this->graffitiCamPos.y = tag->marks->cameraPosition.y;
						this->graffitiCamPos.z = tag->marks->cameraPosition.z;
						tag->frontTagState &= ~7;
						tag->frontTagState |= (this->controllerIndex & 7);
						if (tag->stamina <= 0.0f) {
							tag->stamina = 0.0f;
							new CSprayTagTimer(this, eACTID_NOTINDEXED, eACTFLAG_NONE, this->tagQuery.tagID, &tag->frontTagState);
							this->PlayShoutVoice();
							this->PlayTagFinished();
						}
					}
				} else if (tag->stamina < tag->maxStamina && tag->stamina > 0.0f) {
					sprayed = TRUE;
					if (fresh) {
						this->sprayingTag = 1;
						this->sprayPlaying = 1;
						this->sprayFrame = 0.0f;
						this->sprayAnimation = this->SprayAnimation(&tag->marks->cameraPosition);
						this->subtractCans(1);
						this->playSpraySound();
						this->tagOutline = NULL;
						this->CreatePaintEffect(&tag->marks->position);
					}
					this->graffitiCamPos.x = tag->marks->cameraPosition.x;
					this->graffitiCamPos.y = tag->marks->cameraPosition.y;
					this->graffitiCamPos.z = tag->marks->cameraPosition.z;
					if ((tag->stamina += 0.33333334f) >= tag->maxStamina) {
						tag->stamina = tag->maxStamina;
						tag->rivalOwners = -1;
						tag->frontTagState = -1;
					}
				}
			} else if (fresh) {
				float bestDistance = 1000.0f;
				int best = -1;
				UINT i;
				for (i = 0; i < tag->GMarkCnt; i++) {
					DWORD state = tag->frontTagState >> (i * 3);
					if ((state & 7) != this->controllerIndex &&
					    IsInVolume(&this->position, tag->marks[i].volume.points)) {
						float distance;
						if (this->sprayTagId != tag->id) {
							distance = vDist(&tag->marks[i].cameraPosition, &this->position);
						} else {
							distance = vDist(&tag->marks[i].cameraPosition, &this->sprayTarget);
						}
						if (distance < bestDistance) {
							bestDistance = distance;
							best = i;
						}
					}
				}
				if (best != -1) {
					if (tag->frontTagState == -1) {
						this->outlineTagId = tag->id;
					}
					UINT shift = best * 3;
					sprayed = TRUE;
					tag->frontTagState &= ~(7 << shift);
					tag->frontTagState |= (this->controllerIndex & 7) << shift;
					tag->rivalOwners &= ~(7 << shift);
					tag->rivalOwners |= (this->team & 7) << shift;
					new CSprayTagTimer(this, eACTID_NOTINDEXED, eACTFLAG_NONE, this->tagQuery.tagID, &tag->frontTagState);
					D3DVECTOR * markPoint = &tag->marks[best].position;
					CEffectManager * child = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
					if (child != NULL) {
						child->CreateEffect(eEFFECT_PAINTMARK, markPoint, NULL);
					}
					if (this->sprayTagId != tag->id) {
						this->sprayTarget.x = tag->marks[best].cameraPosition.x;
						this->sprayTarget.y = tag->marks[best].cameraPosition.y;
						this->sprayTarget.z = tag->marks[best].cameraPosition.z;
					}
					this->graffitiCamPos.x = tag->marks[best].cameraPosition.x;
					this->graffitiCamPos.y = tag->marks[best].cameraPosition.y;
					this->graffitiCamPos.z = tag->marks[best].cameraPosition.z;
					this->subtractCans(1);
					this->playSpraySound();
					this->sprayingTag = 1;
					this->sprayPlaying = 1;
					this->sprayFrame = 0.0f;
					this->sprayAnimation = this->SprayAnimation(&tag->marks[best].cameraPosition);
					this->playSpraySound();
					this->tagOutline = tag->transformedPoints;
					if (this->IsComputerPlayer()) {
						this->sprayDelay = 0;
					}
					for (i = 0; i < tag->GMarkCnt; i++) {
						if (((tag->rivalOwners >> (i * 3)) & 7) != this->team) {
							break;
						}
					}
					if (i >= tag->GMarkCnt) {
						tag->ownerPlayer = this->controllerIndex;
						tag->graffitiWarsOwner = this->team;
					}
					PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
					if (camera != NULL && this->markOverlayShown) {
						this->markOverlayShown = 0;
						UpdateWindowSprite(camera->windowID, this->markOverlayId, NULL, eWINDOWSPRITE_REMOVE);
					}
					for (i = 0; i < tag->GMarkCnt; i++) {
						if (((tag->frontTagState >> (i * 3)) & 7) == 7) {
							break;
						}
					}
					if (i < tag->GMarkCnt) {
						this->playShortOrLongVoice();
					} else {
						if (camera != NULL) {
							if (tag->tagIndex >= 3) {
								SetWindowMissionFigures(camera->windowID, eWINDOWFIGURES_TAGS);
							}
							g_ChallengeRegionManager.SetMemberState(this->challengeRegionMember, &this->position, eCHALLENGESTATE_TAG, 0);
						}
						if (this->outlineTagId == tag->id && (UINT)tag->type >= 2) {
							this->playLongVoice3();
							if (tag->type == 4) {
								this->PlayProfKGoodJob();
							}
						} else {
							this->playShortOrLongVoice();
						}
						this->PlayTagFinished();
					}
				}
			}
		}
	} else {
		if (this->IsComputerPlayer() && !this->autoskateNoTag) {
			this->autoskateNoTag = 1;
		}
		PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
		if (this->tagOverlayShown) {
			if (camera != NULL) {
				SetWindowParts(camera->windowID, eWINDOWPART_TAGSIZE, FALSE);
			}
			this->tagOverlayShown = 0;
		}
		if (this->onExcludedTag) {
			this->onExcludedTag = 0;
		}
		if (this->markOverlayShown) {
			this->markOverlayShown = 0;
			if (camera != NULL) {
				UpdateWindowSprite(camera->windowID, this->markOverlayId, NULL, eWINDOWSPRITE_REMOVE);
			}
		}
		this->outlineTagId = -1;
	}
	if (inTag) {
		if (sprayed) {
			this->sprayTagId = this->tagQuery.tagID;
		}
	} else {
		this->sprayTagId = -1;
	}
	if (wantSpray) {
		if (sprayed) {
			this->sprayCanFrames = 180;
		}
		if (this->sprayCanFrames > 0) {
			this->sprayCanFrames--;
		}
		if (this->sprayCanFrames == 0) {
			if (this->cansGreaterOrEqual(1)) {
				this->subtractCans(1);
				this->playSpraySound();
				this->sprayingTag = 0;
				this->sprayFrame = 0.0f;
				this->tagOutline = NULL;
				this->sprayCanFrames = 180;
				this->sprayPlaying = 1;
				this->sprayAnimation = ePLAYERMOTION_SPRAY;
				return;
			}
			PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
			if (camera != NULL) {
				StartWindowCanAnimation(camera->windowID);
			}
			this->sprayCanFrames = 180;
		}
	} else if (this->sprayDelay == 0) {
		this->sprayCanFrames = 0;
	}
}

// Address: 0x0008DF80
// Status: matching
// Pushes the player out of the deepest contact with another player and gives its side, the speed of the hit
// and the other's controller and team. The result is ePLAYERCONTACT_RAMS when the player boosts into the
// other, _RAMMED when the other boosts into the player, _NONE when the hit does not count, else _PLAYER.
int CPlayer::TakePlayerContact(int * side, float * hitSpeed, float scale) {
	D3DVECTOR dir;
	float depth = 0.0f;
	float push = 0.0f;
	int result = ePLAYERCONTACT_PLAYER;
	ColliderResult * best = NULL;
	ColliderResult * contact = this->sphereQuery.results;
	if (contact != NULL) {
		do {
			if (contact->otherType == eCOLLIDERTYPE_PLAYER) {
				if (contact->depth > depth) {
					depth = contact->depth;
					dir = contact->normal;
					best = contact;
				}
				float length = vNorm(&contact->otherVelocity);
				if (length > push) {
					push = length;
				}
			}
			contact = contact->next;
		} while (contact != NULL);
		if (best != NULL) {
			this->contactPush.x = -(dir.x * depth * scale);
			this->contactPush.y = -(dir.y * depth * scale);
			this->contactPush.z = -(dir.z * depth * scale);
			if (this->contactPush.y < 0.0f) {
				this->contactPush.y = 0;
			}
		}
	}
	if (this->invulnerableTimer > 0) {
		return ePLAYERCONTACT_NONE;
	}
	if (best != NULL) {
		*side = this->PlayerContactSide(best);
		switch (best->otherCondition) {
		case ePLAYERCONDITION_TALKING:
			result = ePLAYERCONTACT_NONE;
			break;
		case ePLAYERCONDITION_INVINCIBLE:
			*hitSpeed = 1.6203704f;
			break;
		case ePLAYERCONDITION_BOOSTING:
			switch (best->selfCondition) {
			case ePLAYERCONDITION_NORMAL:
				result = ePLAYERCONTACT_RAMMED;
				break;
			case ePLAYERCONDITION_INVINCIBLE:
				result = ePLAYERCONTACT_NONE;
				break;
			case ePLAYERCONDITION_BOOSTING:
				*hitSpeed = 1.6203704f;
				break;
			}
			break;
		default:
			*hitSpeed = vNorm(&best->otherVelocity);
			switch (best->selfCondition) {
			case ePLAYERCONDITION_INVINCIBLE:
				result = ePLAYERCONTACT_NONE;
				break;
			case ePLAYERCONDITION_BOOSTING:
				result = ePLAYERCONTACT_RAMS;
				break;
			}
			break;
		}
		this->contactController = best->otherController;
		this->contactTeam = best->otherTeam;
	} else {
		*side = eHITSIDE_FRONT;
		*hitSpeed = 0;
	}
	return result;
}

// Address: 0x0020DAA0
D3DVECTOR g_bodyPoint6Offset = { 0.0f, 5.0f, 0.0f };

// Address: 0x0020DAAC
UINT g_sphereColliderPartIds[12] = {
	ePLAYERPART_FRONT, ePLAYERPART_FRONT, ePLAYERPART_FRONT,
	ePLAYERPART_RIGHT, ePLAYERPART_RIGHT, ePLAYERPART_RIGHT,
	ePLAYERPART_LEFT, ePLAYERPART_LEFT, ePLAYERPART_LEFT,
	ePLAYERPART_REAR, ePLAYERPART_REAR, ePLAYERPART_REAR
};

extern int g_vsItems[8];

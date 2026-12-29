/* JSRF Decompilation: JSRF/Stage/CSysColiManager.cpp
g_collisionManager: finds for the queries of a frame the triangles and rails in their boxes, traces segments
and spheres through them, and tests the colliders (spheres, cylinders and boxes) against each other. Also the
collision objects and rails of moving objects.
*/

#include <string.h>
#include <math.h>
#include "CSysColiManager.hpp"
#include "../../MUSASHI/CollisionPlane.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/SaveData.hpp" // g_scratchPad

float __cdecl IntersectPlanes(float * out, float * planeA, float * planeB);
float __fastcall vNormalizedEx(D3DVECTOR * out, D3DVECTOR * v);

// MUSASHI's geometry; the last value of a sphere is its radius
BOOL __fastcall SpheresOverlap(float * out, float * sphereA, float * sphereB);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __cdecl FAbs(float x);
float __cdecl FSqrt(float x);
float __cdecl fmax(float a, float b);
float __cdecl fmin(float a, float b);
void MoveCollisionTree(struct CollisionBone * root, struct Motion * anim, float time);

void  __fastcall vSum(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);

// The 12 triangles and 12 edges of a box, as numbers of its 8 corners
extern UINT g_boxTriangleCorners[36];
extern UINT g_boxEdgeCorners[24];

// Address: 0x00016040
// Status: matching
CSysColiManager::CSysColiManager() {
	// nothing checks the sizes of these lists
	this->stageCollisionQueryResults = new StageCollisionQueryResult[1500];
	this->grindPathQueryResults = new GrindPath *[600];
	this->objectQueryResults = new ObjectCollisionTriangle[600];
	this->objectGrindPathQueryResults = new ObjectGrindPathEntry[600];
	this->stageCollisionTraces = new SegmentStageHit[600];
	this->grindPathTraces = new GrindPathHit[600];
	this->objectTraces = new SegmentObjectHit[600];
	this->objectGrindPathTraces = new ObjectGrindPathHit[600];
	this->colliderResults = new ColliderResult[1000];
	for (int i = 0; i < 256; i++) {
		this->objectCollisionLists[i] = NULL;
		this->objectCollisionListEnds[i] = &this->objectCollisionLists[i];
	}
	this->objectCollisions = NULL;
	this->objectCollisionsEnd = &this->objectCollisions;
	this->objectCounter = 1;
	for (int i = 0; i < 256; i++) {
		this->objectGrindPathLists[i] = NULL;
		this->objectGrindPathListEnds[i] = &this->objectGrindPathLists[i];
	}
	this->objectGrindPathsEnd = &this->objectGrindPaths;
	this->objectGrindPaths = NULL;
	this->nextRailId = 1;
	this->stageCollisionVertices = (D3DVECTOR4 *)&g_scratchPad;
	this->transform.m_lpfSrcStrideBytes = (float *)0x10;
	this->transform.m_lpfDstStrideBytes = (float *)0x10;
	this->transform.m_lpfDst = (float *)&g_scratchPad;
}

// Address: 0x00016160
// Status: matching
// a defect: objectGrindPathTraces is not freed
CSysColiManager::~CSysColiManager() {
	operator delete(this->stageCollisionQueryResults);
	operator delete(this->grindPathQueryResults);
	operator delete(this->objectQueryResults);
	operator delete(this->objectGrindPathQueryResults);
	operator delete(this->stageCollisionTraces);
	operator delete(this->grindPathTraces);
	operator delete(this->objectTraces);
	operator delete(this->colliderResults);
}

// Address: 0x000161B0
// Status: matching
void CSysColiManager::reset() {
	this->collisionsEntries = NULL;
	this->grindPathEntries = NULL;
	this->objectCollisionEntryList = NULL;
	this->queries = NULL;
	this->collisionsEntriesTail = &this->collisionsEntries;
	this->grindPathEntriesTail = &this->grindPathEntries;
	this->objectCollisionEntryListTail = &this->objectCollisionEntryList;
	this->queriesTail = &this->queries;
	this->colliderSphereQueries = NULL;
	this->colliderCylinderQueries = NULL;
	this->colliderBoxQueries = NULL;
	this->colliderSphereQueriesEnd = &this->colliderSphereQueries;
	this->colliderCylinderQueriesEnd = &this->colliderCylinderQueries;
	this->colliderBoxQueriesEnd = &this->colliderBoxQueries;
	this->stageTraceCnt = 0;
	this->grindPathTraceCnt = 0;
	this->objectTraceCnt = 0;
	this->objectGrindPathTraceCnt = 0;
}

// Address: 0x00016200
// Status: matching
void CSysColiManager::registerStageCollisions(CollisionsEntry * ent) {
	*this->collisionsEntriesTail = ent;
	ent->next = NULL;
	this->collisionsEntriesTail = &ent->next;
}

// Address: 0x00016220
// Status: matching
void CSysColiManager::registerStageGrindPath(GrindPathEntry * ent) {
	*this->grindPathEntriesTail = ent;
	ent->next = NULL;
	this->grindPathEntriesTail = &ent->next;
}

// Address: 0x00016240
// Status: matching
void CSysColiManager::registerObjectCollisions(ObjectCollisionEntry * ent) {
	*this->objectCollisionEntryListTail = ent;
	ent->next = NULL;
	this->objectCollisionEntryListTail = &ent->next;
}

// Address: 0x00016260
// Status: matching
void CSysColiManager::addQuery(CollisionQuery * query, int objectId) {
	*this->queriesTail = query;
	query->results.stageResults = NULL;
	query->objectId = objectId;
	query->results.stageResultCnt = 0;
	query->results.stageGrindPathResults = NULL;
	query->results.stageGrindPathResultCnt = 0;
	query->results.objectResults = NULL;
	query->results.objectResultCnt = 0;
	query->results.objectGrindPathResults = NULL;
	query->results.objectGrindPathResultCnt = 0;
	query->next = NULL;
	this->queriesTail = &query->next;
}

// Address: 0x000162A0
// Status: matching
void CSysColiManager::addColliderSphereQuery(ColliderSphereQuery * query) {
	*this->colliderSphereQueriesEnd = query;
	query->next = NULL;
	this->colliderSphereQueriesEnd = &query->next;
	query->results = NULL;
	query->resultsEnd = &query->results;
	query->resultCnt = 0;
	query->unused_0x18 = 0;
	query->unused_0x1C = 0;
}

// Address: 0x000162E0
// Status: matching
void CSysColiManager::addColliderCylinderQuery(ColliderCylinderQuery * query) {
	*this->colliderCylinderQueriesEnd = query;
	query->next = NULL;
	this->colliderCylinderQueriesEnd = &query->next;
	query->results = NULL;
	query->resultsEnd = &query->results;
	query->resultCnt = 0;
	query->unused_0x18 = 0;
	query->unused_0x1C = 0;
}

// Address: 0x00016320
// Status: matching
void CSysColiManager::addColliderBoxQuery(ColliderBoxQuery * query) {
	*this->colliderBoxQueriesEnd = query;
	query->next = NULL;
	this->colliderBoxQueriesEnd = &query->next;
	query->results = NULL;
	query->resultsEnd = &query->results;
	query->resultCnt = 0;
	query->unused_0x18 = 0;
	query->unused_0x1C = 0;
}

// Address: 0x00016360
// Status: matching
// In separate tests: as one condition it compiles differently.
inline BOOL CSysColiManager::AxisBoxesOverlap(AABB * boundsA, AABB * boundsB) {
	if (boundsA->min.x > boundsB->max.x) {
		return FALSE;
	}
	if (boundsA->max.x < boundsB->min.x) {
		return FALSE;
	}
	if (boundsA->min.z > boundsB->max.z) {
		return FALSE;
	}
	if (boundsA->max.z < boundsB->min.z) {
		return FALSE;
	}
	if (boundsA->min.y > boundsB->max.y) {
		return FALSE;
	}
	if (boundsA->max.y < boundsB->min.y) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x000163D0
// Status: matching
// Collects for every query the triangles of the stage in its box and, with eSURFACE_RAILS in its mask, the
// grind paths of the cells under it. The grid has 32 by 32 cells of 128 units and repeats.
void CSysColiManager::QueryStage() {
	CollisionQuery * query = this->queries;
	this->stageResultCnt = 0;
	this->stageGrindPathResultCnt = 0;
	for (; query != NULL; query = query->next) {
		for (CollisionsEntry * entry = this->collisionsEntries; entry != NULL; entry = entry->next) {
			for (UINT g = 0; g < entry->header->groupCnt; g++) {
				CollisionModelGroup * group = &entry->header->groups[g];
				if (!(group->bounds.min.x > query->bounds.max.x || group->bounds.max.x < query->bounds.min.x ||
				      group->bounds.min.z > query->bounds.max.z || group->bounds.max.z < query->bounds.min.z ||
				      group->bounds.min.y > query->bounds.max.y || group->bounds.max.y < query->bounds.min.y)) {
					for (UINT m = 0; m < group->modelCnt; m++) {
						CollisionModel * model = &group->models[m];
						if (!(model->bounds.min.x > query->bounds.max.x || model->bounds.max.x < query->bounds.min.x ||
						      model->bounds.min.z > query->bounds.max.z || model->bounds.max.z < query->bounds.min.z ||
						      model->bounds.min.y > query->bounds.max.y || model->bounds.max.y < query->bounds.min.y)) {
							PushMatrix();
							LoadMatrix(model->transform);
							this->transform.m_lpfSrc = (float *)model->vertices;
							TransformVertices(&this->transform, model->vertexCnt);
							PopMatrix();
							for (UINT t = 0; t < model->triangleCnt; t++) {
								CollisionTriangle * triangle = &model->triangles[t];
								if ((triangle->flags & query->mask & 0xFFFF) != 0) {
									UINT index[3];
									index[0] = triangle->vertexIndices & 0x3FF;
									index[1] = (triangle->vertexIndices >> 10) & 0x3FF;
									index[2] = (triangle->vertexIndices >> 20) & 0x3FF;
									UINT flags = triangle->flags;
									UINT select[6];
									select[0] = (flags >> 16) & 3;
									select[1] = (flags >> 18) & 3;
									select[2] = (flags >> 20) & 3;
									select[3] = (flags >> 22) & 3;
									select[4] = (flags >> 24) & 3;
									select[5] = (flags >> 26) & 3;
									AABB * bounds = &this->stageCollisionQueryResults[this->stageResultCnt].bounds;
									bounds->min.x = this->stageCollisionVertices[index[select[0]]].x;
									bounds->min.y = this->stageCollisionVertices[index[select[2]]].y;
									bounds->min.z = this->stageCollisionVertices[index[select[4]]].z;
									bounds->max.x = this->stageCollisionVertices[index[select[1]]].x;
									bounds->max.y = this->stageCollisionVertices[index[select[3]]].y;
									float maxZ = this->stageCollisionVertices[index[select[5]]].z;
									bounds->max.z = maxZ;
									if (!(bounds->min.x > query->bounds.max.x || bounds->max.x < query->bounds.min.x ||
									      bounds->min.z > query->bounds.max.z || maxZ < query->bounds.min.z ||
									      bounds->min.y > query->bounds.max.y || bounds->max.y < query->bounds.min.y)) {
										StageCollisionQueryResult * result = &this->stageCollisionQueryResults[this->stageResultCnt];
										if (query->results.stageResults == NULL) {
											query->results.stageResults = result;
										}
										result->triangleVertices[0].x = this->stageCollisionVertices[index[0]].x;
										result->triangleVertices[0].y = this->stageCollisionVertices[index[0]].y;
										result->triangleVertices[0].z = this->stageCollisionVertices[index[0]].z;
										result->triangleVertices[1].x = this->stageCollisionVertices[index[1]].x;
										result->triangleVertices[1].y = this->stageCollisionVertices[index[1]].y;
										result->triangleVertices[1].z = this->stageCollisionVertices[index[1]].z;
										result->triangleVertices[2].x = this->stageCollisionVertices[index[2]].x;
										result->triangleVertices[2].y = this->stageCollisionVertices[index[2]].y;
										result->triangleVertices[2].z = this->stageCollisionVertices[index[2]].z;
										result->flags = triangle->flags & 0xFFFF;
										result->attribute = triangle->flags >> 28;
										result->planeMade = 0;
										query->results.stageResultCnt++;
										this->stageResultCnt++;
									}
								}
							}
						}
					}
				}
			}
		}
		int cellX0 = (int)floor(query->bounds.min.x);
		int floorZ = (int)floor(query->bounds.min.z);
		int cellX1 = (int)ceil(query->bounds.max.x);
		int cellZ1 = (int)ceil(query->bounds.max.z);
		cellX0 >>= 7;
		cellX1 >>= 7;
		cellZ1 >>= 7;
		if ((query->mask & eSURFACE_RAILS) != 0) {
			for (int z = floorZ >> 7; z <= cellZ1; z++) {
				for (int x = cellX0; x <= cellX1; x++) {
					UINT cell = (z & 0x1F) * 0x20 + (x & 0x1F);
					for (GrindPathEntry * entry = this->grindPathEntries; entry != NULL; entry = entry->next) {
						GrindPathGroup * group = &(*entry->header)[cell];
						if (group->grindPaths != NULL) {
							for (UINT k = 0; k < group->cnt; k++) {
								GrindPath * path = group->grindPaths[k];
								if (!(path->bounds.min.x > query->bounds.max.x || path->bounds.max.x < query->bounds.min.x ||
								      path->bounds.min.z > query->bounds.max.z || path->bounds.max.z < query->bounds.min.z ||
								      path->bounds.min.y > query->bounds.max.y || path->bounds.max.y < query->bounds.min.y)) {
									GrindPath * * slot = &this->grindPathQueryResults[this->stageGrindPathResultCnt];
									if (query->results.stageGrindPathResults == NULL) {
										query->results.stageGrindPathResults = slot;
									}
									*slot = path;
									query->results.stageGrindPathResultCnt++;
									this->stageGrindPathResultCnt++;
								}
							}
						}
					}
				}
			}
		}
	}
}

// Address: 0x000169D0
// Status: matching
// depth, if given, gets how deep the spheres overlap.
BOOL CSysColiManager::SpheresTouch(float * sphereA, float * sphereB, float * depth) {
	float distanceSquared;
	if (SpheresOverlap(&distanceSquared, sphereA, sphereB)) {
		if (depth != NULL) {
			*depth = (sphereA[3] + sphereB[3]) - FSqrt(distanceSquared);
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00016A30
// Status: matching
// Whether a sphere touches a capsule: two end points and a radius. depth gets the distance of the sphere's
// centre from the axis or, at an end, how deep the two overlap.
BOOL CSysColiManager::SphereTouchesCapsule(float * sphere, float * capsule, float * depth) {
	float line[12];
	float closest[3];
	float distance;
	struct {
		D3DVECTOR center;
		float     radius;
	} end;
	float * tip = capsule + 3;
	MakeSegment(line, capsule, tip);
	distance = DistanceToLine(closest, sphere, line);
	if (distance > sphere[3] + capsule[6]) {
		return FALSE;
	}
	if (IsPointBetween(line, closest)) {
		if (depth != NULL) {
			*depth = distance;
		}
		return TRUE;
	}
	end.center = *(D3DVECTOR *)capsule;
	end.radius = capsule[6];
	if (this->SpheresTouch(sphere, &end.center.x, &distance)) {
		if (depth != NULL) {
			*depth = distance;
		}
		return TRUE;
	}
	end.center = *(D3DVECTOR *)tip;
	end.radius = capsule[6];
	if (this->SpheresTouch(sphere, &end.center.x, &distance)) {
		if (depth != NULL) {
			*depth = distance;
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x001EB9B8
UINT g_boxTriangleCorners[36] = { 0, 1, 2, 0, 2, 3, 0, 3, 7, 0, 7, 4, 0, 4, 5, 0, 5, 1, 1, 5, 6, 1, 6, 2, 2, 7, 3, 2, 6, 7, 4, 7, 6, 4, 6, 5 };

// Address: 0x001EBA48
UINT g_boxEdgeCorners[24] = { 0, 1, 1, 2, 2, 3, 3, 0, 0, 4, 1, 5, 2, 6, 3, 7, 4, 5, 5, 6, 6, 7, 7, 4 };

// Address: 0x00016B40
// Status: matching
// Whether a sphere touches a box of 8 corners. depth gets the distance of the first corner from the
// sphere's centre, touched or not.
BOOL CSysColiManager::SphereTouchesBox(float * sphere, D3DVECTOR * corners, float * depth) {
	struct {
		D3DVECTOR center;
		float     radius;
	} bound;
	TrianglePlane plane[12];
	float line[12];
	float closest[3];
	D3DVECTOR offset;
	UINT i;
	vZero(&bound.center);
	for (i = 0; i < 8; i++) {
		vSum(&bound.center, &bound.center, &corners[i]);
	}
	bound.radius = 0.0f;
	bound.center.x = bound.center.x * 0.125f;
	bound.center.y = bound.center.y * 0.125f;
	bound.center.z = bound.center.z * 0.125f;
	for (i = 0; i < 8; i++) {
		bound.radius = fmax(bound.radius, vDist(&bound.center, &corners[i]));
	}
	float distanceSquared;
	if (!SpheresOverlap(&distanceSquared, sphere, &bound.center.x)) {
		return FALSE;
	}
	if (depth != NULL) {
		*depth = vDist(corners, (D3DVECTOR *)sphere);
	}
	for (i = 0; i < 8; i++) {
		if (vDist((D3DVECTOR *)sphere, &corners[i]) < sphere[3]) {
			return TRUE;
		}
	}
	for (i = 0; i < 12; i++) {
		D3DVECTOR * c2 = &corners[g_boxTriangleCorners[i * 3 + 2]];
		D3DVECTOR * c1 = &corners[g_boxTriangleCorners[i * 3 + 1]];
		D3DVECTOR * c0 = &corners[g_boxTriangleCorners[i * 3]];
		MakeTriangle((float *)&plane[i], &c0->x, &c1->x, &c2->x);
	}
	for (i = 0; i < 12; i++) {
		vDiff(&offset, &corners[g_boxTriangleCorners[i * 3]], (D3DVECTOR *)sphere);
		if (vDot(&offset, &plane[i].normal) <= 0.0f) {
			break;
		}
	}
	if (i == 12) {
		return TRUE;
	}
	for (i = 0; i < 12; i++) {
		if (DistanceToPlane(closest, sphere, (float *)&plane[i]) <= sphere[3] && IsInTriangle((float *)&plane[i], closest)) {
			return TRUE;
		}
	}
	for (i = 0; i < 12; i++) {
		MakeSegment(line, &corners[g_boxEdgeCorners[i * 2]].x, &corners[g_boxEdgeCorners[i * 2 + 1]].x);
		// a defect: this is the distance to a plane, which a segment has no value for, so chance decides
		// whether a touched edge is found
		if (DistanceToPlane(closest, sphere, line) <= sphere[3] && IsPointBetween(line, closest)) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00016DA0
// Status: matching
// Whether two capsules touch, along their axes or with an end. depth gets the distance of the axes or what
// SphereTouchesCapsule gives.
BOOL CSysColiManager::CapsulesTouch(float * capsuleA, float * capsuleB, float * depth) {
	struct {
		D3DVECTOR center;
		float     radius;
	} end;
	float pointA[3];
	float pointB[3];
	float lineA[12];
	float lineB[12];
	float * tipA = capsuleA + 3;
	MakeSegment(lineA, capsuleA, tipA);
	MakeSegment(lineB, capsuleB, capsuleB + 3);
	float distance = DistanceBetweenLines(pointA, pointB, lineA, lineB);
	if (distance > capsuleB[6] + capsuleA[6]) {
		return FALSE;
	}
	if (depth != NULL) {
		*depth = distance;
	}
	if (IsPointBetween(lineA, pointA) && IsPointBetween(lineB, pointB)) {
		return TRUE;
	} else {   // without the else it compiles differently
		end.center = *(D3DVECTOR *)capsuleA;
		end.radius = capsuleA[6];
		if (this->SphereTouchesCapsule(&end.center.x, capsuleB, depth)) {
			return TRUE;
		}
		end.center = *(D3DVECTOR *)tipA;
		end.radius = capsuleA[6];
		if (this->SphereTouchesCapsule(&end.center.x, capsuleB, depth)) {
			return TRUE;
		}
		end.center = *(D3DVECTOR *)capsuleB;
		end.radius = capsuleB[6];
		if (this->SphereTouchesCapsule(&end.center.x, capsuleA, depth)) {
			return TRUE;
		}
		end.center = *(D3DVECTOR *)(capsuleB + 3);
		end.radius = capsuleB[6];
		return this->SphereTouchesCapsule(&end.center.x, capsuleA, depth) != 0;
	}
}

// Address: 0x00016F40
// Status: matching
// Whether a capsule touches a box of 8 corners. depth gets the distance of the box's first corner from the
// capsule's first end, or from the end that touches.
BOOL CSysColiManager::CapsuleTouchesBox(ColliderCylinderPart * capsule, D3DVECTOR * corners, float * depth) {
	struct {
		D3DVECTOR center;
		float     radius;
	} bound, middle, end;
	TrianglePlane plane[12];
	float line[12];
	float edge[12];
	float closest[2][3]; // on the capsule's axis, on the box's edge
	float distanceSquared;
	UINT i;
	vZero(&bound.center);
	for (i = 0; i < 8; i++) {
		vSum(&bound.center, &bound.center, &corners[i]);
	}
	bound.radius = 0.0f;
	bound.center.x = bound.center.x * 0.125f;
	bound.center.y = bound.center.y * 0.125f;
	bound.center.z = bound.center.z * 0.125f;
	for (i = 0; i < 8; i++) {
		bound.radius = fmax(bound.radius, vDist(&bound.center, &corners[i]));
	}
	middle.center.x = (capsule->from.x + capsule->to.x) * 0.5f;
	middle.center.y = (capsule->from.y + capsule->to.y) * 0.5f;
	middle.center.z = (capsule->from.z + capsule->to.z) * 0.5f;
	middle.radius = vDist(&capsule->from, &capsule->to) * 0.5f + capsule->radius;
	if (!SpheresOverlap(&distanceSquared, &middle.center.x, &bound.center.x)) {
		return FALSE;
	}
	end.center = capsule->from;
	end.radius = capsule->radius;
	if (this->SphereTouchesBox(&end.center.x, corners, depth)) {
		return TRUE;
	}
	end.center = capsule->to;
	end.radius = capsule->radius;
	if (this->SphereTouchesBox(&end.center.x, corners, depth)) {
		return TRUE;
	}
	for (i = 0; i < 12; i++) {
		MakeTriangle((float *)&plane[i], &corners[g_boxTriangleCorners[i * 3]].x, &corners[g_boxTriangleCorners[i * 3 + 1]].x, &corners[g_boxTriangleCorners[i * 3 + 2]].x);
	}
	if (depth != NULL) {
		*depth = vDist(&capsule->from, corners);
	}
	MakeSegment(line, &capsule->from.x, &capsule->to.x);
	for (i = 0; i < 12; i++) {
		if (IntersectLinePlane(closest[0], line, (float *)&plane[i]) && IsPointBetween(line, closest[0]) && IsInTriangle((float *)&plane[i], closest[0])) {
			return TRUE;
		}
	}
	for (i = 0; i < 12; i++) {
		MakeSegment(edge, &corners[g_boxEdgeCorners[i * 2]].x, &corners[g_boxEdgeCorners[i * 2 + 1]].x);
		if (DistanceBetweenLines(closest[0], closest[1], line, edge) < capsule->radius && IsPointBetween(line, closest[0]) && IsPointBetween(edge, closest[1])) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00017220
// Status: matching
// Whether two boxes of 8 corners touch: a corner of one in the other or an edge of one through a face of the
// other. The bounding spheres are not used. depth gets the distance of the first corners.
BOOL CSysColiManager::BoxesTouch(D3DVECTOR * cornersA, D3DVECTOR * cornersB, float * depth) {
	struct {
		D3DVECTOR center;
		float     radius;
	} bound[2]; // around box A, around box B
	float point[3];
	D3DVECTOR offset;
	TrianglePlane plane[2][12]; // the faces of box A, of box B
	float edge[2][12][12]; // the edges of box A, of box B
	UINT i, j;
	vZero(&bound[0].center);
	for (i = 0; i < 8; i++) {
		vSum(&bound[0].center, &bound[0].center, &cornersA[i]);
	}
	bound[0].radius = 0.0f;
	bound[0].center.x = bound[0].center.x * 0.125f;
	bound[0].center.y = bound[0].center.y * 0.125f;
	bound[0].center.z = bound[0].center.z * 0.125f;
	for (i = 0; i < 8; i++) {
		bound[0].radius = fmax(bound[0].radius, vDist(&bound[0].center, &cornersA[i]));
	}
	vZero(&bound[1].center);
	for (i = 0; i < 8; i++) {
		vSum(&bound[1].center, &bound[1].center, &cornersB[i]);
	}
	bound[1].radius = 0.0f;
	bound[1].center.x = bound[1].center.x * 0.125f;
	bound[1].center.y = bound[1].center.y * 0.125f;
	bound[1].center.z = bound[1].center.z * 0.125f;
	for (i = 0; i < 8; i++) {
		bound[1].radius = fmax(bound[1].radius, vDist(&bound[1].center, &cornersB[i]));
	}
	for (i = 0; i < 12; i++) {
		MakeTriangle((float *)&plane[0][i], &cornersA[g_boxTriangleCorners[i * 3]].x, &cornersA[g_boxTriangleCorners[i * 3 + 1]].x, &cornersA[g_boxTriangleCorners[i * 3 + 2]].x);
	}
	for (i = 0; i < 12; i++) {
		MakeTriangle((float *)&plane[1][i], &cornersB[g_boxTriangleCorners[i * 3]].x, &cornersB[g_boxTriangleCorners[i * 3 + 1]].x, &cornersB[g_boxTriangleCorners[i * 3 + 2]].x);
	}
	if (depth != NULL) {
		*depth = vDist(cornersA, cornersB);
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 12; j++) {
			vDiff(&offset, &cornersB[g_boxTriangleCorners[j * 3]], &cornersA[i]);
			if (vDot(&offset, &plane[1][j].normal) <= 0.0f) {
				break;
			}
		}
		if (j == 12) {
			return TRUE;
		}
	}
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 12; j++) {
			vDiff(&offset, &cornersA[g_boxTriangleCorners[j * 3]], &cornersB[i]);
			if (vDot(&offset, &plane[0][j].normal) <= 0.0f) {
				break;
			}
		}
		if (j == 12) {
			return TRUE;
		}
	}
	for (i = 0; i < 12; i++) {
		MakeSegment(edge[0][i], &cornersA[g_boxEdgeCorners[i * 2]].x, &cornersA[g_boxEdgeCorners[i * 2 + 1]].x);
	}
	for (i = 0; i < 12; i++) {
		MakeSegment(edge[1][i], &cornersB[g_boxEdgeCorners[i * 2]].x, &cornersB[g_boxEdgeCorners[i * 2 + 1]].x);
	}
	for (i = 0; i < 12; i++) {
		for (j = 0; j < 12; j++) {
			if (IntersectLinePlane(point, edge[0][i], (float *)&plane[1][j]) && IsPointBetween(edge[0][i], point) && IsInTriangle((float *)&plane[1][j], point)) {
				return TRUE;
			}
		}
	}
	for (i = 0; i < 12; i++) {
		for (j = 0; j < 12; j++) {
			if (IntersectLinePlane(point, edge[1][i], (float *)&plane[0][j]) && IsPointBetween(edge[1][i], point) && IsInTriangle((float *)&plane[0][j], point)) {
				return TRUE;
			}
		}
	}
	return FALSE;
}

// Address: 0x00017670
// Status: matching
// Copies a collision tree with its children and siblings to *cursor and moves *cursor behind the copy. Each
// part gets its vertices three times: the untransformed ones and those of two frames.
void CSysColiManager::CopyCollisionTree(ObjectModelNode * * cursor, CollisionTreeNode * src) {
	if (src != NULL) {
		ObjectModelNode * node;
		for (;;) {
			node = *cursor;
			// all through *cursor: through node it compiles differently
			(*cursor)->position.x = src->position.x;
			(*cursor)->position.y = src->position.y;
			(*cursor)->position.z = src->position.z;
			(*cursor)->angles[0] = src->angles[0];
			(*cursor)->angles[1] = src->angles[1];
			(*cursor)->angles[2] = src->angles[2];
			(*cursor)->scale.x = src->scale.x;
			(*cursor)->scale.y = src->scale.y;
			(*cursor)->scale.z = src->scale.z;
			if (src->source != NULL) {
				(*cursor)->model = (ObjectCollisionModel *)(*cursor + 1);
				(*cursor)->model->frame = 0;
				(*cursor)->model->source = (D3DVECTOR *)((*cursor)->model + 1);
				(*cursor)->model->vertices[0] = (*cursor)->model->source + src->source->vertexCnt;
				(*cursor)->model->vertices[1] = (*cursor)->model->vertices[0] + src->source->vertexCnt;
				(*cursor)->model->vertexCnt = src->source->vertexCnt;
				memcpy((*cursor)->model->source, src->source->vertices, src->source->vertexCnt * sizeof(D3DVECTOR));
				memcpy((*cursor)->model->vertices[0], src->source->vertices, src->source->vertexCnt * sizeof(D3DVECTOR));
				memcpy((*cursor)->model->vertices[1], src->source->vertices, src->source->vertexCnt * sizeof(D3DVECTOR));
				(*cursor)->model->triangles = (ObjectModelTriangle *)((*cursor)->model->vertices[1] + src->source->vertexCnt);
				(*cursor)->model->triangleCnt = src->source->triangleCnt;
				memcpy((*cursor)->model->triangles, src->source->triangles, src->source->triangleCnt * sizeof(ObjectModelTriangle));
				*cursor = (ObjectModelNode *)((*cursor)->model->triangles + src->source->triangleCnt);
			} else {
				(*cursor)->model = NULL;
				*cursor = *cursor + 1;
			}
			if (src->child != NULL) {
				node->child = *cursor;
				CopyCollisionTree(cursor, src->child);
			} else {
				node->child = NULL;
			}
			src = src->next;
			if (src == NULL) {
				break;
			}
			node->next = *cursor;
		}
		node->next = NULL;
	}
}

// Address: 0x00017860
// Status: matching
// The size of a tree's copy
int CSysColiManager::CollisionTreeSize(CollisionTreeNode * node) {
	int size = 0;
	for (; node != NULL; node = node->next) {
		size += sizeof(CollisionTreeNode);
		if (node->source != NULL) {
			size += sizeof(ObjectCollisionModel) + node->source->vertexCnt * 3 * sizeof(D3DVECTOR) + node->source->triangleCnt * sizeof(ObjectModelTriangle);
		}
		size += CollisionTreeSize(node->child);
	}
	return size;
}

// Address: 0x000178B0
// Status: matching
void CSysColiManager::MoveObjectCollision(ObjectCollisionNode * collision, Motion * motion, float frame) {
	MoveCollisionTree((CollisionBone *)collision->model, motion, frame);
}

// Address: 0x000178D0
// Status: matching
void CSysColiManager::RemoveObject(ObjectCollisionNode * node) {
	if (node == NULL) {
		return;
	}
	if (node->bucketPrev != NULL) {
		*node->bucketPrev = node->bucketNext;
		if (node->bucketNext != NULL) {
			node->bucketNext->bucketPrev = node->bucketPrev;
		} else {
			this->objectCollisionListEnds[node->id & 0xFF] = node->bucketPrev;
		}
	}
	if (node->prev != NULL) {
		*node->prev = node->next;
		if (node->next != NULL) {
			node->next->prev = node->prev;
			operator delete(node);
			return;
		}
		this->objectCollisionsEnd = node->prev;
	}
	operator delete(node);
}

// Address: 0x00017940
// Status: matching
// Notes one that stands on the object, up to four in a frame.
void CSysColiManager::AddRider(UINT id, int actId, D3DVECTOR * position, float weight) {
	for (ObjectCollisionNode * node = this->objectCollisionLists[id & 0xFF]; node != NULL; node = node->bucketNext) {
		if (node->id == id) {
			UINT n = node->riderCnt;
			if (n < 4) {
				ObjectRider * rider = &node->riders[n];
				rider->actId = actId;
				rider->position = *position;
				rider->weight = weight;
				node->riderCnt = node->riderCnt + 1;
			}
			return;
		}
	}
}

// Address: 0x000179B0
// Status: matching
ObjectGrindPathNode * CSysColiManager::FindGrindPathNode(UINT id) {
	for (ObjectGrindPathNode * node = this->objectGrindPathLists[id & 0xFF]; node != NULL; node = node->bucketNext) {
		if (node->id == id) {
			return node;
		}
	}
	return NULL;
}

// Address: 0x000179E0
// Status: matching
// Notes one that grinds the rail, up to four in a frame.
void CSysColiManager::AddRailRider(UINT id, int actId, int segment, float t, float weight, BOOL backwards) {
	for (ObjectGrindPathNode * node = this->objectGrindPathLists[id & 0xFF]; node != NULL; node = node->bucketNext) {
		if (node->id == id) {
			if (node->riderCnt < 4) {
				RailRider * rider = &node->riders[node->riderCnt];
				rider->actId = actId;
				rider->segment = segment;
				rider->t = t;
				rider->weight = weight;
				rider->backwards = backwards;
				node->riderCnt++;
			}
			return;
		}
	}
}

// Address: 0x00017A50
// Status: matching
void CSysColiManager::SegmentBounds(AABB * out, D3DVECTOR * a, D3DVECTOR * b) {
	out->min = *a;
	out->max = *a;
	out->min.x = fmin(out->min.x, b->x);
	out->max.x = fmax(out->max.x, b->x);
	out->min.y = fmin(out->min.y, b->y);
	out->max.y = fmax(out->max.y, b->y);
	out->min.z = fmin(out->min.z, b->z);
	out->max.z = fmax(out->max.z, b->z);
}

// Address: 0x00017AF0
// Status: matching
void CSysColiManager::SegmentBoundsGrown(AABB * out, D3DVECTOR * a, D3DVECTOR * b, float extent) {
	out->min = *a;
	out->max = *a;
	out->min.x = fmin(out->min.x, b->x);
	out->max.x = fmax(out->max.x, b->x);
	out->min.y = fmin(out->min.y, b->y);
	out->max.y = fmax(out->max.y, b->y);
	out->min.z = fmin(out->min.z, b->z);
	out->max.z = fmax(out->max.z, b->z);
	out->min.x = out->min.x - extent;
	out->min.y = out->min.y - extent;
	out->min.z = out->min.z - extent;
	out->max.x = extent + out->max.x;
	out->max.y = extent + out->max.y;
	out->max.z = extent + out->max.z;
}

// Address: 0x00017BC0
// Status: matching
void CSysColiManager::TriangleBounds(AABB * out, D3DVECTOR * a, D3DVECTOR * b, D3DVECTOR * c) {
	out->min = *a;
	out->max = *a;
	out->min.x = fmin(out->min.x, b->x);
	out->max.x = fmax(out->max.x, b->x);
	out->min.y = fmin(out->min.y, b->y);
	out->max.y = fmax(out->max.y, b->y);
	out->min.z = fmin(out->min.z, b->z);
	out->max.z = fmax(out->max.z, b->z);
	out->min.x = fmin(out->min.x, c->x);
	out->max.x = fmax(out->max.x, c->x);
	out->min.y = fmin(out->min.y, c->y);
	out->max.y = fmax(out->max.y, c->y);
	out->min.z = fmin(out->min.z, c->z);
	out->max.z = fmax(out->max.z, c->z);
}

// Address: 0x00017CC0
// Status: matching
void CSysColiManager::PointsBounds(AABB * outBounds, D3DVECTOR * points, UINT cnt) {
	if (outBounds != NULL && points != NULL && cnt > 0) {
		outBounds->min = points[0];
		outBounds->max = points[0];
		for (UINT i = 1; i < cnt; i++) {
			outBounds->min.x = fmin(outBounds->min.x, points[i].x);
			outBounds->max.x = fmax(outBounds->max.x, points[i].x);
			outBounds->min.y = fmin(outBounds->min.y, points[i].y);
			outBounds->max.y = fmax(outBounds->max.y, points[i].y);
			outBounds->min.z = fmin(outBounds->min.z, points[i].z);
			outBounds->max.z = fmax(outBounds->max.z, points[i].z);
		}
	}
}

// Address: 0x00017D90
// Status: matching
void CSysColiManager::makeAABB(AABB * outBounds, D3DVECTOR * inBounds, UINT count, float extent) {
	PointsBounds(outBounds, inBounds, count);
	outBounds->min.x = outBounds->min.x - extent;
	outBounds->min.y = outBounds->min.y - extent;
	outBounds->min.z = outBounds->min.z - extent;
	outBounds->max.x = extent + outBounds->max.x;
	outBounds->max.y = extent + outBounds->max.y;
	outBounds->max.z = extent + outBounds->max.z;
}

// Address: 0x00017DF0
// Status: matching
void CSysColiManager::PathBounds(AABB * bounds, GrindPathNode * points, UINT count) {
	if (bounds != NULL && points != NULL && count > 0) {
		bounds->min = points[0].pos;
		bounds->max = points[0].pos;
		for (UINT i = 1; i < count; i++) {
			bounds->min.x = fmin(bounds->min.x, points[i].pos.x);
			bounds->max.x = fmax(bounds->max.x, points[i].pos.x);
			bounds->min.y = fmin(bounds->min.y, points[i].pos.y);
			bounds->max.y = fmax(bounds->max.y, points[i].pos.y);
			bounds->min.z = fmin(bounds->min.z, points[i].pos.z);
			bounds->max.z = fmax(bounds->max.z, points[i].pos.z);
		}
	}
}

// Address: 0x00017EC0
// Status: matching
// Grows a sphere to the smallest that also holds the other.
void CSysColiManager::GrowSphere(D3DVECTOR4 * sphere, D3DVECTOR4 * other) {
	float dist = vDist((D3DVECTOR *)sphere, (D3DVECTOR *)other);
	if (!(dist + other->w < sphere->w)) {
		if (dist + sphere->w < other->w) {
			sphere->x = other->x;
			sphere->y = other->y;
			sphere->z = other->z;
			sphere->w = other->w;
			return;
		}
		float radius = (dist + sphere->w + other->w) * 0.5f;
		float t = (radius - sphere->w) / dist;
		sphere->x = (other->x - sphere->x) * t + sphere->x;
		sphere->y = (other->y - sphere->y) * t + sphere->y;
		sphere->z = (other->z - sphere->z) * t + sphere->z;
		sphere->w = radius;
	}
}

// Address: 0x00017F60
// Status: matching
void CSysColiManager::SphereColliderBounds(ColliderSphere * collider) {
	if (collider != NULL && collider->parts != NULL) {
		collider->bounds = collider->parts[0].sphere;
		for (UINT i = 1; i < collider->partCnt; i++) {
			GrowSphere(&collider->bounds, &collider->parts[i].sphere);
		}
	}
}

// Address: 0x00017FD0
// Status: matching
void CSysColiManager::CylinderColliderBounds(ColliderCylinder * collider) {
	if (collider != NULL && collider->parts != NULL) {
		D3DVECTOR4 end;
		*(D3DVECTOR *)&collider->bounds = collider->parts[0].from;
		collider->bounds.w = collider->parts[0].radius;
		*(D3DVECTOR *)&end = collider->parts[0].to;
		end.w = collider->parts[0].radius;
		GrowSphere(&collider->bounds, &end);
		for (UINT i = 0; i < collider->partCnt; i++) {
			end.w = collider->parts[i].radius;
			*(D3DVECTOR *)&end = collider->parts[i].from;
			GrowSphere(&collider->bounds, &end);
			*(D3DVECTOR *)&end = collider->parts[i].to;
			GrowSphere(&collider->bounds, &end);
		}
	}
}

// Address: 0x000180C0
// Status: matching
void CSysColiManager::SphereOfCorners(D3DVECTOR4 * sphere, D3DVECTOR * corners) {
	UINT i;
	*(D3DVECTOR *)sphere = corners[0];
	for (i = 1; i < 8; i++) {
		sphere->x += corners[i].x;
		sphere->y += corners[i].y;
		sphere->z += corners[i].z;
	}
	sphere->x = sphere->x * 0.125f;
	sphere->y = sphere->y * 0.125f;
	sphere->z = sphere->z * 0.125f;
	sphere->w = vDist((D3DVECTOR *)sphere, corners);
	for (i = 1; i < 8; i++) {
		float d = vDist((D3DVECTOR *)sphere, &corners[i]);
		if (sphere->w < d) {
			sphere->w = d;
		}
	}

}

// Address: 0x000181F0
// Status: matching
void CSysColiManager::BoxColliderBounds(ColliderBox * collider) {
	if (collider != NULL && collider->parts != NULL) {
		D3DVECTOR4 sphere;
		SphereOfCorners(&collider->bounds, collider->parts[0].corners);
		for (UINT i = 1; i < collider->partCnt; i++) {
			SphereOfCorners(&sphere, collider->parts[i].corners);
			GrowSphere(&collider->bounds, &sphere);
		}
	}
}

static inline BOOL BoxesOverlap(AABB * boundsA, AABB * boundsB) {
	if (boundsA->min.x > boundsB->max.x) {
		return FALSE;
	}
	if (boundsA->max.x < boundsB->min.x) {
		return FALSE;
	}
	if (boundsA->min.z > boundsB->max.z) {
		return FALSE;
	}
	if (boundsA->max.z < boundsB->min.z) {
		return FALSE;
	}
	if (boundsA->min.y > boundsB->max.y) {
		return FALSE;
	}
	if (boundsA->max.y < boundsB->min.y) {
		return FALSE;
	}
	return TRUE;
}

// Address: 0x00018260
// Status: matching
// Records the triangles of a query's results that the segment crosses from the front, in the manager's
// buffers; hits gets the first of the stage and of the objects. Returns whether there is one.
BOOL CSysColiManager::TraceSegment(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, SegmentHits * hits, UINT mask, int objectId) {
	UINT i;
	BOOL        result;
	D3DVECTOR   hit;
	D3DVECTOR   projected;
	D3DVECTOR   up = { 0.0f, 1.0f, 0.0f };
	AABB        seg;
	LineSegment line;
	if (hits == NULL) {
		return FALSE;
	}
	SegmentBounds(&seg, from, to);
	hits->stage = NULL;
	hits->stageCnt = 0;
	hits->object = NULL;
	hits->objectCnt = 0;
	result = FALSE;
	MakeSegment((float *)&line, (float *)from, (float *)to);
	for (i = 0; i < candidates->stageResultCnt; i++) {
		if ((mask & candidates->stageResults[i].flags) != 0 && AxisBoxesOverlap(&seg, &candidates->stageResults[i].bounds)) {
			StageCollisionQueryResult * tri = &candidates->stageResults[i];
			// planeMade is never set, so every trace makes the plane and the edges again
			if (tri->planeMade == 0) {
				MakeTriangle((float *)&tri->trianglePlane, (float *)&tri->triangleVertices[0], (float *)&tri->triangleVertices[1], (float *)&tri->triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[0], (float *)&candidates->stageResults[i].triangleVertices[0], (float *)&candidates->stageResults[i].triangleVertices[1]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[1], (float *)&candidates->stageResults[i].triangleVertices[1], (float *)&candidates->stageResults[i].triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[2], (float *)&candidates->stageResults[i].triangleVertices[2], (float *)&candidates->stageResults[i].triangleVertices[0]);
			}
			TrianglePlane * plane = &candidates->stageResults[i].trianglePlane;
			if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)plane) && IsPointBetween((float *)&line, (float *)&hit) && IsInTriangle((float *)plane, (float *)&hit) && vDot((D3DVECTOR *)&plane->normal, (D3DVECTOR *)&line.direction) <= 0.0f) {
				SegmentStageHit * out = (SegmentStageHit *)this->stageCollisionTraces + this->stageTraceCnt;
				result = TRUE;
				if (hits->stage == NULL) {
					hits->stage = out;
				}
				out->vertices[0] = candidates->stageResults[i].triangleVertices[0];
				out->vertices[1] = candidates->stageResults[i].triangleVertices[1];
				out->vertices[2] = candidates->stageResults[i].triangleVertices[2];
				out->flags = candidates->stageResults[i].flags;
				out->attribute = candidates->stageResults[i].attribute;
				out->distance = vDist(from, &hit);
				DistanceToPlane((float *)&projected, (float *)to, (float *)plane);
				out->point.x = hit.x;
				out->point.y = hit.y;
				out->point.z = hit.z;
				out->normal.x = plane->normal.x;
				out->normal.y = plane->normal.y;
				out->normal.z = plane->normal.z;
				out->offset.x = projected.x - to->x;
				out->offset.y = projected.y - to->y;
				out->offset.z = projected.z - to->z;
				hits->stageCnt = hits->stageCnt + 1;
				this->stageTraceCnt++;
			}
		}
	}
	for (i = 0; i < candidates->objectResultCnt; i++) {
		if ((objectId < 0 || candidates->objectResults[i].objectId < 0 || objectId != candidates->objectResults[i].objectId) && (candidates->objectResults[i].flags & mask) != 0
			&& BoxesOverlap(&seg, &candidates->objectResults[i].bounds)) {
			if (candidates->objectResults[i].planeMade == 0) {
				MakeTriangle((float *)&candidates->objectResults[i].plane, (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[0], (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4]);
				MakeSegment((float *)&candidates->objectResults[i].segments[1], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[2], (float *)&candidates->objectResults[i].vertices[5], (float *)&candidates->objectResults[i].vertices[3]);
				if ((candidates->objectResults[i].flags & eSURFACE_BYSLOPE) != 0) {
					if (vDot((D3DVECTOR *)&candidates->objectResults[i].plane.normal, &up) > 0.7071) {
						candidates->objectResults[i].flags = eSURFACE_FLOOR;
					} else {
						candidates->objectResults[i].flags = eSURFACE_WALL;
					}
					if ((candidates->objectResults[i].flags & mask) == 0) {
						continue;
					}
				}
			}
			TrianglePlane * plane = &candidates->objectResults[i].plane;
			if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)plane) && IsPointBetween((float *)&line, (float *)&hit) && IsInTriangle((float *)plane, (float *)&hit) && vDot((D3DVECTOR *)&plane->normal, (D3DVECTOR *)&line.direction) < 0.0f) {
				SegmentObjectHit * out = (SegmentObjectHit *)this->objectTraces + this->objectTraceCnt;
				result = TRUE;
				if (hits->object == NULL) {
					hits->object = out;
				}
				out->vertices[0] = candidates->objectResults[i].vertices[0];
				out->vertices[1] = candidates->objectResults[i].vertices[1];
				out->vertices[2] = candidates->objectResults[i].vertices[2];
				out->vertices[3] = candidates->objectResults[i].vertices[3];
				out->vertices[4] = candidates->objectResults[i].vertices[4];
				out->vertices[5] = candidates->objectResults[i].vertices[5];
				out->flags = candidates->objectResults[i].flags;
				out->attribute = candidates->objectResults[i].attribute;
				out->distance = vDist(from, &hit);
				DistanceToPlane((float *)&projected, (float *)to, (float *)plane);
				out->point.x = hit.x;
				out->point.y = hit.y;
				out->point.z = hit.z;
				out->normal.x = plane->normal.x;
				out->normal.y = plane->normal.y;
				out->normal.z = plane->normal.z;
				out->offset.x = projected.x - to->x;
				out->offset.y = projected.y - to->y;
				out->offset.z = projected.z - to->z;
				out->objectId = candidates->objectResults[i].collisionId;
				hits->objectCnt = hits->objectCnt + 1;
				this->objectTraceCnt++;
			}
		}
	}
	return result;
}

// Address: 0x00018870
// Status: matching
// How far a point in the sphere around b has to move against dir, a unit vector, to leave the sphere
float CSysColiManager::RaySphere(float * a, float * b, D3DVECTOR * dir, float radius) {
	D3DVECTOR d;
	d.x = a[0] - b[0];
	d.y = a[1] - b[1];
	d.z = a[2] - b[2];
	float t = vDot(&d, dir);
	float disc = t * t + (((radius * radius - d.x * d.x) - d.y * d.y) - d.z * d.z);
	if (!(disc < 0.0f)) {
		disc = FSqrt(disc);
	}
	disc = fmin(-disc - t, disc - t);
	return -disc;
}

inline BOOL SameEntries(GrindPath * * a, GrindPath * * b, UINT count) {
	for (UINT n = 0; n < count; n++) {
		if (a[n] != b[n]) {
			return FALSE;
		}
	}
	return TRUE;
}

// Whether the segment line passes within extent of the piece of a stage rail that ends at node
// k: the test of one piece in FindRails. edge is the piece, toCorner the two directions
// across it, hitOnEdge the point of the piece nearest the segment.
// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes, and the test written in FindRails as a block left by a goto takes the helper's copy out of the fold)
static __forceinline BOOL stagePieceHit(CSysColiManager * self, GrindPath * path, UINT k, LineSegment * line, AABB * queryBounds, float extent, BOOL allowBack, D3DVECTOR * toCorner, LineSegment * edge, D3DVECTOR * hitOnEdge) {
	AABB      pieceBounds;
	CollisionPlane plane;
	D3DVECTOR corner[2];
	D3DVECTOR hitOnLine;
	UINT      j;

	self->SegmentBounds(&pieceBounds, &path->nodes[k - 1].pos, &path->nodes[k].pos);
	if (!(queryBounds->min.x > pieceBounds.max.x || queryBounds->max.x < pieceBounds.min.x
		|| queryBounds->min.z > pieceBounds.max.z || queryBounds->max.z < pieceBounds.min.z
		|| queryBounds->min.y > pieceBounds.max.y || queryBounds->max.y < pieceBounds.min.y)) {
		MakeSegment((float *)edge, (float *)&path->nodes[k - 1].pos, (float *)&path->nodes[k].pos);
		plane.point.x = path->nodes[k - 1].pos.x;
		plane.point.y = path->nodes[k - 1].pos.y;
		plane.point.z = path->nodes[k - 1].pos.z;
		plane.normal = *(D3DVECTOR *)&edge->direction;
		vNormalized(&plane.normal, &plane.normal);
		plane.distance = vDot(&plane.point, &plane.normal);
		corner[0].x = plane.point.x + path->nodes[k - 1].normal.x;
		corner[0].y = plane.point.y + path->nodes[k - 1].normal.y;
		corner[0].z = plane.point.z + path->nodes[k - 1].normal.z;
		corner[1].x = plane.point.x + path->nodes[k].normal.x;
		corner[1].y = plane.point.y + path->nodes[k].normal.y;
		corner[1].z = plane.point.z + path->nodes[k].normal.z;
		DistanceToPlane((float *)&corner[0], (float *)&corner[0], (float *)&plane);
		DistanceToPlane((float *)&corner[1], (float *)&corner[1], (float *)&plane);
		toCorner[0].x = corner[0].x - plane.point.x;
		toCorner[0].y = corner[0].y - plane.point.y;
		toCorner[0].z = corner[0].z - plane.point.z;
		toCorner[1].x = corner[1].x - plane.point.x;
		toCorner[1].y = corner[1].y - plane.point.y;
		toCorner[1].z = corner[1].z - plane.point.z;
		vNormalized(&toCorner[0], &toCorner[0]);
		vNormalized(&toCorner[1], &toCorner[1]);
		for (j = 0; j < 2; j++) {
			if (!(toCorner[j].y < 0.0f) && (vDot((D3DVECTOR *)&line->direction, &toCorner[j]) <= 0.0f || allowBack != 0)) {
				plane.normal.x = toCorner[j].x;
				plane.normal.y = toCorner[j].y;
				plane.normal.z = toCorner[j].z;
				plane.distance = vDot(&plane.point, &plane.normal);
				if (IntersectLinePlane((float *)&hitOnLine, (float *)line, (float *)&plane) && DistanceToLine((float *)hitOnEdge, (float *)&hitOnLine, (float *)edge) < extent
					&& IsPointBetween((float *)line, (float *)&hitOnLine) && IsPointBetween((float *)edge, (float *)hitOnEdge)) {
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

// The same test for a piece of an object's rail, whose nodes are an array.
// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes, and the test written in FindRails as a block left by a goto takes the helper's copy out of the fold)
static __forceinline BOOL objectPieceHit(CSysColiManager * self, GrindPathNode * nodes, UINT k, LineSegment * line, AABB * queryBounds, float extent, BOOL allowBack, D3DVECTOR * toCorner, LineSegment * edge, D3DVECTOR * hitOnEdge) {
	AABB      pieceBounds;
	CollisionPlane plane;
	D3DVECTOR corner[2];
	D3DVECTOR hitOnLine;
	UINT      j;

	self->SegmentBounds(&pieceBounds, &nodes[k - 1].pos, &nodes[k].pos);
	if (!(queryBounds->min.x > pieceBounds.max.x || queryBounds->max.x < pieceBounds.min.x
		|| queryBounds->min.z > pieceBounds.max.z || queryBounds->max.z < pieceBounds.min.z
		|| queryBounds->min.y > pieceBounds.max.y || queryBounds->max.y < pieceBounds.min.y)) {
		MakeSegment((float *)edge, (float *)&nodes[k - 1].pos, (float *)&nodes[k].pos);
		plane.point.x = nodes[k - 1].pos.x;
		plane.point.y = nodes[k - 1].pos.y;
		plane.point.z = nodes[k - 1].pos.z;
		plane.normal = *(D3DVECTOR *)&edge->direction;
		vNormalized(&plane.normal, &plane.normal);
		plane.distance = vDot(&plane.point, &plane.normal);
		corner[0].x = plane.point.x + nodes[k - 1].normal.x;
		corner[0].y = plane.point.y + nodes[k - 1].normal.y;
		corner[0].z = plane.point.z + nodes[k - 1].normal.z;
		corner[1].x = plane.point.x + nodes[k].normal.x;
		corner[1].y = plane.point.y + nodes[k].normal.y;
		corner[1].z = plane.point.z + nodes[k].normal.z;
		DistanceToPlane((float *)&corner[0], (float *)&corner[0], (float *)&plane);
		DistanceToPlane((float *)&corner[1], (float *)&corner[1], (float *)&plane);
		toCorner[0].x = corner[0].x - plane.point.x;
		toCorner[0].y = corner[0].y - plane.point.y;
		toCorner[0].z = corner[0].z - plane.point.z;
		toCorner[1].x = corner[1].x - plane.point.x;
		toCorner[1].y = corner[1].y - plane.point.y;
		toCorner[1].z = corner[1].z - plane.point.z;
		vNormalized(&toCorner[0], &toCorner[0]);
		vNormalized(&toCorner[1], &toCorner[1]);
		for (j = 0; j < 2; j++) {
			if (!(toCorner[j].y < 0.0f) && (vDot((D3DVECTOR *)&line->direction, &toCorner[j]) <= 0.0f || allowBack != 0)) {
				plane.normal.x = toCorner[j].x;
				plane.normal.y = toCorner[j].y;
				plane.normal.z = toCorner[j].z;
				plane.distance = vDot(&plane.point, &plane.normal);
				if (IntersectLinePlane((float *)&hitOnLine, (float *)line, (float *)&plane) && DistanceToLine((float *)hitOnEdge, (float *)&hitOnLine, (float *)edge) < extent
					&& IsPointBetween((float *)line, (float *)&hitOnLine) && IsPointBetween((float *)edge, (float *)hitOnEdge)) {
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

// Address: 0x00018920
// Status: matching
// Records the rails of a query's results that the segment passes within extent. mask is an eFINDRAILS.
// backwards tells that the rail runs against dirA or, where it is nearly upright, against dirB.
// Returns whether there is one.
BOOL CSysColiManager::FindRails(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, float extent, GrindPathHits * hits, D3DVECTOR * dirA, D3DVECTOR * dirB, UINT mask, int objectId) {
	LineSegment line;
	AABB        queryBounds;
	D3DVECTOR   up;
	D3DVECTOR   localA;
	D3DVECTOR   localB;
	D3DVECTOR   toCorner[2];
	BOOL        result;
	BOOL        allowBack;
	UINT        i;
	UINT        k;

	if (hits == NULL) {
		return FALSE;
	}
	hits->stage = NULL;
	hits->stageCnt = 0;
	result = FALSE;
	MakeSegment((float *)&line, (float *)from, (float *)to);
	SegmentBoundsGrown(&queryBounds, from, to, extent);
	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	if (dirA == NULL) {
		localA.x = line.direction.x;
		localA.y = line.direction.y;
		localA.z = line.direction.z;
		dirA = &localA;
	}
	if (dirB == NULL) {
		// a defect: with a dirA, as in most of the player's searches, localA is unset, and chance decides
		// which way a rail within 10 degrees of upright runs
		localB.x = localA.x;
		localB.y = localA.y;
		localB.z = localA.z;
		dirB = &localB;
	}
	if ((mask & eFINDRAILS_STAGE) != 0) {
		for (i = 0; i < candidates->stageGrindPathResultCnt; i++) {
			if (!(((mask & eFINDRAILS_RAILS) != 0 && (candidates->stageGrindPathResults[i]->flags & eGRINDPATH_LIP) == 0)
				|| ((mask & eFINDRAILS_LIPS) != 0 && (candidates->stageGrindPathResults[i]->flags & eGRINDPATH_LIP) != 0))) {
				continue;
			}
			GrindPath * path = candidates->stageGrindPathResults[i];
			if ((candidates->stageGrindPathResults[i]->flags & eGRINDPATH_LIP) != 0) {
				if ((mask & eFINDRAILS_LIPBACKS) != 0) {
					allowBack = TRUE;
				} else {
					allowBack = FALSE;
				}
			} else {
				if ((mask & eFINDRAILS_RAILBACKS) != 0) {
					allowBack = TRUE;
				} else {
					allowBack = FALSE;
				}
			}
			// a path that runs through several cells is listed more than once
			for (k = 0; k < i; k++) {
				if (SameEntries(&candidates->stageGrindPathResults[i], &candidates->stageGrindPathResults[k], 1)) {
					break;
				}
			}
			if (k != i) {
				continue;
			}
			for (k = 1; k < path->nodeCnt; k++) {
				LineSegment edge;
				D3DVECTOR   hitOnEdge;
				if (stagePieceHit(this, path, k, &line, &queryBounds, extent, allowBack, toCorner, &edge, &hitOnEdge)) {
					GrindPathHit * out = (GrindPathHit *)this->grindPathTraces + this->grindPathTraceCnt;
					result = TRUE;
					if (hits->stage == NULL) {
						hits->stage = out;
					}
					out->point = hitOnEdge;
					out->path = path;
					out->segment = k;
					out->t = vDist(&hitOnEdge, &path->nodes[k - 1].pos) / vDist(&path->nodes[k - 1].pos, &path->nodes[k].pos);
					if (FAbs(vDot((D3DVECTOR *)&edge.direction, &up)) > 0.9848f) {
						if (vDot((D3DVECTOR *)&edge.direction, dirB) < 0.0f) {
							out->backwards = TRUE;
						} else {
							out->backwards = FALSE;
						}
					} else {
						if (vDot((D3DVECTOR *)&edge.direction, dirA) < 0.0f) {
							out->backwards = TRUE;
						} else {
							out->backwards = FALSE;
						}
					}
					out->distance = vDist(from, &hitOnEdge);
					this->grindPathTraceCnt++;
					hits->stageCnt = hits->stageCnt + 1;
				}
			}
		}
	}
	hits->object = NULL;
	hits->objectCnt = 0;
	if ((mask & eFINDRAILS_OBJECTS) != 0) {
		for (i = 0; i < candidates->objectGrindPathResultCnt; i++) {
			if (objectId < 0 || candidates->objectGrindPathResults[i].objectId < 0 || objectId != candidates->objectGrindPathResults[i].objectId) {
				UINT id = candidates->objectGrindPathResults[i].id;
				UINT bucket = id & 0xFF;
				ObjectGrindPathNode * rail;
				for (rail = g_collisionManager.objectGrindPathLists[bucket]; rail != NULL; rail = rail->bucketNext) {
					if (rail->id == id) {
						if (rail->active != 0 && (((mask & eFINDRAILS_RAILS) != 0 && (rail->flags & eGRINDPATH_LIP) == 0) || ((mask & eFINDRAILS_LIPS) != 0 && (rail->flags & eGRINDPATH_LIP) != 0))) {
							if ((rail->flags & eGRINDPATH_LIP) != 0) {
								if ((mask & eFINDRAILS_LIPBACKS) != 0) {
									allowBack = TRUE;
								} else {
									allowBack = FALSE;
								}
							} else {
								if ((mask & eFINDRAILS_RAILBACKS) != 0) {
									allowBack = TRUE;
								} else {
									allowBack = FALSE;
								}
							}
							for (k = 1; k < rail->nodeCnt; k++) {
								GrindPathNode * nodes = rail->nodes[rail->nodeSet];
								LineSegment     edge;
								D3DVECTOR       hitOnEdge;
								if (objectPieceHit(this, nodes, k, &line, &queryBounds, extent, allowBack, toCorner, &edge, &hitOnEdge)) {
									ObjectGrindPathHit * out = (ObjectGrindPathHit *)this->objectGrindPathTraces + this->objectGrindPathTraceCnt;
									result = TRUE;
									if (hits->object == NULL) {
										hits->object = out;
									}
									out->point = hitOnEdge;
									out->segment = k;
									out->rail = rail;
									out->id = candidates->objectGrindPathResults[i].id;
									out->t = vDist(&hitOnEdge, &nodes[k - 1].pos) / vDist(&nodes[k - 1].pos, &nodes[k].pos);
									if (FAbs(vDot((D3DVECTOR *)&edge.direction, &up)) > 0.9848f) {
										if (vDot((D3DVECTOR *)&edge.direction, dirB) < 0.0f) {
											out->backwards = TRUE;
										} else {
											out->backwards = FALSE;
										}
									} else {
										if (vDot((D3DVECTOR *)&edge.direction, dirA) < 0.0f) {
											out->backwards = TRUE;
										} else {
											out->backwards = FALSE;
										}
									}
									out->distance = vDist(from, &hitOnEdge);
									this->objectGrindPathTraceCnt++;
									hits->objectCnt = hits->objectCnt + 1;
								}
							}
						}
						break;
					}
				}
			}
		}
	}
	return result;
}

// Address: 0x000194B0
// Status: matching
// The contact with the least distance, in *nearest, NULL for none; returns 1 if it is an object's. A stage
// contact with a negative distance loses to any object's.
int CSysColiManager::NearestContact(SegmentHits * hits, void * * nearest) {
	float best = -1.0f;
	int object = 0;
	*nearest = NULL;
	if (hits->stageCnt > 0) {
		best = hits->stage[0].distance;
		*nearest = hits->stage;
		for (UINT i = 0; i < hits->stageCnt; i++) {
			if (hits->stage[i].distance < best) {
				best = hits->stage[i].distance;
				*nearest = &hits->stage[i];
			}
		}
	}
	if (hits->objectCnt > 0) {
		if (best < 0.0f) {
			object = 1;
			best = hits->object[0].distance;
			*nearest = hits->object;
		}
		for (UINT i = 0; i < hits->objectCnt; i++) {
			if (hits->object[i].distance < best) {
				object = 1;
				best = hits->object[i].distance;
				*nearest = &hits->object[i];
			}
		}
	}
	return object;
}

// Address: 0x00019570
// Status: matching
// Places the template by the current matrix; a part's velocity is how far it moves.
void CSysColiManager::TransformSphereCollider(ColliderSphere * out, ColliderSphere * templ) {
	TransformVertex(&out->bounds.x, &templ->bounds.x);
	ColliderSpherePart * u = out->parts;
	ColliderSpherePart * v = templ->parts;
	for (UINT i = 0; i < out->partCnt; i++, u++, v++) {
		D3DVECTOR previous = *(D3DVECTOR *)u;
		TransformVertex(&u->sphere.x, &v->sphere.x);
		vDiff(&u->velocity, (D3DVECTOR *)u, &previous);
	}
	this->SphereColliderBounds(out);
}

// Address: 0x000195F0
// Status: matching
void CSysColiManager::TransformCylinderCollider(ColliderCylinder * out, ColliderCylinder * templ) {
	TransformVertex(&out->bounds.x, &templ->bounds.x);
	ColliderCylinderPart * u = out->parts;
	ColliderCylinderPart * v = templ->parts;
	for (UINT i = 0; i < out->partCnt; i++, u++, v++) {
		D3DVECTOR previous = u->from;
		TransformVertex(&u->from.x, &v->from.x);
		TransformVertex(&u->to.x, &v->to.x);
		vDiff(&u->velocity, &u->from, &previous);
	}
	this->CylinderColliderBounds(out);
}

// Address: 0x00019680
// Status: matching
// Copies a collider and its parts, in one block.
ColliderSphere * CSysColiManager::createColliderSphere(ColliderSphere * templ) {
	UINT size = templ->partCnt * sizeof(ColliderSpherePart) + sizeof(ColliderSphere);
	ColliderSphere * out = (ColliderSphere *)operator new(size);
	ColliderSpherePart * part = (ColliderSpherePart *)(out + 1);
	*out = *templ;
	out->parts = part;
	UINT i = 0;
	ColliderSpherePart * source = templ->parts;
	if (templ->partCnt > 0) {
		do {
			*part = *source;
			i++;
			part++;
			source++;
		} while (i < templ->partCnt);
	}
	return out;
}

// Address: 0x000196F0
// Status: matching
ColliderCylinder * CSysColiManager::createColliderCylinder(ColliderCylinder * templ) {
	ColliderCylinder * out = (ColliderCylinder *)operator new(templ->partCnt * sizeof(ColliderCylinderPart) + sizeof(ColliderCylinder));
	ColliderCylinderPart * part = (ColliderCylinderPart *)(out + 1);
	*out = *templ;
	out->parts = part;
	UINT i = 0;
	ColliderCylinderPart * source = templ->parts;
	if (templ->partCnt > 0) {
		do {
			*part = *source;
			i++;
			part++;
			source++;
		} while (i < templ->partCnt);
	}
	return out;
}

// Address: 0x00019760
// Status: matching
void CSysColiManager::freeCollider(void * collider) {
	operator delete(collider);
}

// Address: 0x00019770
// Status: matching
// Turns the offsets of a loaded collision tree into pointers.
void CSysColiManager::RelocateTree(CollisionTreeNode * node, int offset) {
	while (node != NULL) {
		if (node->source != NULL) {
			node->source = (CollisionTreeSource *)((BYTE *)node->source + offset);
			if (node->source->vertices != NULL) {
				node->source->vertices = (D3DVECTOR *)((BYTE *)node->source->vertices + offset);
			}
			if (node->source->triangles != NULL) {
				node->source->triangles = (ObjectModelTriangle *)((BYTE *)node->source->triangles + offset);
			}
		}
		if (node->child != NULL) {
			node->child = (CollisionTreeNode *)((BYTE *)node->child + offset);
			this->RelocateTree(node->child, offset);
		}
		if (node->next == NULL) {
			break;
		}
		node->next = (CollisionTreeNode *)((BYTE *)node->next + offset);
		node = node->next;
	}
}

// Address: 0x000197E0
// Status: matching
void CSysColiManager::AddIfNonZero(int * target, int delta) {
	if (*target != 0) {
		*target += delta;
	}
}

// Address: 0x00019800
// Status: matching
// The line where two planes meet, as a PlaneLine; returns 0. For parallel planes the line is zero, and
// their distance is returned.
float __cdecl IntersectPlanes(float * out, float * planeA, float * planeB) {
	D3DVECTOR n;
	n.x = planeB[6] * planeA[5] - planeA[6] * planeB[5];
	n.y = planeA[6] * planeB[4] - planeA[4] * planeB[6];
	n.z = planeA[4] * planeB[5] - planeB[4] * planeA[5];
	if (n.x * n.x + n.y * n.y + n.z * n.z != 0.0f) {
		float inverse = 1.0f / (n.x * n.x + n.y * n.y + n.z * n.z);
		D3DVECTOR offset;
		offset.x = inverse * ((n.z * planeB[5] - n.y * planeB[6]) * planeA[3] - (n.z * planeA[5] - n.y * planeA[6]) * planeB[3]);
		offset.y = inverse * ((n.x * planeB[6] - n.z * planeB[4]) * planeA[3] - (n.x * planeA[6] - n.z * planeA[4]) * planeB[3]);
		offset.z = inverse * ((n.x * planeA[5] - n.y * planeA[4]) * planeB[3] - (n.x * planeB[5] - n.y * planeB[4]) * planeA[3]);
		if (out != NULL) {
			out[0] = offset.x;
			out[1] = offset.y;
			out[2] = offset.z;
			vNormalized(&n, &n);
			out[4] = n.x;
			out[5] = n.y;
			out[6] = n.z;
		}
		return 0.0f;
	}
	memset(out, 0, 8 * sizeof(float));
	return DistanceToPlane(NULL, planeA, planeB);
}

// Address: 0x00019970
// Status: matching
// Adds the triangles of an object's tree in the query's box to its results, with their corners
// of this frame and the last.
void CSysColiManager::CollectObjectTriangles(CollisionQuery * query, ObjectModelNode * node, UINT collisionId, UINT objectNumber) {
	for (; node != NULL; node = node->next) {
		if (node->model != NULL && this->AxisBoxesOverlap(&node->model->bounds, &query->bounds)) {
			ObjectCollisionModel * model = node->model;
			D3DVECTOR * current = model->vertices[model->frame];
			D3DVECTOR * previous = model->vertices[(model->frame - 1) & 1];
			for (UINT i = 0; i < model->triangleCnt; i++) {
				ObjectModelTriangle * triangle = &model->triangles[i];
				if ((query->mask & triangle->vertexC & 0xFFFF) != 0) {
					UINT a = triangle->vertexAB >> 16;
					UINT b = triangle->vertexAB & 0xFFFF;
					UINT c = triangle->vertexC >> 16;
					AABB * bounds = &((ObjectCollisionTriangle *)((BYTE *)this->objectQueryResults + this->objectResultCnt * sizeof(ObjectCollisionTriangle)))->bounds;
					this->TriangleBounds(bounds, &current[a], &current[b], &current[c]);
					if (this->AxisBoxesOverlap(bounds, &query->bounds)) {
						ObjectCollisionTriangle * result = (ObjectCollisionTriangle *)((BYTE *)this->objectQueryResults + this->objectResultCnt * sizeof(ObjectCollisionTriangle));
						if (query->results.objectResults == NULL) {
							query->results.objectResults = result;
						}
						result->vertices[0] = current[a];
						result->vertices[1] = current[b];
						result->vertices[2] = current[c];
						result->vertices[3] = previous[a];
						result->vertices[4] = previous[b];
						result->vertices[5] = previous[c];
						result->flags = triangle->vertexC & 0xFFFF;
						result->attribute = triangle->flags & 0xFFFF;
						result->collisionId = collisionId;
						result->objectId = objectNumber;
						result->planeMade = 0;
						query->results.objectResultCnt++;
						this->objectResultCnt++;
					}
				}
			}
		}
		this->CollectObjectTriangles(query, node->child, collisionId, objectNumber);
	}
}

static inline BOOL BoundsOverlap(D3DVECTOR4 * a, D3DVECTOR4 * b) {
	float distance;
	return SpheresOverlap(&distance, &a->x, &b->x);
}

// The next record of the results; the field writes compile differently through a pointer.
#define COLLIDER_RESULT (((ColliderResult *)this->colliderResults)[this->colliderResultCnt])

// Address: 0x00019C90
// Status: matching
// Tests each part of one collider against each of the other. Both queries get the contact if their masks ask
// for it; the normal points from their own part to the other's.
void CSysColiManager::SphereVsSphere(ColliderSphereQuery * a, ColliderSphereQuery * b) {
	float distance;
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				float * sphereB = &b->collider->parts[j].sphere.x;
				float * sphereA = &a->collider->parts[i].sphere.x;
				float depth;
				if (SpheresOverlap(&distance, sphereA, sphereB)) {
					depth = ((sphereA[3] + sphereB[3]) - FSqrt(distance));
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.next = NULL;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						D3DVECTOR direction;
						direction.x = b->collider->parts[j].sphere.x - a->collider->parts[i].sphere.x;
						direction.y = b->collider->parts[j].sphere.y - a->collider->parts[i].sphere.y;
						direction.z = b->collider->parts[j].sphere.z - a->collider->parts[i].sphere.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.next = NULL;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						D3DVECTOR direction;
						direction.x = a->collider->parts[i].sphere.x - b->collider->parts[j].sphere.x;
						direction.y = a->collider->parts[i].sphere.y - b->collider->parts[j].sphere.y;
						direction.z = a->collider->parts[i].sphere.z - b->collider->parts[j].sphere.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001A0A0
// Status: matching
// The normal is taken from or to the capsule's first end, wherever it is touched.
void CSysColiManager::SphereVsCapsule(ColliderSphereQuery * a, ColliderCylinderQuery * b) {
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				D3DVECTOR direction;
				float depth;
				if (this->SphereTouchesCapsule(&a->collider->parts[i].sphere.x, &b->collider->parts[j].from.x, &depth)) {
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.next = NULL;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						direction.x = b->collider->parts[j].from.x - a->collider->parts[i].sphere.x;
						direction.y = b->collider->parts[j].from.y - a->collider->parts[i].sphere.y;
						direction.z = b->collider->parts[j].from.z - a->collider->parts[i].sphere.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.next = NULL;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						direction.x = a->collider->parts[i].sphere.x - b->collider->parts[j].from.x;
						direction.y = a->collider->parts[i].sphere.y - b->collider->parts[j].from.y;
						direction.z = a->collider->parts[i].sphere.z - b->collider->parts[j].from.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001A480
// Status: matching
// The normal is taken from or to the box's first corner, wherever it is touched.
void CSysColiManager::SphereVsBox(ColliderSphereQuery * a, ColliderBoxQuery * b) {
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				float depth;
				if (this->SphereTouchesBox(&a->collider->parts[i].sphere.x, (D3DVECTOR *)b->collider->parts[j].corners, &depth)) {
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.next = NULL;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						D3DVECTOR direction;
						direction.x = b->collider->parts[j].corners[0].x - a->collider->parts[i].sphere.x;
						direction.y = b->collider->parts[j].corners[0].y - a->collider->parts[i].sphere.y;
						direction.z = b->collider->parts[j].corners[0].z - a->collider->parts[i].sphere.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.next = NULL;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						D3DVECTOR direction;
						direction.x = a->collider->parts[i].sphere.x - b->collider->parts[j].corners[0].x;
						direction.y = a->collider->parts[i].sphere.y - b->collider->parts[j].corners[0].y;
						direction.z = a->collider->parts[i].sphere.z - b->collider->parts[j].corners[0].z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001A860
// Status: matching
// a defect: next of the results is not set. It does no harm, as no two cylinders have
// masks that ask for each other.
void CSysColiManager::CylinderVsCylinder(ColliderCylinderQuery * a, ColliderCylinderQuery * b) {
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				float depth;
				if (this->CapsulesTouch(&a->collider->parts[i].from.x, &b->collider->parts[j].from.x, &depth)) {
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						D3DVECTOR direction;
						direction.x = b->collider->parts[j].from.x - a->collider->parts[i].from.x;
						direction.y = b->collider->parts[j].from.y - a->collider->parts[i].from.y;
						direction.z = b->collider->parts[j].from.z - a->collider->parts[i].from.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						D3DVECTOR direction;
						direction.x = a->collider->parts[i].from.x - b->collider->parts[j].from.x;
						direction.y = a->collider->parts[i].from.y - b->collider->parts[j].from.y;
						direction.z = a->collider->parts[i].from.z - b->collider->parts[j].from.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001AC20
// Status: matching
// next is not set here either; no box asks for a cylinder or the other way round.
void CSysColiManager::CylinderVsBox(ColliderCylinderQuery * a, ColliderBoxQuery * b) {
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				float depth;
				if (this->CapsuleTouchesBox(&a->collider->parts[i], (D3DVECTOR *)b->collider->parts[j].corners, &depth)) {
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						D3DVECTOR direction;
						direction.x = b->collider->parts[j].corners[0].x - a->collider->parts[i].from.x;
						direction.y = b->collider->parts[j].corners[0].y - a->collider->parts[i].from.y;
						direction.z = b->collider->parts[j].corners[0].z - a->collider->parts[i].from.z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						D3DVECTOR direction;
						direction.x = a->collider->parts[i].from.x - b->collider->parts[j].corners[0].x;
						direction.y = a->collider->parts[i].from.y - b->collider->parts[j].corners[0].y;
						direction.z = a->collider->parts[i].from.z - b->collider->parts[j].corners[0].z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001AFE0
// Status: matching
// next is not set here either; no two boxes ask for each other.
void CSysColiManager::BoxVsBox(ColliderBoxQuery * a, ColliderBoxQuery * b) {
	if ((((a->mask1 & b->mask2) | (a->mask2 & b->mask1)) != 0)
		&& BoundsOverlap(&a->collider->bounds, &b->collider->bounds)) {
		for (UINT i = 0; i < a->collider->partCnt; i++) {
			for (UINT j = 0; j < b->collider->partCnt; j++) {
				float depth;
				if (this->BoxesTouch(a->collider->parts[i].corners, b->collider->parts[j].corners, &depth)) {
					if ((a->mask2 & b->mask1) != 0) {
						*a->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = a->collider->parts[i].type;
						COLLIDER_RESULT.selfSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.selfVelocity = a->collider->parts[i].velocity;
						COLLIDER_RESULT.otherType = b->collider->parts[j].type;
						COLLIDER_RESULT.otherSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.otherVelocity = b->collider->parts[j].velocity;
						a->resultsEnd = &COLLIDER_RESULT.next;
						a->resultCnt++;
						D3DVECTOR direction;
						direction.x = b->collider->parts[j].corners[0].x - a->collider->parts[i].corners[0].x;
						direction.y = b->collider->parts[j].corners[0].y - a->collider->parts[i].corners[0].y;
						direction.z = b->collider->parts[j].corners[0].z - a->collider->parts[i].corners[0].z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
					if ((a->mask1 & b->mask2) != 0) {
						*b->resultsEnd = &COLLIDER_RESULT;
						COLLIDER_RESULT.depth = depth;
						COLLIDER_RESULT.selfType = b->collider->parts[j].type;
						COLLIDER_RESULT.selfSubtype = b->collider->parts[j].subtype;
						COLLIDER_RESULT.selfVelocity = b->collider->parts[j].velocity;
						COLLIDER_RESULT.otherType = a->collider->parts[i].type;
						COLLIDER_RESULT.otherSubtype = a->collider->parts[i].subtype;
						COLLIDER_RESULT.otherVelocity = a->collider->parts[i].velocity;
						b->resultsEnd = &COLLIDER_RESULT.next;
						b->resultCnt++;
						D3DVECTOR direction;
						direction.x = a->collider->parts[i].corners[0].x - b->collider->parts[j].corners[0].x;
						direction.y = a->collider->parts[i].corners[0].y - b->collider->parts[j].corners[0].y;
						direction.z = a->collider->parts[i].corners[0].z - b->collider->parts[j].corners[0].z;
						if (vNormalizedEx(&COLLIDER_RESULT.normal, &direction) <= 0.0f) {
							memset(&COLLIDER_RESULT.normal, 0, sizeof(D3DVECTOR));
						}
						this->colliderResultCnt++;
					}
				}
			}
		}
	}
}

// Address: 0x0001B3A0
// Status: matching
// Places the model by the current matrix, in the older of its two sets of vertices.
void CSysColiManager::TransformModel(ObjectCollisionModel * model) {
	if (model != NULL) {
		model->frame = (model->frame - 1) & 1;
		for (UINT i = 0; i < model->vertexCnt; i++) {
			TransformVertex(&model->vertices[model->frame][i].x, &model->source[i].x);
		}
		this->PointsBounds(&model->bounds, model->vertices[model->frame], model->vertexCnt);
	}
}

// Address: 0x0001B400
// Status: matching
void CSysColiManager::RemoveRail(UINT id) {
	ObjectGrindPathNode * node = this->objectGrindPathLists[id & 0xFF];
	while (node != NULL) {
		if (node->id == id) {
			if (node->bucketPrev != NULL) {
				*node->bucketPrev = node->bucketNext;
				if (node->bucketNext != NULL) {
					node->bucketNext->bucketPrev = node->bucketPrev;
				} else {
					this->objectGrindPathListEnds[id & 0xFF] = node->bucketPrev;
				}
			}
			if (node->prev != NULL) {
				*node->prev = node->next;
				if (node->next != NULL) {
					node->next->prev = node->prev;
					operator delete(node);
					return;
				}
				this->objectGrindPathsEnd = node->prev;
			}
			operator delete(node);
			return;
		}
		node = node->bucketNext;
	}
}

// Address: 0x0001B4C0
// Status: matching
void CSysColiManager::SetRailActive(UINT id, BOOL active) {
	for (ObjectGrindPathNode * node = this->objectGrindPathLists[id & 0xFF]; node != NULL; node = node->bucketNext) {
		if (node->id == id) {
			node->active = active;
			return;
		}
	}
}

// Address: 0x0001B500
// Status: matching
// Places the rail by the current matrix, in the older of its two sets of nodes.
void CSysColiManager::TransformRail(UINT id) {
	UINT bucket = id & 0xFF;
	ObjectGrindPathNode * node = this->objectGrindPathLists[bucket];
	while (node != NULL) {
		if (node->id == id) {
			GrindPathNode * source = node->source;
			node->nodeSet = (node->nodeSet - 1) & 1;
			GrindPathNode * nodes = node->nodes[node->nodeSet];
			for (int i = 0; i < (int)node->nodeCnt; i++) {
				TransformVertex(&nodes[i].pos.x, &source[i].pos.x);
				TransformNormal(&nodes[i].normal.x, &source[i].normal.x);
				// a defect: this is the untransformed normal; the new one keeps the scale of the matrix
				vNormalized(&source[i].normal, &source[i].normal);
			}
			this->PathBounds(&node->bounds, nodes, node->nodeCnt);
			return;
		}
		node = node->bucketNext;
	}
}

// Address: 0x0001B5C0
// Status: matching
// Records the triangles of a query's results that a sphere touches from the front, as TraceSegment does. A
// hit's distance is how deep the sphere is in: through the face, or the deepest of its edges and corners.
BOOL CSysColiManager::TraceSphere(CollisionQueryResults * candidates, D3DVECTOR * centre, float radius, SegmentHits * hits, UINT mask, int objectId) {
	BOOL              result;
	float             depth;
	float             t;
	BOOL              found;
	UINT              i;
	D3DVECTOR         closest;
	D3DVECTOR         toCentre;
	D3DVECTOR         up = { 0.0f, 1.0f, 0.0f };
	AABB              sphere;
	if (hits == NULL) {
		return FALSE;
	}
	hits->stage = NULL;
	hits->stageCnt = 0;
	hits->object = NULL;
	hits->objectCnt = 0;
	result = FALSE;
	makeAABB(&sphere, centre, 1, radius);
	for (i = 0; i < candidates->stageResultCnt; i++) {
		if ((mask & candidates->stageResults[i].flags) != 0 && AxisBoxesOverlap(&sphere, &candidates->stageResults[i].bounds)) {
			if (candidates->stageResults[i].planeMade == 0) {
				MakeTriangle((float *)&candidates->stageResults[i].trianglePlane, (float *)&candidates->stageResults[i].triangleVertices[0], (float *)&candidates->stageResults[i].triangleVertices[1], (float *)&candidates->stageResults[i].triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[0], (float *)&candidates->stageResults[i].triangleVertices[0], (float *)&candidates->stageResults[i].triangleVertices[1]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[1], (float *)&candidates->stageResults[i].triangleVertices[1], (float *)&candidates->stageResults[i].triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[2], (float *)&candidates->stageResults[i].triangleVertices[2], (float *)&candidates->stageResults[i].triangleVertices[0]);
			}
			TrianglePlane * plane = &candidates->stageResults[i].trianglePlane;
			depth = DistanceToPlane((float *)&closest, (float *)centre, (float *)plane);
			if (depth < radius) {
				toCentre.x = (centre->x - closest.x);
				toCentre.y = (centre->y - closest.y);
				toCentre.z = (centre->z - closest.z);
				if (vDot((D3DVECTOR *)&plane->normal, &toCentre) >= 0.0f) {
					found = FALSE;
					if (IsInTriangle((float *)plane, (float *)&closest)) {
						depth = radius - depth;
						found = TRUE;
					} else {
						for (UINT k = 0; k < 3; k++) {
							LineSegment * edge = &candidates->stageResults[i].triangleSegments[k];
							if (radius > DistanceToLine((float *)&closest, (float *)centre, (float *)edge) && IsPointBetween((float *)edge, (float *)&closest)) {
								t = RaySphere((float *)&closest, (float *)centre, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(&candidates->stageResults[i].triangleVertices[k], centre)) {
								t = RaySphere((float *)&candidates->stageResults[i].triangleVertices[k], (float *)centre, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
					if (!found) {
						continue;
					}
					SegmentStageHit * out = (SegmentStageHit *)this->stageCollisionTraces + this->stageTraceCnt;
					result = TRUE;
					if (hits->stage == NULL) {
						hits->stage = out;
					}
					out->vertices[0] = candidates->stageResults[i].triangleVertices[0];
					out->vertices[1] = candidates->stageResults[i].triangleVertices[1];
					out->vertices[2] = candidates->stageResults[i].triangleVertices[2];
					out->flags = candidates->stageResults[i].flags;
					out->attribute = candidates->stageResults[i].attribute;
					out->distance = depth;
					out->point = closest;
					out->normal.x = plane->normal.x;
					out->normal.y = plane->normal.y;
					out->normal.z = plane->normal.z;
					out->offset.x = (depth * plane->normal.x);
					out->offset.y = (depth * plane->normal.y);
					out->offset.z = (depth * plane->normal.z);
					hits->stageCnt++;
					this->stageTraceCnt++;
				}
			}
		}
	}
	for (i = 0; i < candidates->objectResultCnt; i++) {
		if ((objectId < 0 || candidates->objectResults[i].objectId < 0 || objectId != candidates->objectResults[i].objectId) && (candidates->objectResults[i].flags & mask) != 0
			&& BoxesOverlap(&sphere, &candidates->objectResults[i].bounds)) {
			if (candidates->objectResults[i].planeMade == 0) {
				MakeTriangle((float *)&candidates->objectResults[i].plane, (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[0], (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4]);
				MakeSegment((float *)&candidates->objectResults[i].segments[1], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[2], (float *)&candidates->objectResults[i].vertices[5], (float *)&candidates->objectResults[i].vertices[3]);
				if ((candidates->objectResults[i].flags & eSURFACE_BYSLOPE) != 0) {
					if (vDot((D3DVECTOR *)&candidates->objectResults[i].plane.normal, &up) > 0.7071) {
						candidates->objectResults[i].flags = eSURFACE_FLOOR;
					} else {
						candidates->objectResults[i].flags = eSURFACE_WALL;
					}
					if ((candidates->objectResults[i].flags & mask) == 0) {
						continue;
					}
				}
			}
			TrianglePlane * plane = &candidates->objectResults[i].plane;
			depth = DistanceToPlane((float *)&closest, (float *)centre, (float *)plane);
			if (depth < radius) {
				toCentre.x = (centre->x - closest.x);
				toCentre.y = (centre->y - closest.y);
				toCentre.z = (centre->z - closest.z);
				if (vDot((D3DVECTOR *)&plane->normal, &toCentre) >= 0.0f) {
					found = FALSE;
					if (IsInTriangle((float *)plane, (float *)&closest)) {
						depth = radius - depth;
						found = TRUE;
					} else {
						for (UINT k = 0; k < 3; k++) {
							LineSegment * edge = &candidates->objectResults[i].segments[k];
							if (radius > DistanceToLine((float *)&closest, (float *)centre, (float *)edge) && IsPointBetween((float *)edge, (float *)&closest)) {
								t = RaySphere((float *)&closest, (float *)centre, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(&candidates->objectResults[i].vertices[3 + k], centre)) {
								t = RaySphere((float *)&candidates->objectResults[i].vertices[3 + k], (float *)centre, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
					if (!found) {
						continue;
					}
					SegmentObjectHit * out = (SegmentObjectHit *)this->objectTraces + this->objectTraceCnt;
					result = TRUE;
					if (hits->object == NULL) {
						hits->object = out;
					}
					out->vertices[0] = candidates->objectResults[i].vertices[0];
					out->vertices[1] = candidates->objectResults[i].vertices[1];
					out->vertices[2] = candidates->objectResults[i].vertices[2];
					out->vertices[3] = candidates->objectResults[i].vertices[3];
					out->vertices[4] = candidates->objectResults[i].vertices[4];
					out->vertices[5] = candidates->objectResults[i].vertices[5];
					out->flags = candidates->objectResults[i].flags;
					out->attribute = candidates->objectResults[i].attribute;
					out->distance = depth;
					out->point = closest;
					out->normal.x = plane->normal.x;
					out->normal.y = plane->normal.y;
					out->normal.z = plane->normal.z;
					out->offset.x = (depth * plane->normal.x);
					out->offset.y = (depth * plane->normal.y);
					out->offset.z = (depth * plane->normal.z);
					hits->objectCnt++;
					this->objectTraceCnt++;
				}
			}
		}
	}
	return result;
}

// Address: 0x0001BE50
// Status: matching
// Records the triangles of a query's results that a sphere touches on its way from one point to the other.
// Only triangles whose front faces ref, or the start without one, count. A hit's distance is how deep the
// sphere gets, as in TraceSphere.
BOOL CSysColiManager::TraceSweptSphere(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, float radius, SegmentHits * hits, UINT mask, D3DVECTOR * ref, int objectId) {
	UINT              i;
	UINT              k;
	BOOL              result;
	BOOL              found;
	float             depth;
	float             t;
	float             dFrom;
	float             dTo;
	D3DVECTOR *       corner[3];
	D3DVECTOR         refPoint;
	D3DVECTOR         up = { 0.0f, 1.0f, 0.0f };
	D3DVECTOR         hit;
	D3DVECTOR         projFrom;
	D3DVECTOR         projTo;
	D3DVECTOR         projRef;
	D3DVECTOR         toRef;
	D3DVECTOR         onEdge;
	D3DVECTOR         onLine;
	LineSegment       line;
	AABB              swept;
	if (hits == NULL) {
		return FALSE;
	}
	if (ref != NULL) {
		refPoint = *ref;
	} else {
		refPoint = *from;
	}
	SegmentBoundsGrown(&swept, from, to, radius);
	hits->stage = NULL;
	hits->stageCnt = 0;
	hits->object = NULL;
	hits->objectCnt = 0;
	result = FALSE;
	MakeSegment((float *)&line, (float *)from, (float *)to);
	for (i = 0; i < candidates->stageResultCnt; i++) {
		if ((candidates->stageResults[i].flags & mask) != 0 && AxisBoxesOverlap(&swept, &candidates->stageResults[i].bounds)) {
			found = FALSE;
			if (candidates->stageResults[i].planeMade == 0) {
				MakeTriangle((float *)&candidates->stageResults[i].trianglePlane, (float *)&candidates->stageResults[i].triangleVertices[0], (float *)&candidates->stageResults[i].triangleVertices[1], (float *)&candidates->stageResults[i].triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[0], (float *)&candidates->stageResults[i].triangleVertices[0], (float *)&candidates->stageResults[i].triangleVertices[1]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[1], (float *)&candidates->stageResults[i].triangleVertices[1], (float *)&candidates->stageResults[i].triangleVertices[2]);
				MakeSegment((float *)&candidates->stageResults[i].triangleSegments[2], (float *)&candidates->stageResults[i].triangleVertices[2], (float *)&candidates->stageResults[i].triangleVertices[0]);
			}
			corner[0] = &candidates->stageResults[i].triangleVertices[0];
			corner[1] = &candidates->stageResults[i].triangleVertices[1];
			corner[2] = &candidates->stageResults[i].triangleVertices[2];
			TrianglePlane * plane = &candidates->stageResults[i].trianglePlane;
			dFrom = DistanceToPlane((float *)&projFrom, (float *)from, (float *)plane);
			dTo = DistanceToPlane((float *)&projTo, (float *)to, (float *)plane);
			DistanceToPlane((float *)&projRef, (float *)&refPoint, (float *)plane);
			toRef.x = refPoint.x - projRef.x;
			toRef.y = refPoint.y - projRef.y;
			toRef.z = refPoint.z - projRef.z;
			if (vDot((D3DVECTOR *)&plane->normal, &toRef) >= 0.0f) {
				if (!(IntersectLinePlane((float *)&hit, (float *)&line, (float *)plane) && IsPointBetween((float *)&line, (float *)&hit))) {
					BOOL outside = !(dFrom < radius) && !(dTo < radius);
					if (outside) {
						continue;
					}
					if (IsInTriangle((float *)plane, (float *)&projTo)) {
						if (dTo < radius) {
							found = TRUE;
							depth = radius - dTo;
						}
					}
					if (IsInTriangle((float *)plane, (float *)&projFrom)) {
						if (dFrom < radius) {
							t = radius - dFrom;
							if (found) {
								depth = fmax(depth, t);
							} else {
								depth = t;
								found = TRUE;
							}
						}
					}
					if (!found) {
						for (k = 0; k < 3; k++) {
							LineSegment * seg = &candidates->stageResults[i].triangleSegments[k];
							if (radius > DistanceToLine((float *)&onEdge, (float *)from, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onLine, (float *)to, (float *)seg) && IsPointBetween((float *)seg, (float *)&onLine)) {
								t = RaySphere((float *)&onLine, (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(from, corner[k])) {
								t = RaySphere((float *)corner[k], (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(to, corner[k])) {
								t = RaySphere((float *)corner[k], (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)corner[k], (float *)&line) && IsPointBetween((float *)&line, (float *)&onEdge)) {
								t = RaySphere((float *)corner[k], (float *)&onEdge, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceBetweenLines((float *)&onEdge, (float *)&onLine, (float *)seg, (float *)&line) && IsPointBetween((float *)seg, (float *)&onEdge) && IsPointBetween((float *)&line, (float *)&onLine)) {
								t = RaySphere((float *)&onEdge, (float *)&onLine, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
				} else {
					if (IsInTriangle((float *)plane, (float *)&hit)) {
						D3DVECTOR delta;
						// a defect: the address of the parameter, not the end, so chance
						// decides which end gives the depth
						vDiff(&delta, (D3DVECTOR *)&to, &hit);
						if (vDot(&delta, (D3DVECTOR *)&plane->normal) < 0.0f) {
							depth = dTo + radius;
						} else {
							depth = dFrom + radius;
						}
						found = TRUE;
					} else {
						for (k = 0; k < 3; k++) {
							LineSegment * seg = &candidates->stageResults[i].triangleSegments[k];
							if (radius > DistanceBetweenLines((float *)&onEdge, (float *)&onLine, (float *)seg, (float *)&line) && IsPointBetween((float *)seg, (float *)&onEdge) && IsPointBetween((float *)&line, (float *)&onLine)) {
								CollisionPlane moved = *plane;
								moved.point.x = to->x;
								moved.point.y = to->y;
								moved.point.z = to->z;
								moved.distance = vDot(&moved.point, &moved.normal);
								t = DistanceToPlane(NULL, (float *)&onLine, (float *)&moved);
								t = RaySphere((float *)&onEdge, (float *)&onLine, (D3DVECTOR *)&plane->normal, radius) + t;
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)from, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)to, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)corner[k], (float *)&line) && IsPointBetween((float *)&line, (float *)&onEdge)) {
								CollisionPlane moved = *plane;
								moved.point.x = to->x;
								moved.point.y = to->y;
								moved.point.z = to->z;
								moved.distance = vDot(&moved.point, &moved.normal);
								// a defect: onLine is the point nearest the edge, the corner's is in onEdge
								float tPlane = DistanceToPlane(NULL, (float *)&onLine, (float *)&moved);
								t = RaySphere((float *)corner[k], (float *)&onEdge, (D3DVECTOR *)&plane->normal, radius) + tPlane;
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
				}
				if (!found) {
					continue;
				}
				result = TRUE;
				SegmentStageHit * out = (SegmentStageHit *)this->stageCollisionTraces + this->stageTraceCnt;
				if (hits->stage == NULL) {
					hits->stage = out;
				}
				out->vertices[0] = candidates->stageResults[i].triangleVertices[0];
				out->vertices[1] = candidates->stageResults[i].triangleVertices[1];
				out->vertices[2] = candidates->stageResults[i].triangleVertices[2];
				out->flags = candidates->stageResults[i].flags;
				out->attribute = candidates->stageResults[i].attribute;
				out->distance = depth;
				out->point = projFrom;
				out->normal.x = plane->normal.x;
				out->normal.y = plane->normal.y;
				out->normal.z = plane->normal.z;
				out->fromDistance = dFrom;
				out->offset.x = depth * plane->normal.x;
				out->offset.y = depth * plane->normal.y;
				out->offset.z = depth * plane->normal.z;
				hits->stageCnt++;
				this->stageTraceCnt++;
			}
		}
	}
	for (i = 0; i < candidates->objectResultCnt; i++) {
		if ((objectId < 0 || candidates->objectResults[i].objectId < 0 || objectId != candidates->objectResults[i].objectId) && (candidates->objectResults[i].flags & mask) != 0
			&& BoxesOverlap(&swept, &candidates->objectResults[i].bounds)) {
			found = FALSE;
			if (candidates->objectResults[i].planeMade == 0) {
				MakeTriangle((float *)&candidates->objectResults[i].plane, (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[0], (float *)&candidates->objectResults[i].vertices[3], (float *)&candidates->objectResults[i].vertices[4]);
				MakeSegment((float *)&candidates->objectResults[i].segments[1], (float *)&candidates->objectResults[i].vertices[4], (float *)&candidates->objectResults[i].vertices[5]);
				MakeSegment((float *)&candidates->objectResults[i].segments[2], (float *)&candidates->objectResults[i].vertices[5], (float *)&candidates->objectResults[i].vertices[3]);
				if ((candidates->objectResults[i].flags & eSURFACE_BYSLOPE) != 0) {
					if (vDot((D3DVECTOR *)&candidates->objectResults[i].plane.normal, &up) > 0.7071) {
						candidates->objectResults[i].flags = eSURFACE_FLOOR;
					} else {
						candidates->objectResults[i].flags = eSURFACE_WALL;
					}
					if ((candidates->objectResults[i].flags & mask) == 0) {
						continue;
					}
				}
			}
			corner[0] = &candidates->objectResults[i].vertices[3 + 0];
			corner[1] = &candidates->objectResults[i].vertices[3 + 1];
			corner[2] = &candidates->objectResults[i].vertices[3 + 2];
			TrianglePlane * plane = &candidates->objectResults[i].plane;
			dFrom = DistanceToPlane((float *)&projFrom, (float *)from, (float *)plane);
			dTo = DistanceToPlane((float *)&projTo, (float *)to, (float *)plane);
			DistanceToPlane((float *)&projRef, (float *)&refPoint, (float *)plane);
			toRef.x = refPoint.x - projRef.x;
			toRef.y = refPoint.y - projRef.y;
			toRef.z = refPoint.z - projRef.z;
			if (vDot((D3DVECTOR *)&plane->normal, &toRef) >= 0.0f) {
				if (IntersectLinePlane((float *)&hit, (float *)&line, (float *)plane) && IsPointBetween((float *)&line, (float *)&hit)) {
					if (IsInTriangle((float *)plane, (float *)&hit)) {
						D3DVECTOR delta;
						// the same defect
						vDiff(&delta, (D3DVECTOR *)&to, &hit);
						if (vDot(&delta, (D3DVECTOR *)&plane->normal) < 0.0f) {
							depth = dTo + radius;
						} else {
							depth = dFrom + radius;
						}
						found = TRUE;
					} else {
						for (k = 0; k < 3; k++) {
							LineSegment * seg = &candidates->objectResults[i].segments[k];
							if (radius > DistanceBetweenLines((float *)&onEdge, (float *)&onLine, (float *)seg, (float *)&line) && IsPointBetween((float *)seg, (float *)&onEdge) && IsPointBetween((float *)&line, (float *)&onLine)) {
								CollisionPlane moved = *plane;
								moved.point.x = to->x;
								moved.point.y = to->y;
								moved.point.z = to->z;
								moved.distance = vDot(&moved.point, &moved.normal);
								t = DistanceToPlane(NULL, (float *)&onLine, (float *)&moved);
								t = RaySphere((float *)&onEdge, (float *)&onLine, (D3DVECTOR *)&plane->normal, radius) + t;
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)from, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)to, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)corner[k], (float *)&line) && IsPointBetween((float *)&line, (float *)&onEdge)) {
								CollisionPlane moved = *plane;
								moved.point.x = to->x;
								moved.point.y = to->y;
								moved.point.z = to->z;
								moved.distance = vDot(&moved.point, &moved.normal);
								// the same defect
								float tPlane = DistanceToPlane(NULL, (float *)&onLine, (float *)&moved);
								t = RaySphere((float *)corner[k], (float *)&onEdge, (D3DVECTOR *)&plane->normal, radius) + tPlane;
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
				} else {
					if (!(dFrom < radius) && !(dTo < radius)) {
						continue;
					}
					if (IsInTriangle((float *)plane, (float *)&projTo)) {
						found = TRUE;
						depth = radius - dTo;
					}
					if (IsInTriangle((float *)plane, (float *)&projFrom)) {
						t = radius - dFrom;
						if (found) {
							depth = fmax(depth, t);
						} else {
							depth = t;
							found = TRUE;
						}
					}
					if (!found) {
						for (k = 0; k < 3; k++) {
							LineSegment * seg = &candidates->objectResults[i].segments[k];
							if (radius > DistanceToLine((float *)&onEdge, (float *)from, (float *)seg) && IsPointBetween((float *)seg, (float *)&onEdge)) {
								t = RaySphere((float *)&onEdge, (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onLine, (float *)to, (float *)seg) && IsPointBetween((float *)seg, (float *)&onLine)) {
								t = RaySphere((float *)&onLine, (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(from, corner[k])) {
								t = RaySphere((float *)corner[k], (float *)from, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > vDist(to, corner[k])) {
								t = RaySphere((float *)corner[k], (float *)to, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceToLine((float *)&onEdge, (float *)corner[k], (float *)&line) && IsPointBetween((float *)&line, (float *)&onEdge)) {
								t = RaySphere((float *)corner[k], (float *)&onEdge, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
							if (radius > DistanceBetweenLines((float *)&onEdge, (float *)&onLine, (float *)seg, (float *)&line) && IsPointBetween((float *)seg, (float *)&onEdge) && IsPointBetween((float *)&line, (float *)&onLine)) {
								t = RaySphere((float *)&onEdge, (float *)&onLine, (D3DVECTOR *)&plane->normal, radius);
								if (found) {
									depth = fmax(depth, t);
								} else {
									depth = t;
									found = TRUE;
								}
							}
						}
					}
				}
				if (!found) {
					continue;
				}
				result = TRUE;
				SegmentObjectHit * out = (SegmentObjectHit *)this->objectTraces + this->objectTraceCnt;
				if (hits->object == NULL) {
					hits->object = out;
				}
				out->vertices[0] = candidates->objectResults[i].vertices[0];
				out->vertices[1] = candidates->objectResults[i].vertices[1];
				out->vertices[2] = candidates->objectResults[i].vertices[2];
				out->vertices[3] = candidates->objectResults[i].vertices[3];
				out->vertices[4] = candidates->objectResults[i].vertices[4];
				out->vertices[5] = candidates->objectResults[i].vertices[5];
				out->flags = candidates->objectResults[i].flags;
				out->attribute = candidates->objectResults[i].attribute;
				out->distance = depth;
				out->point = projFrom;
				out->normal.x = plane->normal.x;
				out->normal.y = plane->normal.y;
				out->normal.z = plane->normal.z;
				out->fromDistance = dFrom;
				out->offset.x = depth * plane->normal.x;
				out->offset.y = depth * plane->normal.y;
				out->offset.z = depth * plane->normal.z;
				hits->objectCnt++;
				this->objectTraceCnt++;
			}
		}
	}
	return result;
}

#undef COLLIDER_RESULT

// Address: 0x0001D570
// Status: matching
// Clears the riders and collects for every query the triangles of the objects in its box and, with
// eSURFACE_RAILS in its mask, their rails. A query leaves its own object out.
void CSysColiManager::QueryObjects() {
	for (ObjectCollisionEntry * entry = this->objectCollisionEntryList; entry != NULL; entry = entry->next) {
		if (entry->collision != NULL) {
			entry->collision->riderCnt = 0;
		}
	}
	for (ObjectGrindPathNode * rail = this->objectGrindPaths; rail != NULL; rail = rail->next) {
		if (rail->active != 0) {
			rail->riderCnt = 0;
		}
	}
	CollisionQuery * query = this->queries;
	this->objectResultCnt = 0;
	this->objectGrindPathResultCnt = 0;
	for (; query != NULL; query = query->next) {
		for (ObjectCollisionEntry * entry = this->objectCollisionEntryList; entry != NULL; entry = entry->next) {
			ObjectCollisionNode * object = entry->collision;
			if (object != NULL && (query->objectId < 0 || object->objectId < 0 || query->objectId != object->objectId)) {
				this->CollectObjectTriangles(query, object->model, object->id, object->objectId);
			}
		}
		for (ObjectGrindPathNode * rail = this->objectGrindPaths; rail != NULL; rail = rail->next) {
			if (rail->active != 0 && (query->mask & eSURFACE_RAILS) != 0 &&
			    (query->objectId < 0 || rail->objectId < 0 || query->objectId != rail->objectId) &&
			    !(rail->bounds.min.x > query->bounds.max.x || rail->bounds.max.x < query->bounds.min.x ||
			      rail->bounds.min.z > query->bounds.max.z || rail->bounds.max.z < query->bounds.min.z ||
			      rail->bounds.min.y > query->bounds.max.y || rail->bounds.max.y < query->bounds.min.y)) {
				ObjectGrindPathEntry * result = (ObjectGrindPathEntry *)this->objectGrindPathQueryResults + this->objectGrindPathResultCnt;
				if (query->results.objectGrindPathResults == NULL) {
					query->results.objectGrindPathResults = result;
				}
				result->id = rail->id;
				result->objectId = rail->objectId;
				query->results.objectGrindPathResultCnt++;
				this->objectGrindPathResultCnt++;
			}
		}
	}
}

// Address: 0x0001D6D0
// Status: matching
void CSysColiManager::TestQueryPairs() {
	this->colliderResultCnt = 0;
	for (ColliderSphereQuery * sphere = this->colliderSphereQueries; sphere != NULL; sphere = sphere->next) {
		for (ColliderSphereQuery * other = sphere->next; other != NULL; other = other->next) {
			this->SphereVsSphere(sphere, other);
		}
		for (ColliderCylinderQuery * cylinder = this->colliderCylinderQueries; cylinder != NULL; cylinder = cylinder->next) {
			this->SphereVsCapsule(sphere, cylinder);
		}
		for (ColliderBoxQuery * box = this->colliderBoxQueries; box != NULL; box = box->next) {
			this->SphereVsBox(sphere, box);
		}
	}
	for (ColliderCylinderQuery * cylinder = this->colliderCylinderQueries; cylinder != NULL; cylinder = cylinder->next) {
		for (ColliderCylinderQuery * other = cylinder->next; other != NULL; other = other->next) {
			this->CylinderVsCylinder(cylinder, other);
		}
		for (ColliderBoxQuery * box = this->colliderBoxQueries; box != NULL; box = box->next) {
			this->CylinderVsBox(cylinder, box);
		}
	}
	for (ColliderBoxQuery * box = this->colliderBoxQueries; box != NULL; box = box->next) {
		for (ColliderBoxQuery * other = box->next; other != NULL; other = other->next) {
			this->BoxVsBox(box, other);
		}
	}
}

// Address: 0x0001D7B0
// Status: matching
// Places a tree by the current matrix, with its children and siblings.
void CSysColiManager::PoseCollisionTree(ObjectModelNode * node) {
	for (; node != NULL; node = node->next) {
		PushMatrix();
		TranslateCoord(&node->position.x);
		RotateCoord(node->angles, 0);
		ScaleCoord(&node->scale.x);
		this->TransformModel(node->model);
		this->PoseCollisionTree(node->child);
		PopMatrix();
	}
}

// Address: 0x0001D810
// Status: matching
// Makes the rail of an object from its file and returns its id. It is placed twice, for the nodes
// of this frame and the last.
UINT CSysColiManager::MakeRail(ObjectGrindPathFile * file, int objectId) {
	UINT size = file->nodeCnt * 3 * sizeof(GrindPathNode) + sizeof(ObjectGrindPathNode);
	ObjectGrindPathNode * rail = (ObjectGrindPathNode *)operator new(size);
	rail->source = (GrindPathNode *)(rail + 1);
	memcpy(rail->source, file->nodes, file->nodeCnt * sizeof(GrindPathNode));
	rail->nodes[0] = rail->source + file->nodeCnt;
	rail->nodes[1] = rail->nodes[0] + file->nodeCnt;
	rail->nodeSet = 0;
	rail->nodeCnt = file->nodeCnt;
	rail->flags = file->flags;
	rail->active = 1;
	rail->id = this->nextRailId;
	rail->objectId = objectId;
	this->nextRailId++;
	UINT bucket = rail->id & 0xFF;
	*this->objectGrindPathListEnds[bucket] = rail;
	rail->bucketPrev = this->objectGrindPathListEnds[bucket];
	this->objectGrindPathListEnds[bucket] = &rail->bucketNext;
	rail->bucketNext = NULL;
	*this->objectGrindPathsEnd = rail;
	rail->prev = this->objectGrindPathsEnd;
	this->objectGrindPathsEnd = &rail->next;
	rail->next = NULL;
	rail->riderCnt = 0;
	this->TransformRail(rail->id);
	this->TransformRail(rail->id);
	return rail->id;
}

// Address: 0x0001D920
// Status: matching
void CSysColiManager::RunAllQueries() {
	this->QueryStage();
	this->QueryObjects();
	this->TestQueryPairs();
}

// Address: 0x0001D940
// Status: matching
void CSysColiManager::PoseObject(void * collision) {
	this->PoseCollisionTree(*(ObjectModelNode * *)collision);
}

// Address: 0x0001D950
// Status: matching
// Makes the collision object of a file's tree, a copy with room for the vertices of two frames; it
// is placed twice, for both.
ObjectCollisionNode * CSysColiManager::MakeObject(CollisionTreeNode * file, int objectId) {
	UINT size = this->CollisionTreeSize(file) + sizeof(ObjectCollisionNode);
	ObjectCollisionNode * node = (ObjectCollisionNode *)operator new(size);
	memset(node, 0, size);
	node->model = (ObjectModelNode *)(node + 1);
	node->id = this->objectCounter;
	node->objectId = objectId;
	node->riderCnt = 0;
	this->objectCounter++;
	UINT bucket = node->id & 0xFF;
	*this->objectCollisionListEnds[bucket] = node;
	node->bucketPrev = this->objectCollisionListEnds[bucket];
	this->objectCollisionListEnds[bucket] = &node->bucketNext;
	*this->objectCollisionsEnd = node;
	node->prev = this->objectCollisionsEnd;
	this->objectCollisionsEnd = &node->next;
	ObjectModelNode * cursor = node->model;
	this->CopyCollisionTree(&cursor, file);
	this->PoseCollisionTree(node->model);
	this->PoseCollisionTree(node->model);
	return node;
}

// Address: 0x0018AD00
// Status: matching
// Symbol: _$E1
// Address: 0x0018C950
// Status: matching
// Symbol: _$E2
// Address: 0x0022FCE8
CSysColiManager g_collisionManager;

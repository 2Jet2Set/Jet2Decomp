/* JSRF Decompilation: JSRF/Stage/CSysColiManager.hpp
CSysColiManager, the class of g_collisionManager, and what it shares with its callers: the collision and grind
path data of a stage, the queries and their results, the colliders, the hits of a trace and the collision
objects.
*/

#ifndef CSYSCOLIMANAGER_HPP
#define CSYSCOLIMANAGER_HPP

#include <stddef.h>
#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/CollisionPlane.hpp"

struct AABB {
	D3DVECTOR min;
	D3DVECTOR max;
};

// What a collision triangle is; a query takes the triangles that have one of the bits of its mask. In the files of
// the stages a triangle has one bit.
enum eSURFACE {
	eSURFACE_FLOOR      = 1 <<  0, // most of the ground
	eSURFACE_FLOOR2     = 1 <<  1, // a floor too; the code treats the two alike
	eSURFACE_WALL       = 1 <<  2,
	eSURFACE_STEP       = 1 <<  3, // low and upright: a skating player goes over it
	eSURFACE_SLIDE      = 1 <<  4, // the player stays upright on it, slowly, and can't dash or boost
	eSURFACE_WALLRIDE   = 1 <<  5,
	eSURFACE_WATER      = 1 <<  6, // the sheets of CWaterStageObject, no other triangle
	eSURFACE_HALFPIPE   = 1 <<  7,
	eSURFACE_CEILING    = 1 <<  8, // the player drops its contact for one with something else
	eSURFACE_NOSTANDING = 1 <<  9, // narrow: CPlayer::FindFreePlace takes the player off it, and the ball cannot rest
	eSURFACE_ENEMYFLOOR = 1 << 10, // these two are asked for by the enemies, the people and the cars only; no
	eSURFACE_ENEMYWALL  = 1 << 11, // triangle of the files has them
	eSURFACE_BYSLOPE    = 1 << 12, // of an object: becomes FLOOR2 or WALL by its slope
	eSURFACE_THROWSUP   = 1 << 13, // a jump downhill goes up too
	eSURFACE_RAILS      = 1 << 14  // in the mask of a query only: the rails too
};

// The masks that several queries share. The player stands on FLOORS and runs into WALLS.
enum eSURFACEMASK {
	eSURFACEMASK_FLOORS      = eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_SLIDE | eSURFACE_HALFPIPE |
	                           eSURFACE_NOSTANDING | eSURFACE_BYSLOPE | eSURFACE_THROWSUP,
	eSURFACEMASK_WALLS       = eSURFACE_WALL | eSURFACE_WALLRIDE | eSURFACE_CEILING | eSURFACE_BYSLOPE,
	eSURFACEMASK_ENEMYFLOORS = eSURFACE_FLOOR | eSURFACE_FLOOR2 | eSURFACE_STEP | eSURFACE_SLIDE | eSURFACE_ENEMYFLOOR,
	eSURFACEMASK_ENEMYWALLS  = eSURFACE_WALL | eSURFACE_WALLRIDE | eSURFACE_ENEMYWALL,
	eSURFACEMASK_ALL         = 0xFFFF
};

struct CollisionTriangle {
	UINT vertexIndices; // three 10-bit indices
	UINT flags;
};

struct CollisionModel {
	AABB                bounds;        // 0x00
	float               transform[16]; // 0x18
	D3DVECTOR *         vertices;      // 0x58
	UINT                vertexCnt;     // 0x5C
	CollisionTriangle * triangles;     // 0x60
	UINT                triangleCnt;   // 0x64
	UINT                unused_0x68;
	UINT                unused_0x6C;
};

struct CollisionModelGroup {
	AABB             bounds;   // 0x00
	CollisionModel * models;   // 0x18
	UINT             modelCnt; // 0x1C
};

struct Collisions {
	CollisionModelGroup * groups;   // 0x00
	UINT                  groupCnt; // 0x04
	UINT                  pad_0x08[6];
};

struct CollisionsEntry {
	Collisions *      header;
	CollisionsEntry * next;
};

struct GrindPathNode {
	D3DVECTOR pos;
	D3DVECTOR normal;
};

enum eGRINDPATH {
	eGRINDPATH_POINT      = 1 << 0,
	eGRINDPATH_LIP        = 1 << 1, // of a halfpipe
	eGRINDPATH_LIPFLIPPED = 1 << 2  // the halfpipe is on the other side
};

// What FindRails looks for: at least one of the places and one of RAILS and LIPS
enum eFINDRAILS {
	eFINDRAILS_STAGE     = 1 << 0,
	eFINDRAILS_OBJECTS   = 1 << 1,
	eFINDRAILS_RAILBACKS = 1 << 2, // rails from behind too
	eFINDRAILS_LIPBACKS  = 1 << 3,
	eFINDRAILS_RAILS     = 1 << 4,
	eFINDRAILS_LIPS      = 1 << 5
};

struct GrindPath {
	GrindPathNode * nodes;   // 0x00
	UINT            nodeCnt; // 0x04
	UINT            flags;   // 0x08
	AABB            bounds;  // 0x0C
};

struct GrindPathGroup {
	GrindPath * * grindPaths;
	UINT          cnt;
};

struct GrindPathEntry {
	GrindPathGroup * * header;
	GrindPathEntry *   next;
};

struct ObjectCollisionNode;
// Entry of the list that registerObjectCollisions appends to
struct ObjectCollisionEntry {
	ObjectCollisionNode *      collision;
	ObjectCollisionEntry * next;
};

// A triangle of the stage in the box of a query
struct StageCollisionQueryResult {
	D3DVECTOR       triangleVertices[3]; // 0x00
	UINT            flags;               // 0x24, the low half of the triangle flags
	UINT            attribute;           // 0x28, the high nibble of the triangle flags
	AABB            bounds;              // 0x2C
	UINT            planeMade;           // 0x44, never set
	TrianglePlane   trianglePlane;       // 0x48
	CollisionSegment triangleSegments[3]; // 0x78
};

struct ObjectGrindPathEntry;

// A triangle of an object in the box of a query: the corners of this frame, then those of the last,
// which the plane is made from
struct ObjectCollisionTriangle {
	D3DVECTOR       vertices[6];  // 0x00
	UINT            flags;        // 0x48
	UINT            attribute;    // 0x4C, the low half of the triangle flags
	UINT            collisionId;  // 0x50, the id of its ObjectCollisionNode
	AABB            bounds;       // 0x54
	int             objectId;     // 0x6C
	UINT            planeMade;    // 0x70, 1 once the plane is made
	TrianglePlane   plane;        // 0x74
	CollisionSegment segments[3];  // 0xA4
};

// What TraceSegment, TraceSphere and TraceSweptSphere record of a hit on a triangle of the stage
struct SegmentStageHit {
	D3DVECTOR vertices[3];
	UINT      flags;          // 0x24, eSURFACE
	UINT      attribute;      // 0x28, of the surface
	D3DVECTOR point;          // 0x2C
	float     distance;       // 0x38, from the start of the segment; of a sphere how deep it is in
	D3DVECTOR offset;         // 0x3C, how far to move the end out of the surface
	D3DVECTOR normal;         // 0x48
	float     fromDistance;   // 0x54, of the start of a sweep to the plane
};
// The same for a triangle of an object: the corners of this frame, then those of the last, whose plane was hit
struct SegmentObjectHit {
	D3DVECTOR vertices[6];    // 0x00
	UINT      flags;          // 0x48
	UINT      attribute;      // 0x4C
	D3DVECTOR point;          // 0x50
	float     distance;       // 0x5C
	D3DVECTOR offset;         // 0x60
	D3DVECTOR normal;         // 0x6C
	float     fromDistance;   // 0x78
	int       objectId;       // 0x7C
	UINT      unused_0x80;
};
struct SegmentHits {
	SegmentStageHit *  stage;
	UINT               stageCnt;
	SegmentObjectHit * object;
	UINT               objectCnt;
};

struct CollisionQueryResults {
	StageCollisionQueryResult * stageResults;
	UINT                        stageResultCnt;
	GrindPath * *               stageGrindPathResults;
	UINT                        stageGrindPathResultCnt;
	ObjectCollisionTriangle *   objectResults;
	UINT                        objectResultCnt;
	ObjectGrindPathEntry *      objectGrindPathResults;
	UINT                        objectGrindPathResultCnt;
};

struct CollisionQuery {
	UINT                  mask;
	int                   objectId;
	AABB                  bounds;
	CollisionQueryResults results;
	CollisionQuery *      next;
};

// What a part of a collider is. A query's mask1 has the bits (1 << type) of what it is itself, its mask2 those of
// what it looks for.
enum eCOLLIDERTYPE {
	eCOLLIDERTYPE_PLAYER,
	eCOLLIDERTYPE_ENEMY,
	eCOLLIDERTYPE_KNOCKEDENEMY,      // an enemy that is thrown along
	eCOLLIDERTYPE_OBJECT,            // of the stage, or a car
	eCOLLIDERTYPE_SLAM,
	eCOLLIDERTYPE_TRAIN,             // or the foot of CArmKaijin
	eCOLLIDERTYPE_EXPLOSION,
	eCOLLIDERTYPE_FIRE,
	eCOLLIDERTYPE_SHOT,
	eCOLLIDERTYPE_BARRICADE,         // or a ribbon of the train
	eCOLLIDERTYPE_MANIKIN,
	// 11: the cylinder ahead of the player and, in mask1, the objects of the stage. Nobody looks for it.
	eCOLLIDERTYPE_BALL         = 12,
	eCOLLIDERTYPE_TAKESCANS,         // this and the other TAKES are in masks only: a player who can take one now
	eCOLLIDERTYPE_CAN,
	eCOLLIDERTYPE_TAKESSTAMINACANS,
	eCOLLIDERTYPE_STAMINACAN,
	eCOLLIDERTYPE_TAKESSOULS,
	eCOLLIDERTYPE_GRAFFITISOUL,
	eCOLLIDERTYPE_TAKESVSITEMS,
	eCOLLIDERTYPE_VSITEM,
	eCOLLIDERTYPE_TAKESFLAGS,
	eCOLLIDERTYPE_FLAG,
	eCOLLIDERTYPE_TAKESTAPES,
	eCOLLIDERTYPE_MYSTERYTAPE
};

// The colliders: parts and a sphere around them all
struct ColliderSpherePart {
	D3DVECTOR4 sphere;
	D3DVECTOR  velocity; // 0x10, the movement since the previous frame
	UINT       type;    // 0x1C, eCOLLIDERTYPE
	UINT       subtype; // 0x20, a ColliderResult shows its bytes
};
struct ColliderSphere {
	ColliderSpherePart * parts;
	UINT                 partCnt;
	union {
		D3DVECTOR4 bounds;
		struct {
			D3DVECTOR centre;
			float     radius;
		};
	};
};
struct ColliderCylinderPart {
	D3DVECTOR from;
	D3DVECTOR to;      // 0x0C
	float     radius;  // 0x18
	D3DVECTOR velocity; // 0x1C, the movement of the centre
	UINT      type;   // 0x28
	UINT      subtype;   // 0x2C
};
struct ColliderCylinder {
	ColliderCylinderPart * parts;
	UINT                   partCnt;
	union {
		D3DVECTOR4 bounds;
		struct {
			D3DVECTOR centre;
			float     radius;
		};
	};
};
struct ColliderBoxPart {
	D3DVECTOR corners[8];
	D3DVECTOR velocity; // 0x60
	UINT      type;    // 0x6C
	UINT      subtype; // 0x70
};
struct ColliderBox {
	ColliderBoxPart * parts;
	UINT              partCnt;
	union {
		D3DVECTOR4 bounds;
		struct {
			D3DVECTOR centre;
			float     radius;
		};
	};
};

// What a collider test reports to one of the two queries: the other's part, its own part, how deep they
// overlap and the direction to the other. The velocities are the movement of the parts since the last frame.
struct ColliderResult {
	UINT             otherType;    // 0x00
	union {
		UINT         otherSubtype; // 0x04
		struct {
			UINT     otherPart     : 8; // 0x04, the part of the other; of a player 1 front, 2 rear, 3 left, 4 right
			UINT     otherCondition : 8;     // 2: not counted
			UINT     otherController : 8;
			UINT     otherTeam : 8;
		};
	};
	D3DVECTOR        otherVelocity;  // 0x08
	UINT             selfType;     // 0x14
	union {
		UINT         selfSubtype;  // 0x18
		struct {
			UINT     selfPart      : 8; // 0x18, the part of the player: 1 front, 2 rear, 3 left, 4 right
			UINT     selfCondition : 8;
			UINT     unused_0x1A : 8;
			UINT     unused_0x1B : 8;
		};
	};
	D3DVECTOR        selfVelocity;   // 0x1C
	float            depth;        // 0x28
	D3DVECTOR        normal;       // 0x2C
	ColliderResult * next;         // 0x38
};

struct ColliderSphereQuery {
	UINT                  mask1;
	UINT                  mask2;
	ColliderSphere *      collider;
	ColliderResult *      results;    // 0x0C, the contacts, NULL for none
	ColliderResult * *    resultsEnd; // 0x10
	UINT                  resultCnt;  // 0x14
	UINT                  unused_0x18;  // 0x18
	UINT                  unused_0x1C;  // 0x1C
	ColliderSphereQuery * next;       // 0x20
};
struct ColliderCylinderQuery {
	UINT                    mask1;
	UINT                    mask2;
	ColliderCylinder *      collider;
	ColliderResult *        results;
	ColliderResult * *      resultsEnd;
	UINT                    resultCnt;
	UINT                    unused_0x18;
	UINT                    unused_0x1C;
	ColliderCylinderQuery * next;
};
struct ColliderBoxQuery {
	UINT               mask1;
	UINT               mask2;
	ColliderBox *      collider;
	ColliderResult *   results;
	ColliderResult * * resultsEnd;
	UINT               resultCnt;
	UINT               unused_0x18;
	UINT               unused_0x1C;
	ColliderBoxQuery * next;
};

// A triangle of an object's collision model
struct ObjectModelTriangle {
	UINT vertexAB; // high half: first vertex, low half: second
	UINT vertexC;  // high half: third vertex, low half: query mask
	UINT flags;    // low half: material flags
};

// A part of an object's collision tree, as the file has it
struct CollisionTreeSource {
	D3DVECTOR * vertices;     // 0x00
	UINT        vertexCnt;    // 0x04
	ObjectModelTriangle * triangles; // 0x08
	UINT        triangleCnt;  // 0x0C
};
struct CollisionTreeNode {
	D3DVECTOR             position;   // 0x00
	int                   angles[3];  // 0x0C
	D3DVECTOR             scale;      // 0x18
	CollisionTreeSource * source; // 0x24
	CollisionTreeNode *   child;  // 0x28
	CollisionTreeNode *   next;   // 0x2C
};

// The copy of a part that CopyCollisionTree puts behind its node
struct ObjectCollisionModel {
	AABB                 bounds;       // 0x00
	int                  frame;        // 0x18
	D3DVECTOR *          source;       // 0x1C, the untransformed vertices
	D3DVECTOR *          vertices[2];  // 0x20, as they are now and as they were
	UINT                 vertexCnt;    // 0x28
	ObjectModelTriangle * triangles;   // 0x2C
	UINT                 triangleCnt;  // 0x30
};
struct ObjectModelNode {
	D3DVECTOR             position;   // 0x00
	int                   angles[3];  // 0x0C
	D3DVECTOR             scale;      // 0x18
	ObjectCollisionModel * model; // 0x24
	ObjectModelNode *     child;  // 0x28
	ObjectModelNode *     next;   // 0x2C
};

// The collision object of an object file, made by MakeObject. It stands in objectCollisionLists by the low
// byte of its id, and in objectCollisions.
struct ObjectRider {
	int       actId;
	D3DVECTOR position;
	float     weight;
};
struct ObjectCollisionNode {
	ObjectModelNode *        model;      // 0x00, the tree
	UINT                     id;         // 0x04
	int                      objectId;   // 0x08, -1 for none
	ObjectRider     riders[4];           // 0x0C
	UINT                     riderCnt;   // 0x5C
	ObjectCollisionNode * *  bucketPrev; // 0x60
	ObjectCollisionNode *    bucketNext; // 0x64
	ObjectCollisionNode * *  prev;       // 0x68
	ObjectCollisionNode *    next;       // 0x6C
};

// Who grinds the rail of an object
struct RailRider {
	int   actId;    // 0x00
	int   segment;  // 0x04
	float t;        // 0x08, how far along the segment
	float weight;   // 0x0C
	BOOL  backwards; // 0x10
};

// The rail of an object. It stands in objectGrindPathLists by the low byte of its id, and in objectGrindPaths.
struct ObjectGrindPathNode {
	GrindPathNode *       source;     // 0x00, the untransformed nodes
	GrindPathNode *       nodes[2];   // 0x04, the one nodeSet selects
	int                   nodeSet;    // 0x0C
	AABB                  bounds;     // 0x10
	UINT                  nodeCnt;    // 0x28
	UINT                  flags;      // 0x2C, eGRINDPATH
	int                   objectId;   // 0x30, -1 for none
	int                   active;     // 0x34
	UINT                  id;         // 0x38
	RailRider riders[4];                // 0x3C
	UINT                  riderCnt;   // 0x8C
	ObjectGrindPathNode * * bucketPrev; // 0x90
	ObjectGrindPathNode * bucketNext; // 0x94
	ObjectGrindPathNode * * prev;     // 0x98, in objectGrindPaths
	ObjectGrindPathNode * next;       // 0x9C
};

// A rail of an object in the box of a query
struct ObjectGrindPathEntry {
	UINT id;
	int  objectId;
};

// What FindRails records of a rail or lip of the stage, and of an object
struct GrindPathHit {
	GrindPath * path;       // 0x00
	D3DVECTOR   point;      // 0x04, the nearest point of the rail
	UINT        segment;    // 0x10, the node it ends at
	float       t;          // 0x14, how far along the segment
	BOOL        backwards;  // 0x18, against the order of the nodes
	float       distance;   // 0x1C, from the start of the query segment
};
struct ObjectGrindPathHit {
	ObjectGrindPathNode * rail;
	D3DVECTOR             point;
	UINT                  segment;
	float                 t;
	BOOL                  backwards;
	float                 distance;
	UINT                  id;       // 0x20
	UINT                  unused_0x24;
};
struct GrindPathHits {
	GrindPathHit *       stage;
	UINT                 stageCnt;
	ObjectGrindPathHit * object;
	UINT                 objectCnt;
};

struct Motion;

// The rails of an object file: the nodes (position and normal) and their flags
struct ObjectGrindPathFile {
	GrindPathNode * nodes;   // 0x00
	UINT            nodeCnt; // 0x04
	UINT            flags;   // 0x08
};

struct CSysColiManager {
	CollisionsEntry * *          collisionsEntriesTail;        // 0x00
	GrindPathEntry * *           grindPathEntriesTail;         // 0x04
	ObjectCollisionEntry * * objectCollisionEntryListTail; // 0x08
	CollisionQuery * *           queriesTail;                  // 0x0C
	CollisionsEntry *            collisionsEntries;            // 0x10
	GrindPathEntry *             grindPathEntries;             // 0x14
	ObjectCollisionEntry *   objectCollisionEntryList;     // 0x18
	CollisionQuery *             queries;                      // 0x1C
	ColliderSphereQuery * *      colliderSphereQueriesEnd;     // 0x20
	ColliderCylinderQuery * *    colliderCylinderQueriesEnd;   // 0x24
	ColliderBoxQuery * *         colliderBoxQueriesEnd;        // 0x28
	ColliderSphereQuery *        colliderSphereQueries;        // 0x2C
	ColliderCylinderQuery *      colliderCylinderQueries;      // 0x30
	ColliderBoxQuery *           colliderBoxQueries;           // 0x34
	UINT                         stageResultCnt;               // 0x38
	UINT                         stageGrindPathResultCnt;      // 0x3C
	UINT                         objectResultCnt;              // 0x40
	UINT                         objectGrindPathResultCnt;     // 0x44
	StageCollisionQueryResult *  stageCollisionQueryResults;   // 0x48, 1500 of them
	GrindPath * *                grindPathQueryResults;        // 0x4C
	void *                       objectQueryResults;           // 0x50
	void *                       objectGrindPathQueryResults;  // 0x54
	UINT                         colliderResultCnt;            // 0x58
	void *                       colliderResults;              // 0x5C
	UINT                         stageTraceCnt;                // 0x60
	UINT                         grindPathTraceCnt;            // 0x64
	UINT                         objectTraceCnt;               // 0x68
	UINT                         objectGrindPathTraceCnt;      // 0x6C
	void *                       stageCollisionTraces;         // 0x70
	void *                       grindPathTraces;              // 0x74
	void *                       objectTraces;                 // 0x78
	void *                       objectGrindPathTraces;        // 0x7C
	UINT                         objectCounter;                // 0x80
	ObjectCollisionNode *        objectCollisionLists[256];    // 0x84
	ObjectCollisionNode * *      objectCollisionListEnds[256]; // 0x484
	ObjectCollisionNode *        objectCollisions;             // 0x884
	ObjectCollisionNode * *      objectCollisionsEnd;          // 0x888
	UINT                         nextRailId;                   // 0x88C
	ObjectGrindPathNode *        objectGrindPathLists[256];    // 0x890
	ObjectGrindPathNode * *      objectGrindPathListEnds[256]; // 0xC90
	ObjectGrindPathNode *        objectGrindPaths;             // 0x1090
	ObjectGrindPathNode * *      objectGrindPathsEnd;          // 0x1094
	MGLTRANSFORMVERTICES         transform;                    // 0x1098
	D3DVECTOR4 *                 stageCollisionVertices;       // 0x10A8

	CSysColiManager();
	~CSysColiManager();
	void reset();
	void registerStageCollisions(CollisionsEntry * ent);
	void registerStageGrindPath(GrindPathEntry * ent);
	void registerObjectCollisions(ObjectCollisionEntry * ent);
	void addQuery(CollisionQuery * query, int objectId);
	void addColliderSphereQuery(ColliderSphereQuery * query);
	void addColliderCylinderQuery(ColliderCylinderQuery * query);
	void addColliderBoxQuery(ColliderBoxQuery * query);
	void QueryStage();
	BOOL AxisBoxesOverlap(AABB * boundsA, AABB * boundsB);
	BOOL SpheresTouch(CollisionSphere * sphereA, CollisionSphere * sphereB, float * depth);
	BOOL SphereTouchesCapsule(CollisionSphere * sphere, ColliderCylinderPart * capsule, float * depth);
	BOOL SphereTouchesBox(CollisionSphere * sphere, D3DVECTOR * corners, float * depth);
	BOOL CapsulesTouch(ColliderCylinderPart * capsuleA, ColliderCylinderPart * capsuleB, float * depth);
	BOOL CapsuleTouchesBox(ColliderCylinderPart * capsule, D3DVECTOR * corners, float * depth);
	BOOL BoxesTouch(D3DVECTOR * cornersA, D3DVECTOR * cornersB, float * depth);
	void CopyCollisionTree(ObjectModelNode * * cursor, CollisionTreeNode * src);
	int  CollisionTreeSize(CollisionTreeNode * node);
	void MoveObjectCollision(ObjectCollisionNode * collision, Motion * motion, float frame);
	void RemoveObject(ObjectCollisionNode * node);
	void AddRider(UINT id, int actId, D3DVECTOR * position, float weight);
	ObjectGrindPathNode * FindGrindPathNode(UINT id);
	void AddRailRider(UINT id, int actId, int segment, float t, float weight, BOOL backwards);
	void SegmentBounds(AABB * out, D3DVECTOR * a, D3DVECTOR * b);
	void SegmentBoundsGrown(AABB * out, D3DVECTOR * a, D3DVECTOR * b, float extent);
	void TriangleBounds(AABB * out, D3DVECTOR * a, D3DVECTOR * b, D3DVECTOR * c);
	void PointsBounds(AABB * outBounds, D3DVECTOR * points, UINT cnt);
	void makeAABB(AABB * outBounds, D3DVECTOR * inBounds, UINT count, float extent);
	void PathBounds(AABB * bounds, GrindPathNode * points, UINT count);
	void GrowSphere(D3DVECTOR4 * sphere, D3DVECTOR4 * other);
	void SphereColliderBounds(ColliderSphere * collider);
	void CylinderColliderBounds(ColliderCylinder * collider);
	void SphereOfCorners(D3DVECTOR4 * sphere, D3DVECTOR * corners);
	void BoxColliderBounds(ColliderBox * collider);
	float DepthInSphere(D3DVECTOR * point, D3DVECTOR * centre, D3DVECTOR * direction, float radius);
	BOOL FindRails(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, float extent, GrindPathHits * hits, D3DVECTOR * dirA, D3DVECTOR * dirB, UINT mask, int objectId);
	BOOL TraceSegment(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, SegmentHits * hits, UINT mask, int objectId);
	int  NearestContact(SegmentHits * hits, void * * nearest);
	void TransformSphereCollider(ColliderSphere * out, ColliderSphere * templ);
	void TransformCylinderCollider(ColliderCylinder * out, ColliderCylinder * templ);
	ColliderSphere * createColliderSphere(ColliderSphere * templ);
	ColliderCylinder * createColliderCylinder(ColliderCylinder * templ);
	void freeCollider(void * collider);
	void RelocateTree(CollisionTreeNode * node, int offset);
	void AddIfNonZero(int * target, int delta);
	void CollectObjectTriangles(CollisionQuery * query, ObjectModelNode * node, UINT collisionId, UINT objectNumber);
	void SphereVsSphere(ColliderSphereQuery * a, ColliderSphereQuery * b);
	void SphereVsCapsule(ColliderSphereQuery * a, ColliderCylinderQuery * b);
	void SphereVsBox(ColliderSphereQuery * a, ColliderBoxQuery * b);
	void CylinderVsCylinder(ColliderCylinderQuery * a, ColliderCylinderQuery * b);
	void CylinderVsBox(ColliderCylinderQuery * a, ColliderBoxQuery * b);
	void BoxVsBox(ColliderBoxQuery * a, ColliderBoxQuery * b);
	void TransformModel(ObjectCollisionModel * model);
	void RemoveRail(UINT id);
	void SetRailActive(UINT id, BOOL active);
	void TransformRail(UINT id);
	BOOL TraceSweptSphere(CollisionQueryResults * candidates, D3DVECTOR * from, D3DVECTOR * to, float radius, SegmentHits * hits, UINT mask, D3DVECTOR * ref, int objectId);
	BOOL TraceSphere(CollisionQueryResults * candidates, D3DVECTOR * centre, float radius, SegmentHits * hits, UINT mask, int objectId);
	void QueryObjects();
	void TestQueryPairs();
	void PoseCollisionTree(ObjectModelNode * node);
	UINT MakeRail(ObjectGrindPathFile * file, int objectId);
	void RunAllQueries();
	void PoseObject(void * collision);
	ObjectCollisionNode * MakeObject(CollisionTreeNode * file, int objectId);
};

extern CSysColiManager g_collisionManager;

float __cdecl IntersectPlanes(CollisionLine * out, CollisionPlane * planeA, CollisionPlane * planeB);

#endif

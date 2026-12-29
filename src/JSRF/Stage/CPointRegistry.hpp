/* JSRF Decompilation: JSRF/Stage/CPointRegistry.hpp
CPointRegistry, a table of registered points, and its queries.
*/

#ifndef CPOINTREGISTRY_HPP
#define CPOINTREGISTRY_HPP

#include "../Event/Action.hpp"
#include <xtl.h>
#include "PlaneRegionManager.hpp"

// What a point that a player can lock on to belongs to
enum ePOINTTYPE {
	ePOINTTYPE_PLAYER,
	ePOINTTYPE_ENEMY,        // whatever is painted or knocked over
	ePOINTTYPE_TALKCHARACTER
};

// A registered point. The lookups by id start at the bucket but follow next, the list of all points, not
// bucketNext; they find a point all the same, as the later points of a bucket come later in that list too.
struct RegisteredPoint {
	D3DVECTOR         position;   // 0x00
	int               type;       // 0x0C, a bit of typeMask of the queries that look for it
	int               id;         // 0x10
	BOOL              enabled;    // 0x14
	int               owner;      // 0x18, the object it belongs to; a query with excludeOwner skips it
	BOOL              forcesLockOn;     // 0x1C, a query that tests it takes it whatever the distance
	int               team;       // 0x20, -1 for none, else tested against a query's queryTeam
	DWORD             hitValues[4]; // 0x24, the values of the queries that hit it
	UINT              hitCount;   // 0x34
	DWORD             pickValues[4]; // 0x38, the values of the queries that picked it
	UINT              pickCount;  // 0x48
	RegisteredPoint *   bucketNext; // 0x4C
	RegisteredPoint * * bucketPrev; // 0x50
	RegisteredPoint *   next;       // 0x54
	RegisteredPoint * * prev;       // 0x58
};

// A query; its owner keeps it, as CPlayer does its lock on
struct PointQuery {
	D3DVECTOR         position;   // 0x00
	D3DVECTOR         direction;  // 0x0C
	D3DVECTOR         segmentStart; // 0x18, the point is the nearest to this segment
	D3DVECTOR         segmentEnd;   // 0x24
	int               angle;      // 0x30, Cos(angle / 2) limits the direction
	float             minDistance; // 0x34, least distance
	float             maxDistance[3]; // 0x38, by the type of the point
	float             heightAbove; // 0x44
	float             heightBelow; // 0x48
	BOOL              keepResult;    // 0x4C, records its value in the points hit by the previous result
	DWORD             value;      // 0x50, given to the points hit
	int               excludeOwner; // 0x54, points with this owner are skipped
	int               result;     // 0x58, id of the point found, or -1
	DWORD             typeMask;   // 0x5C, the bits 1 << ePOINTTYPE
	int               ownTeamOnly;    // 0x60, 0: points of queryTeam are skipped, 1: only they pass
	int               queryTeam;  // 0x64
	PointQuery *   next;       // 0x68
};

float __fastcall Cos(int x);
void  __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
float __fastcall DistanceXZ(float * point, float * query);

// vtable 0x001CC618
struct CPointRegistry {
	struct RegisteredPoint *   buckets[256];     // 0x004, by the low byte of the id
	struct RegisteredPoint * * bucketTails[256]; // 0x404
	struct RegisteredPoint *   points;           // 0x804
	struct RegisteredPoint * * pointsTail;       // 0x808
	struct PointQuery *   queries;          // 0x80C
	struct PointQuery * * queriesTail;      // 0x810
	int                      nextId;           // 0x814

	CPointRegistry();
	virtual ~CPointRegistry();

	int                    AddPoint(int type, BOOL forcesLockOn, int owner, int team);
	struct RegisteredPoint * FindPoint(int id);
	void                   ClearQueries();
	void                   RunQueries();
	void                   SetPointEnabled(int id, BOOL enabled);
	void                   AddQuery(struct PointQuery * query);
	void                   RemovePoint(int id);
	void                   SetPointPosition(int id, D3DVECTOR * position);
};
extern CPointRegistry g_pointRegistry;

#endif

/* JSRF Decompilation: MUSASHI/CollisionPlane.hpp
Planes, triangles, segments and lines in space, tested and built with SSE; every vector is padded to 16 bytes. */

#ifndef COLLISIONPLANE_HPP
#define COLLISIONPLANE_HPP

#include <xtl.h>

// A plane: a point on it, the unit normal and its distance from the origin
struct CollisionPlane {
	D3DVECTOR point;    // 0x00
	float     distance; // 0x0C dot(point, normal)
	D3DVECTOR normal;   // 0x10
	DWORD     unused_0x1C;
};

// The plane of a triangle, whose first corner is the point
struct TrianglePlane : CollisionPlane {
	void *    cornerB;
	void *    cornerC;
	DWORD     pad_0x28[2];
};

// The line where two planes meet (IntersectPlanes)
struct PlaneLine {
	D3DVECTOR point;     // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR direction; // 0x10
	DWORD     unused_0x1C;
};

struct SegmentRecord {
	D3DVECTOR start;     // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR direction; // 0x10
	DWORD     unused_0x1C;
	D3DVECTOR end;       // 0x20
	DWORD     unused_0x2C;

	SegmentRecord() {}
};

// The points, planes and segments are given as float pointers.
BOOL __fastcall IsPointBetween(float * segment, float * point);
float __fastcall DistanceToLine(float * out, float * point, float * segment);
void __cdecl MakeSegment(float * out, float * from, float * to);
BOOL __fastcall IsInTriangle(float * plane, float * point);
float __fastcall DistanceToPlane(float * out, float * point, float * plane);
void __cdecl MakePlane(float * plane, float * vertex0, float * vertex1, float * vertex2);
void __cdecl MakeTriangle(float * plane, float * vertex0, float * vertex1, float * vertex2);
float __cdecl DistanceBetweenLines(float * closestA, float * closestB, float * lineA, float * lineB);
BOOL __fastcall IntersectLinePlane(float * out, float * line, float * plane);
void __cdecl MakeLine(float * out, float * start, float * end);
BOOL __fastcall AreParallel(float * lineA, float * lineB);

#endif

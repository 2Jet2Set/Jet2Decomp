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
	D3DVECTOR * cornerB;
	D3DVECTOR * cornerC;
	DWORD     pad_0x28[2];
};

struct CollisionSphere {
	D3DVECTOR centre;
	float     radius;
};

// A line: a point on it and its unit direction
struct CollisionLine {
	D3DVECTOR point;     // 0x00
	float     unused_0x0C;
	D3DVECTOR direction; // 0x10
	float     unused_0x1C;
};

// The piece of a line from its point to an end
struct CollisionSegment : CollisionLine {
	D3DVECTOR end;       // 0x20
	float     unused_0x2C;
};

// The way that a member of a manager goes in a frame
struct SegmentRecord : CollisionSegment {
	SegmentRecord() {}
};

// Whether the spheres overlap; out gets the square of the distance of their centres
BOOL __fastcall SpheresOverlap(float * out, CollisionSphere * sphereA, CollisionSphere * sphereB);
BOOL __fastcall IsPointBetween(CollisionSegment * segment, D3DVECTOR * point);
float __fastcall DistanceToLine(D3DVECTOR * out, D3DVECTOR * point, CollisionLine * line);
void __cdecl MakeSegment(CollisionSegment * out, D3DVECTOR * from, D3DVECTOR * to);
BOOL __fastcall IsInTriangle(TrianglePlane * triangle, D3DVECTOR * point);
float __fastcall DistanceToPlane(D3DVECTOR * out, D3DVECTOR * point, CollisionPlane * plane);
void __cdecl MakePlane(CollisionPlane * out, D3DVECTOR * cornerA, D3DVECTOR * cornerB, D3DVECTOR * cornerC);
void __cdecl MakeTriangle(TrianglePlane * out, D3DVECTOR * cornerA, D3DVECTOR * cornerB, D3DVECTOR * cornerC);
float __cdecl DistanceBetweenLines(D3DVECTOR * closestA, D3DVECTOR * closestB, CollisionLine * lineA, CollisionLine * lineB);
BOOL __fastcall IntersectLinePlane(D3DVECTOR * out, CollisionLine * line, CollisionPlane * plane);
void __cdecl MakeLine(CollisionLine * out, D3DVECTOR * start, D3DVECTOR * end);
BOOL __fastcall AreParallel(CollisionLine * lineA, CollisionLine * lineB);

#endif

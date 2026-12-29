/* JSRF Decompilation: JSRF/Stage/PlaneRegionManager.hpp
CSysPlaneRegionManager (vtable 0x001CB094), the class of g_PlaneRegionManager: the plane regions, made by the
mission's commands, and the members, one per CPlayer, whose way is tested against them every frame.
*/

#ifndef PLANEREGIONMANAGER_HPP
#define PLANEREGIONMANAGER_HPP

#include <stddef.h>
#include <xtl.h>
#include "../../MUSASHI/CollisionPlane.hpp"


float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);

// The four points of a region in the mission file
struct PlaneRegionSource {
	D3DVECTOR p0;        // 0x00
	D3DVECTOR p1;        // 0x0C
	D3DVECTOR p2;        // 0x18
	D3DVECTOR p3;        // 0x24
};

// What a member that crosses a region leaves in the buffer
struct PlaneHit {
	DWORD kind;
	DWORD id;
	DWORD controllerIndex; // 0x08, the member's (PlaneRegionMember in PlayerHelpers.hpp)
};

// A region: two planes, and the hits of this frame
struct PlaneRegion {
	TrianglePlane       a;          // 0x00
	TrianglePlane       b;          // 0x30
	PlaneRegion * * prevNext;   // 0x60
	PlaneRegion *   next;       // 0x64
	PlaneHit *      hits;       // 0x68, in the buffer of the manager
	int                 hitCount;   // 0x6C
};

// A member; its CPlayer sets controllerIndex
struct PlaneRegionMember {
	SegmentRecord              line;     // 0x00
	DWORD                     kind;
	DWORD                     id;
	DWORD                     controllerIndex; // 0x38
	PlaneRegionMember * * prevNext; // 0x3C
	PlaneRegionMember *   next;     // 0x40
};

struct CSysPlaneRegionManager {
	PlaneRegion *         regions;      // 0x04
	PlaneRegion * *       regionsTail;  // 0x08
	PlaneRegionMember *   members;      // 0x0C
	PlaneRegionMember * * membersTail;  // 0x10
	PlaneHit *            buffer;       // 0x14, the hits of all regions of a frame
	int                       used;         // 0x18, hits already in the buffer

	CSysPlaneRegionManager() : regions(NULL), regionsTail(&regions), members(NULL), membersTail(&members), buffer((PlaneHit *)operator new(sizeof(PlaneHit) * 1000)), used(0) { }
	virtual ~CSysPlaneRegionManager();

	PlaneRegion * AddPlaneRegion(PlaneRegionSource * section);
	void freePlaneRegion(void * regionToFree);
	PlaneRegionMember * AddMember();
	void RemoveMember(void * memberToRemove);
	void SetMemberSegment(void * member, D3DVECTOR * previous, D3DVECTOR * position);
	void TestMembers();
};
extern CSysPlaneRegionManager g_PlaneRegionManager;

#endif

/* JSRF Decompilation: JSRF/Stage/CSysDeathWarpManager.hpp
CSysDeathWarpManager (vtable 0x001C4D50), the class of g_DeathWarpManager: the death warp regions and the
members, one per CPlayer, that are tested against them.
*/

#ifndef CSYSDEATHWARPMANAGER_HPP
#define CSYSDEATHWARPMANAGER_HPP

#include <stddef.h>
#include <xtl.h>
#include "../../MUSASHI/CollisionPlane.hpp"


// A region of the mission file: four points per section, and what a member that enters it gets
// What a death warp does to the player who crosses it (its id)
enum eDEATHWARP {
	eDEATHWARP_WATER,      // the player drowns
	eDEATHWARP_PITTOSTART, // a fall, and back to the start
	eDEATHWARP_PIT         // a fall, and back to the warp's place
};

struct DeathWarpSection {
	D3DVECTOR p0;        // 0x00
	D3DVECTOR p1;        // 0x0C
	D3DVECTOR p2;        // 0x18
	D3DVECTOR p3;        // 0x24
};
struct DeathWarpSource {
	DWORD                  id;          // 0x00
	DeathWarpSection * sections;    // 0x04
	UINT                   count;       // 0x08
	DWORD                  unused_0x0C;
	D3DVECTOR              position;    // 0x10, where the member is put
	DWORD                  section;     // 0x1C, of the race, that the member goes to
	DWORD                  angles[3];   // 0x20, and its angles there
	DWORD                  unused_0x2C;
};

// A region, with two planes per section behind it
struct DeathWarp {
	struct DeathWarpPlanes * planes;    // 0x00
	UINT                         count;     // 0x04
	DWORD                        id;        // 0x08
	D3DVECTOR                    position;  // 0x0C
	DWORD                        angles[3];     // 0x18
	DWORD                        section;       // 0x24
	DeathWarp * *            prevNext;  // 0x28
	DeathWarp *              next;      // 0x2C
};
struct DeathWarpPlanes {
	TrianglePlane a;
	TrianglePlane b;
};

// A member tested against the regions
struct DeathWarpMember {
	SegmentRecord                line;         // 0x00
	DeathWarpMember * *     prevNext;     // 0x30
	DeathWarpMember *       next;         // 0x34
	BOOL                        crossed;      // 0x38
	DWORD                       id;           // 0x3C, of the region, eDEATHWARP
	D3DVECTOR                   hit;          // 0x40, where the line crossed the plane
	D3DVECTOR                   position;     // 0x4C, of the region
	DWORD                       angles[3];    // 0x58, the player is put at
	DWORD                       section;      // 0x64, of the race
};

struct CSysDeathWarpManager {
	DeathWarp *           warps;        // 0x04
	DeathWarp * *         warpsTail;    // 0x08
	DeathWarpMember *     members;      // 0x0C
	DeathWarpMember * *   membersTail;  // 0x10
	DWORD                     unknown5;     // 0x14

	CSysDeathWarpManager();
	virtual ~CSysDeathWarpManager();

	DeathWarp * AddDeathWarp(DeathWarpSource * source);
	void freeDeathWarp(void * warpToFree);
	DeathWarpMember * AddMember();
	void RemoveMember(void * memberToUnlink);
	void TestMembers();
	void SetMemberLine(DeathWarpMember * member, D3DVECTOR * previous, D3DVECTOR * position);
};
extern CSysDeathWarpManager g_DeathWarpManager;

#endif

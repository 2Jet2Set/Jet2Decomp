/* JSRF Decompilation: JSRF/Stage/CSysBoxRegionManager.hpp
CSysBoxRegionManager (vtable 0x001CB0F0), the class of g_BoxRegionManager: regions of one or more volumes,
made by the mission's commands, and the members, one per CPlayer, that are tested against them every frame.
*/

#ifndef CSYSBOXREGIONMANAGER_HPP
#define CSYSBOXREGIONMANAGER_HPP

#include <stddef.h>
#include <xtl.h>

// Whether a point is inside a volume (CSysTagManager.hpp)
BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);

// The planes of a volume, as in TagVolume
struct AreaVolume {
	D3DVECTOR vectors[12];
};

struct AreaSource {
	AreaVolume * volumes; // 0x00
	UINT                count;   // 0x04
};

// What a member inside a region leaves in the buffer
struct AreaHit {
	DWORD kind;
	DWORD id;
};

struct BoxArea {
	AreaVolume * volumes;   // 0x00, a copy of the source
	UINT                count;     // 0x04
	BoxArea * *     prevNext;  // 0x08
	BoxArea *       next;      // 0x0C
	AreaHit *        hits;      // 0x10, in the buffer of the manager
	int                 hitCount;  // 0x14
};

// A member; its first three values are the position that is tested
struct BoxAreaMember {
	D3DVECTOR             position;  // 0x00
	DWORD                 kind;             // copied into the hit
	DWORD                 id;
	BoxAreaMember * * prevNext;  // 0x14
	BoxAreaMember *   next;      // 0x18
};

struct CSysBoxRegionManager {
	BoxArea *         regions;      // 0x04
	BoxArea * *       regionsTail;  // 0x08
	BoxAreaMember *   members;      // 0x0C
	BoxAreaMember * * membersTail;  // 0x10
	AreaHit *          buffer;       // 0x14, the hits of all regions of a frame
	int                   used;         // 0x18, hits in the buffer so far

	CSysBoxRegionManager() : regions(NULL), regionsTail(&regions), members(NULL), membersTail(&members), buffer((AreaHit *)operator new(sizeof(AreaHit) * 100)), used(0) { }
	virtual ~CSysBoxRegionManager();

	BoxArea * AddBoxRegion(AreaSource * source);
	void freeBoxRegion(unsigned * regionToFree);
	BoxAreaMember * AddMember();
	void RemoveMember(void * memberToRemove);
	void SetMemberPosition(void * member, D3DVECTOR * position);
	void TestMembers();
};
extern CSysBoxRegionManager g_BoxRegionManager;

#endif

/* JSRF Decompilation: JSRF/Stage/CSysRouteSectionManager.hpp
CSysRouteSectionManager (vtable 0x001CB0A0), the class of g_routeSectionManager: regions made of sections, for
CPlayerInput, and the members, one per CPlayer, that are tested against them every frame. A section is a box
of eight points that is entered and left through its two quads (kind 0) or a volume (kinds 1 and 2).
*/

#ifndef CSYSROUTESECTIONMANAGER_HPP
#define CSYSROUTESECTIONMANAGER_HPP

#include "PlaneRegionManager.hpp"

BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);

// The planes of a volume, as in TagVolume
struct SectionVolume {
	D3DVECTOR vectors[12];
};

// The kinds of section
enum eROUTESECTION {
	eROUTESECTION_QUADS,    // crossed
	eROUTESECTION_VOLUME,
	eROUTESECTION_KEPTCLEAR // a volume in which none may be
};

// A section as CPlayerInput gives it: the kind in the low 16 bits, with the sign bit if it is inverted, that
// is concerns the region's own team, and the data
struct SectionSource {
	int    kind;     // 0x00
	void * data;     // 0x04, of kind 0 eight points, of the others a SectionVolume
};

// A section
struct RegionSection {
	UINT          kind;        // 0x000
	BOOL          inverted;    // 0x004
	TrianglePlane planes[4];   // 0x008, kind 0: two planes per quad
	int           hit[32];     // 0x0C8, per member: its team while it is in the section, else -1
	SectionVolume volume;      // 0x148, kinds 1 and 2
};

struct SectionRegion {
	UINT              id;        // 0x00, the member with this id is not tested
	int               team;      // 0x04
	RegionSection *  sections;  // 0x08
	UINT              count;     // 0x0C
	SectionRegion * * prevNext;  // 0x10
	SectionRegion *   next;      // 0x14
};

struct SectionMember {
	UINT             id;         // 0x00, the controller index of the player
	int              team;       // 0x04
	D3DVECTOR        position;   // 0x08
	SegmentRecord     line;       // 0x14, from the previous to the current position
	SectionMember * * prevNext;  // 0x44
	SectionMember *  next;       // 0x48
};

struct CSysRouteSectionManager {
	SectionRegion *    regions;       // 0x04
	SectionRegion * *  regionsTail;   // 0x08
	SectionMember *    members;       // 0x0C
	SectionMember * *  membersTail;   // 0x10
	int                memberTeam[32]; // 0x14, per id: the team of its member this frame, else -1

	CSysRouteSectionManager();
	virtual ~CSysRouteSectionManager();

	SectionRegion * AddSectionRegion(SectionSource * sources, UINT count, UINT id, int team);
	void RemoveRegion(void * regionToRemove);
	SectionMember * AddMember(UINT id, int team);
	void RemoveMember(void * memberToRemove);
	void MoveMember(void * memberToMove, D3DVECTOR * previous, D3DVECTOR * position);
	BOOL AreSectionsClosed(SectionRegion * region, int * sectionIndices, UINT count);
	void TestMembers();
};
extern CSysRouteSectionManager g_routeSectionManager;

#endif

/* JSRF Decompilation: JSRF/Stage/PlaneRegionManager.cpp
g_PlaneRegionManager: which members cross the planes of the mission in a frame.
*/

#include "PlaneRegionManager.hpp"

// Address: 0x000656D0
// Status: matching
// Adds a region: the section becomes two triangles.
PlaneRegion * CSysPlaneRegionManager::AddPlaneRegion(PlaneRegionSource * section) {
	PlaneRegion * region = (PlaneRegion *)operator new(sizeof(PlaneRegion));
	MakeTriangle((float *)&region->a, (float *)&section->p0, (float *)&section->p3, (float *)&section->p2);
	MakeTriangle((float *)&region->b, (float *)&section->p0, (float *)&section->p2, (float *)&section->p1);
	region->next = NULL;
	*this->regionsTail = region;
	region->prevNext = this->regionsTail;
	this->regionsTail = &region->next;
	return region;
}

// Address: 0x00065730
// Status: matching
void CSysPlaneRegionManager::freePlaneRegion(void * regionToFree) {
	PlaneRegion * region = (PlaneRegion *)regionToFree;
	*region->prevNext = region->next;
	if (region->next != NULL) {
		region->next->prevNext = region->prevNext;
	} else {
		this->regionsTail = region->prevNext;
	}
	operator delete(region);
}

// Address: 0x00065770
// Status: matching
// Adds a member; a CPlayer keeps one.
PlaneRegionMember * CSysPlaneRegionManager::AddMember() {
	PlaneRegionMember * member = (PlaneRegionMember *)operator new(sizeof(PlaneRegionMember));
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x000657A0
// Status: matching
void CSysPlaneRegionManager::RemoveMember(void * memberToRemove) {
	PlaneRegionMember * member = (PlaneRegionMember *)memberToRemove;
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

// Address: 0x000657E0
// Status: matching
// Sets the member's line of this frame. Also called on g_RacePathManager; doesn't use this.
void CSysPlaneRegionManager::SetMemberSegment(void * member, D3DVECTOR * previous, D3DVECTOR * position) {
	MakeSegment((float *)member, (float *)previous, (float *)position);
}

// Address: 0x00065800
// Status: matching
// Gives every region the members whose line crosses it from the front this frame.
void CSysPlaneRegionManager::TestMembers() {
	this->used = 0;
	for (PlaneRegion * region = this->regions; region != NULL; region = region->next) {
		// a defect: used never grows, so the hits of a region are overwritten by those of the next
		region->hits = this->buffer + this->used;
		PlaneRegionMember * member = this->members;
		region->hitCount = 0;
		for (; member != NULL; member = member->next) {
			if (vDot(&member->line.direction, &region->a.normal) < 0.0f) {
				D3DVECTOR hit;
				if ((IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&region->a) && IsPointBetween((float *)&member->line, (float *)&hit) &&
				     IsInTriangle((float *)&region->a, (float *)&hit)) ||
				    (IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&region->b) && IsPointBetween((float *)&member->line, (float *)&hit) &&
				     IsInTriangle((float *)&region->b, (float *)&hit))) {
					region->hits[region->hitCount].kind = member->kind;
					region->hits[region->hitCount].id = member->id;
					region->hits[region->hitCount].controllerIndex = member->controllerIndex;
					region->hitCount++;
				}
			}
		}
	}
}

inline CSysPlaneRegionManager::~CSysPlaneRegionManager() {
	if (buffer) {
			operator delete(buffer);
		}
}

// Address: 0x0018AE20
// Status: matching
// Symbol: _$E1
// Address: 0x0018CA30
// Status: matching
// Symbol: _$E2
// Address: 0x001FB804
CSysPlaneRegionManager g_PlaneRegionManager;

// Address: 0x00065910
// Status: matching
// CSysPlaneRegionManager::`scalar_deleting_destructor', generated with the global.

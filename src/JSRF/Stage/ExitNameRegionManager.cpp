/* JSRF Decompilation: JSRF/Stage/ExitNameRegionManager.cpp
g_ExitNameRegionManager: which members are where the name of an exit is shown.
*/

#include "ExitNameRegionManager.hpp"

// Address: 0x0001DC20
// Status: matching
void * CSysExitNameRegionManager::AddRegion(void * regionSource) {
	ExitNameRegionSource * source = (ExitNameRegionSource *)regionSource;
	ExitNameRegion * region = (ExitNameRegion *)operator new(sizeof(ExitNameRegion));
	region->volume = source->volume;
	region->name = source->name;
	region->nameX = source->nameX;
	region->nameY = source->nameY;
	region->nameZ = source->nameZ;
	region->next = NULL;
	*this->regionsTail = region;
	region->prevNext = this->regionsTail;
	this->regionsTail = &region->next;
	return region;
}

// Address: 0x0001DCA0
// Status: matching
void CSysExitNameRegionManager::freeExitNameRegion(void * regionToFree) {
	ExitNameRegion * region = (ExitNameRegion *)regionToFree;
	*region->prevNext = region->next;
	if (region->next != NULL) {
		region->next->prevNext = region->prevNext;
	} else {
		this->regionsTail = region->prevNext;
	}
	operator delete(region);
}

// Address: 0x0001DCF0
// Status: matching
// Adds a member; a CPlayer keeps one.
ExitNameMember * CSysExitNameRegionManager::AddMember() {
	ExitNameMember * member = (ExitNameMember *)operator new(sizeof(ExitNameMember));
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x0001DD20
// Status: matching
void CSysExitNameRegionManager::RemoveMember(void * memberToRemove) {
	ExitNameMember * member = (ExitNameMember *)memberToRemove;
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

// Address: 0x0001DD60
// Status: matching
// Gives every member the name of the first region that it is inside.
void CSysExitNameRegionManager::TestMembers() {
	for (ExitNameMember * member = this->members; member != NULL; member = member->next) {
		member->active = FALSE;
		for (ExitNameRegion * region = this->regions; region != NULL; region = region->next) {
			if (IsInVolume((D3DVECTOR *)member, (D3DVECTOR *)region)) {
				member->active = TRUE;
				member->name = region->name;
				member->namePosition = *(D3DVECTOR *)&region->nameX;
				break;
			}
			if (member->active) {
				break;
			}
		}
	}
}

inline CSysExitNameRegionManager::~CSysExitNameRegionManager() {
}

// Address: 0x0018AD20
// Status: matching
// Symbol: _$E1
// Address: 0x0018C960
// Status: matching
// Symbol: _$E2
// Address: 0x001EBAA8
CSysExitNameRegionManager g_ExitNameRegionManager;

// Address: 0x0001DDE0
// Status: matching
// CSysExitNameRegionManager::`scalar_deleting_destructor', generated with the global.

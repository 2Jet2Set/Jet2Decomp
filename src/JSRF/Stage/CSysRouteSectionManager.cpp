/* JSRF Decompilation: JSRF/Stage/CSysRouteSectionManager.cpp
g_routeSectionManager: which players are in the sections of a route, and whether a section is closed.
*/

#include "CSysRouteSectionManager.hpp"

void CSysRouteSectionManager::RemoveMember(void * memberToRemove) {
	SectionMember * member = (SectionMember *)memberToRemove;
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

inline CSysRouteSectionManager::CSysRouteSectionManager() : regions(NULL), regionsTail(&regions), members(NULL), membersTail(&members) {
	for (int i = 0; i < 32; i++) {
		this->memberTeam[i] = -1;
	}
}

// Address: 0x00065CB0
// Status: matching
// Adds a region made of the given sections. The top bit of a source's kind says that the section is inverted.
SectionRegion * CSysRouteSectionManager::AddSectionRegion(SectionSource * sources, UINT count, UINT id, int team) {
	SectionRegion * region = new SectionRegion;
	region->id = id;
	region->team = team;
	region->sections = new RegionSection[count];
	region->count = count;
	for (UINT i = 0; i < count; i++) {
		UINT k;
		region->sections[i].kind = sources[i].kind & 0xFFFF;
		if (sources[i].kind & 0x80000000) {
			region->sections[i].inverted = 1;
		} else {
			region->sections[i].inverted = 0;
		}
		for (k = 0; k < 32; k++) {
			region->sections[i].hit[k] = -1;
		}
		switch (sources[i].kind & 0xFFFF) {
		case eROUTESECTION_KEPTCLEAR:
			region->sections[i].volume = *(SectionVolume *)sources[i].data;
			break;
		case eROUTESECTION_QUADS: {
			D3DVECTOR * p = (D3DVECTOR *)sources[i].data;
			MakeTriangle((float *)&region->sections[i].planes[0], (float *)&p[0], (float *)&p[3], (float *)&p[2]);
			MakeTriangle((float *)&region->sections[i].planes[1], (float *)&p[0], (float *)&p[2], (float *)&p[1]);
			MakeTriangle((float *)&region->sections[i].planes[2], (float *)&p[4], (float *)&p[7], (float *)&p[6]);
			MakeTriangle((float *)&region->sections[i].planes[3], (float *)&p[4], (float *)&p[6], (float *)&p[5]);
			break;
		}
		// the same as case 2: merged they compile differently
		case eROUTESECTION_VOLUME:
			region->sections[i].volume = *(SectionVolume *)sources[i].data;
			break;
		}
	}
	region->next = NULL;
	*this->regionsTail = region;
	region->prevNext = this->regionsTail;
	this->regionsTail = &region->next;
	return region;
}

// Address: 0x00065E50
// Status: matching
void CSysRouteSectionManager::RemoveRegion(void * regionToRemove) {
	SectionRegion * region = (SectionRegion *)regionToRemove;
	*region->prevNext = region->next;
	if (region->next != NULL) {
		region->next->prevNext = region->prevNext;
	} else {
		this->regionsTail = region->prevNext;
	}
	delete[] region->sections;
	delete region;
}

// Address: 0x00065E90
// Status: matching
// Adds a member; a CPlayer keeps one.
SectionMember * CSysRouteSectionManager::AddMember(UINT id, int team) {
	SectionMember * member = (SectionMember *)operator new(sizeof(SectionMember));
	member->id = id;
	member->team = team;
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x00065ED0
// Status: matching
void CSysRouteSectionManager::MoveMember(void * memberToMove, D3DVECTOR * previous, D3DVECTOR * position) {
	SectionMember * member = (SectionMember *)memberToMove;
	member->position = *position;
	MakeSegment((float *)&member->line, (float *)previous, (float *)position);
}

// Address: 0x00065F10
// Status: matching
// Whether the sections of a region are closed: every other member that they concern is in one of kind 0 or 1,
// and none is in one of kind 2. A section concerns the other teams, an inverted one the region's own.
BOOL CSysRouteSectionManager::AreSectionsClosed(SectionRegion * region, int * sectionIndices, UINT count) {
	if (count == 0) {
		return FALSE;
	}
	{
		int touched[32];
		for (UINT k = 0; k < 32; k++) {
			touched[k] = 0;
		}
		BOOL hasOwnTeamSection = FALSE;
		BOOL hasOtherTeamSection = FALSE;
		{
			for (UINT i = 0; i < count; i++) {
				RegionSection * section = &region->sections[sectionIndices[i]];
				if (section->inverted != 0) {
					if (section->kind > 1) {
						if (section->kind == eROUTESECTION_KEPTCLEAR) {
							for (UINT k = 0; k < 32; k++) {
								if (this->memberTeam[k] >= 0 && this->memberTeam[k] == region->team && k != region->id &&
								    section->hit[k] >= 0) {
									return FALSE;
								}
							}
						}
					} else {
						for (UINT k = 0; k < 32; k++) {
							if (touched[k] == 0 && this->memberTeam[k] >= 0 && this->memberTeam[k] == region->team &&
							    k != region->id && section->hit[k] >= 0) {
								touched[k] = 1;
							}
						}
						hasOwnTeamSection = TRUE;
					}
				} else if (section->kind > 1) {
					if (section->kind == eROUTESECTION_KEPTCLEAR) {
						for (UINT k = 0; k < 32; k++) {
							if (this->memberTeam[k] >= 0 && this->memberTeam[k] != region->team && section->hit[k] >= 0) {
								return FALSE;
							}
						}
					}
				} else {
					for (UINT k = 0; k < 32; k++) {
						if (touched[k] == 0 && this->memberTeam[k] >= 0 && this->memberTeam[k] != region->team &&
						    section->hit[k] >= 0) {
							touched[k] = 1;
						}
					}
					hasOtherTeamSection = TRUE;
				}
			}
		}
		for (UINT k = 0; k < 32; k++) {
			BOOL otherTeamTouched = FALSE;
			BOOL otherTeamChecked = FALSE;
			if (hasOtherTeamSection && this->memberTeam[k] >= 0 && this->memberTeam[k] != region->team) {
				if (touched[k] != 0) {
					otherTeamTouched = TRUE;
				}
				otherTeamChecked = TRUE;
			}
			if (hasOwnTeamSection && this->memberTeam[k] >= 0 && this->memberTeam[k] == region->team && k != region->id) {
				if (touched[k] == 0 && !otherTeamTouched) {
					return FALSE;
				}
			} else if (otherTeamChecked && !otherTeamTouched) {
				return FALSE;
			}
		}
	}
	return TRUE;
}

// Address: 0x00066110
// Status: matching
// Finds out which sections every member is in: one of kind 0 it enters and leaves by crossing its planes,
// those of the kinds 1 and 2 are volumes.
void CSysRouteSectionManager::TestMembers() {
	for (UINT k = 0; k < 32; k++) {
		this->memberTeam[k] = -1;
	}
	for (SectionMember * member = this->members; member != NULL; member = member->next) {
		this->memberTeam[member->id] = member->team;
		for (SectionRegion * region = this->regions; region != NULL; region = region->next) {
			if (member->id == region->id) {
				continue;
			}
			for (UINT i = 0; i < region->count; i++) {
				RegionSection * section = &region->sections[i];
				switch (section->kind) {
				case eROUTESECTION_VOLUME:
				case eROUTESECTION_KEPTCLEAR:
					if (IsInVolume(&member->position, section->volume.vectors)) {
						section->hit[member->id] = member->team;
					} else {
						section->hit[member->id] = -1;
					}
					break;
				case eROUTESECTION_QUADS: {
					D3DVECTOR hit;
					if (IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&section->planes[0]) && IsPointBetween((float *)&member->line, (float *)&hit) &&
					    IsInTriangle((float *)&section->planes[0], (float *)&hit)) {
						if (vDot(&member->line.direction, &section->planes[0].normal) < 0.0f) {
							section->hit[member->id] = member->team;
						} else {
							section->hit[member->id] = -1;
						}
					}
					if (IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&section->planes[1]) && IsPointBetween((float *)&member->line, (float *)&hit) &&
					    IsInTriangle((float *)&section->planes[1], (float *)&hit)) {
						if (vDot(&member->line.direction, &section->planes[0].normal) < 0.0f) {
							section->hit[member->id] = member->team;
						} else {
							section->hit[member->id] = -1;
						}
					}
					if (IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&section->planes[2]) && IsPointBetween((float *)&member->line, (float *)&hit) &&
					    IsInTriangle((float *)&section->planes[2], (float *)&hit)) {
						if (vDot(&member->line.direction, &section->planes[2].normal) < 0.0f) {
							section->hit[member->id] = -1;
						} else {
							section->hit[member->id] = member->team;
						}
					}
					if (IntersectLinePlane((float *)&hit, (float *)&member->line, (float *)&section->planes[3]) && IsPointBetween((float *)&member->line, (float *)&hit) &&
					    IsInTriangle((float *)&section->planes[3], (float *)&hit)) {
						if (vDot(&member->line.direction, &section->planes[2].normal) < 0.0f) {
							section->hit[member->id] = -1;
						} else {
							section->hit[member->id] = member->team;
						}
					}
					break;
				}
				}
			}
		}
	}
}

inline CSysRouteSectionManager::~CSysRouteSectionManager() {
}

// Address: 0x0018AE50
// Status: matching
// Symbol: _$E1
// Address: 0x0018CA50
// Status: matching
// Symbol: _$E2
// Address: 0x001FB820
CSysRouteSectionManager g_routeSectionManager;

// Address: 0x000663C0
// Status: matching
// CSysRouteSectionManager::`scalar_deleting_destructor', generated with the vtable.

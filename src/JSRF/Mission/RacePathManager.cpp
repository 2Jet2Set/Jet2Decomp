/* JSRF Decompilation: JSRF/Mission/RacePathManager.cpp
CSysRacePathManager: the sections of a race's path, and the members whose section and lap it counts.
*/

#include <string.h>
#include "RacePathManager.hpp"
#include "../../MUSASHI/MMatrix.hpp"

extern UINT g_objectCount;

// Address: 0x00066BB0
// Status: matching
// Builds a race path from the mission data and appends it to the list.
RacePath * CSysRacePathManager::AddRacePath(RacePathSource * source, int lapCounting) {
	RacePath * path = (RacePath *)operator new(sizeof(RacePath));
	path->sections = (RaceSection *)operator new(source->count * sizeof(RaceSection));
	for (UINT i = 0; i < source->count; i++) {
		RaceSectionSource * src = &source->sections[i];
		MakeTriangle((float *)&path->sections[i].a, (float *)&src->p0, (float *)&src->p3, (float *)&src->p2);
		MakeTriangle((float *)&path->sections[i].b, (float *)&src->p0, (float *)&src->p2, (float *)&src->p1);
		path->sections[i].position = src->position;
	}
	path->sectionCount = source->count;
	path->lapCounting = lapCounting;
	path->next = NULL;
	if (lapCounting != 0) {
		// walks to the end of the list for nothing
		for (RacePath * p = this->paths; p != NULL; p = p->next) {
		}
	}
	*this->pathsTail = path;
	path->prevNext = this->pathsTail;
	this->pathsTail = &path->next;
	return path;
}

// Address: 0x00066CB0
// Status: matching
void CSysRacePathManager::freeRacePath(RacePath * racePath) {
	operator delete(racePath->sections);
	*racePath->prevNext = racePath->next;
	if (racePath->next != NULL) {
		racePath->next->prevNext = racePath->prevNext;
	} else {
		this->pathsTail = racePath->prevNext;
	}
	operator delete(racePath);
}

// Address: 0x00066D00
// Status: matching
CSysRacePathManagerMember * CSysRacePathManager::addMember(int countLaps) {
	CSysRacePathManagerMember * member = (CSysRacePathManagerMember *)operator new(sizeof(CSysRacePathManagerMember));
	member->countLaps = countLaps;
	member->section = 0;
	member->distance = 0;
	member->lap = 0;
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x00066D40
// Status: matching
void CSysRacePathManager::RemoveMember(CSysRacePathManagerMember * member) {
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

// Address: 0x00066D80
// Status: matching
// For each member: finds the first section whose plane its line crosses. A member that counts laps
// also moves its section forwards or backwards while its line crosses the current or the previous one,
// and keeps the distance to it.
void CSysRacePathManager::UpdateMembers() {
	for (CSysRacePathManagerMember * m = this->members; m != NULL; m = m->next) {
		m->crossed = FALSE;
		RacePath * path;
		for (path = this->paths; path != NULL; path = path->next) {
			for (UINT i = 0; i < path->sectionCount; i++) {
				D3DVECTOR hit;
				RaceSection * section = &path->sections[i];
				if (IntersectLinePlane((float *)&hit, (float *)&m->line, (float *)&section->a) && IsPointBetween((float *)&m->line, (float *)&hit) &&
				    IsInTriangle((float *)&section->a, (float *)&hit)) {
					m->crossed = TRUE;
					m->normal.x = section->a.normal.x;
					m->normal.y = section->a.normal.y;
					m->normal.z = section->a.normal.z;
					break;
				}
				if (IntersectLinePlane((float *)&hit, (float *)&m->line, (float *)&section->b) && IsPointBetween((float *)&m->line, (float *)&hit) &&
				    IsInTriangle((float *)&section->b, (float *)&hit)) {
					m->crossed = TRUE;
					m->normal.x = section->b.normal.x;
					m->normal.y = section->b.normal.y;
					m->normal.z = section->b.normal.z;
					break;
				}
			}
			if (m->crossed) {
				break;
			}
		}
		if (m->countLaps != 0) {
			for (path = this->paths; path != NULL; path = path->next) {
				if (path->lapCounting == 0) {
					continue;
				}
				BOOL moved = FALSE;
				BOOL forward = FALSE;
				for (;;) {
					UINT j;
					for (j = 0; j < 2; j++) {
						if (moved) {
							if (j == 0) {
								if (!forward) {
									continue;
								}
							} else if (forward) {
								continue;
							}
						}
						int index = m->section - j * 2;
						if (index < 0) {
							index = path->sectionCount - 1;
						}
						D3DVECTOR hit;
						RaceSection * section = &path->sections[index];
						if (IntersectLinePlane((float *)&hit, (float *)&m->line, (float *)&section->a) && IsPointBetween((float *)&m->line, (float *)&hit) &&
						    IsInTriangle((float *)&section->a, (float *)&hit)) {
							break;
						}
						if (IntersectLinePlane((float *)&hit, (float *)&m->line, (float *)&section->b) && IsPointBetween((float *)&m->line, (float *)&hit) &&
						    IsInTriangle((float *)&section->b, (float *)&hit)) {
							break;
						}
					}
					switch (j) {
					case 1:
						if (--m->section < 0) {
							m->section = path->sectionCount - 1;
							m->lap--;
						}
						moved = TRUE;
						forward = FALSE;
						continue;
					case 0:
						if (++m->section >= (int)path->sectionCount) {
							m->section = 0;
							m->lap++;
						}
						moved = TRUE;
						forward = TRUE;
						continue;
					}
					m->distance = DistanceToPlane(NULL, (float *)&m->line.end, (float *)&path->sections[m->section].a);
					break;
				}
			}
		}
	}
}

// Address: 0x00066FF0
// Status: matching
int CSysRacePathManager::getLapLength() {
	for (RacePath * path = this->paths; path != NULL; path = path->next) {
		if (path->lapCounting != 0) {
			return path->sectionCount;
		}
	}
	return -1;
}

// Address: 0x0018AEA0
// Status: matching
// Symbol: _$E1
// Address: 0x0018CA80
// Status: matching
// Symbol: _$E2
// Address: 0x001FB8E8
CSysRacePathManager g_RacePathManager;

// Address: 0x00067010
// Status: matching
// CSysRacePathManager::`scalar_deleting_destructor', made from the empty destructor.
inline CSysRacePathManager::~CSysRacePathManager() {
}

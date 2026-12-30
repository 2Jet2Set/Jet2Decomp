/* JSRF Decompilation: JSRF/Actor/CSysTeleporterManager.cpp
CSysTeleporterManager, which finds the members that cross a teleporter of the stage.
*/

#include "../Event/EventPlayerTypes.hpp"
#include "../../MUSASHI/CollisionPlane.hpp"
#include "../Event/CEventCamera.hpp"

#include "PortalMember.hpp"
#include "CSysTeleporterManager.hpp"

// Address: 0x0001DE00
// Status: matching
// The gate is two triangles; from start to end goes the run behind it.
Teleporter * CSysTeleporterManager::AddTeleporter(TeleporterSource * source) {
	Teleporter * teleporter = new Teleporter;
	MakeTriangle(&teleporter->a, &source->corners[0], &source->corners[3], &source->corners[2]);
	MakeTriangle(&teleporter->b, &source->corners[0], &source->corners[2], &source->corners[1]);
	teleporter->start = source->start;
	teleporter->end = source->end;
	teleporter->cameraPosition = source->cameraPosition;
	teleporter->next = NULL;
	*this->teleportersTail = teleporter;
	teleporter->prevNext = this->teleportersTail;
	this->teleportersTail = &teleporter->next;
	return teleporter;
}

// Address: 0x0001DEA0
// Status: matching
void CSysTeleporterManager::freeTeleporter(Teleporter * teleporter) {
	*teleporter->prevNext = teleporter->next;
	if (teleporter->next != NULL) {
		teleporter->next->prevNext = teleporter->prevNext;
	} else {
		this->teleportersTail = teleporter->prevNext;
	}
	delete teleporter;
}

// Address: 0x0001E0D0
// Status: matching
// CPlayer keeps the member.
TeleporterMember * CSysTeleporterManager::AddMember() {
	TeleporterMember * member = new TeleporterMember;
	D3DVECTOR zero = { 0.0f, 0.0f, 0.0f };
	MakeSegment(&member->line, &zero, &zero);
	member->crossed = FALSE;
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x0001DEF0
// Status: matching
// Symbol: ?RemoveMember@CSysTeleporterManager@@QAEXPAUTeleporterMember@@@Z
void CSysTeleporterManager::RemoveMember(TeleporterMember * member) {
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	delete member;
}

// Address: 0x0001DF30
// Status: matching
// A member whose line crosses a gate from the front gets the run behind it.
void CSysTeleporterManager::TestMembers() {
	for (TeleporterMember * member = this->members; member != NULL; member = member->next) {
		for (Teleporter * teleporter = this->teleporters; teleporter != NULL; teleporter = teleporter->next) {
			D3DVECTOR hit;
			if (vDot(&member->line.direction, &teleporter->a.normal) < 0.0f && IntersectLinePlane(&hit, &member->line, &teleporter->a) &&
			    IsPointBetween(&member->line, &hit) && IsInTriangle(&teleporter->a, &hit)) {
				member->crossed = TRUE;
				member->start = teleporter->start;
				member->end = teleporter->end;
				member->cameraPosition = teleporter->cameraPosition;
				break;
			}
			if (vDot(&member->line.direction, &teleporter->b.normal) < 0.0f && IntersectLinePlane(&hit, &member->line, &teleporter->b) &&
			    IsPointBetween(&member->line, &hit) && IsInTriangle(&teleporter->b, &hit)) {
				member->crossed = TRUE;
				member->start = teleporter->start;
				member->end = teleporter->end;
				member->cameraPosition = teleporter->cameraPosition;
				break;
			}
		}
	}
}

// Address: 0x0018AD30
// Status: matching
// Symbol: _$E1
// Address: 0x0018C970
// Status: matching
// Symbol: _$E2
// Address: 0x001EBABC
CSysTeleporterManager g_TeleporterManager;

inline CSysTeleporterManager::~CSysTeleporterManager() {}

inline TeleporterMember::TeleporterMember() {}

// Address: 0x0001E0B0
// Status: matching
// CSysTeleporterManager::`scalar_deleting_destructor'. It waits for the
// destructor and comes out ahead of AddMember, which waits for the member's
// constructor.


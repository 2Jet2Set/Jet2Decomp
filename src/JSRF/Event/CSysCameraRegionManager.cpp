/* JSRF Decompilation: JSRF/Event/CSysCameraRegionManager.cpp
CSysCameraRegionManager, the regions in which the camera of a player is placed by the mission.
*/

#include "CSysCameraRegionManager.hpp"

inline CSysCameraRegionManager::CSysCameraRegionManager() : regions(NULL), regionsTail(&regions), members(NULL), membersTail(&members) {
}

inline CSysCameraRegionManager::~CSysCameraRegionManager() {
}

// Address: 0x00039920
// Status: matching
CameraRegion * CSysCameraRegionManager::AddCameraRegion(CameraRegionSource * source) {
	CameraRegion * region = (CameraRegion *)operator new(sizeof(CameraRegion));
	region->volume = source->volume;
	region->mode = source->mode;
	region->cameraPosition.x = source->cameraPosition.x;
	region->cameraPosition.y = source->cameraPosition.y;
	region->cameraPosition.z = source->cameraPosition.z;
	region->plane = source->plane;
	region->duration = source->duration;
	region->next = NULL;
	*this->regionsTail = region;
	region->prevNext = this->regionsTail;
	this->regionsTail = &region->next;
	return region;
}

// Address: 0x000399C0
// Status: matching
void CSysCameraRegionManager::freeCameraRegion(void * regionToFree) {
	CameraRegion * region = (CameraRegion *)regionToFree;
	*region->prevNext = region->next;
	if (region->next != NULL) {
		region->next->prevNext = region->prevNext;
	} else {
		this->regionsTail = region->prevNext;
	}
	operator delete(region);
}

// Address: 0x00039A10
// Status: matching
CameraRegionMember * CSysCameraRegionManager::AddMember() {
	CameraRegionMember * member = (CameraRegionMember *)operator new(sizeof(CameraRegionMember));
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x00039A40
// Status: matching
// Symbol: ?RemoveCameraMember@CSysCameraRegionManager@@QAEXPAX@Z
void CSysCameraRegionManager::RemoveCameraMember(void * memberToRemove) {
	CameraRegionMember * member = (CameraRegionMember *)memberToRemove;
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

void CSysCameraRegionManager::SetMemberPosition(void * member, D3DVECTOR * position) {
	((CameraRegionMember *)member)->position = *position;
}

// Address: 0x00039A80
// Status: matching
// Gives every member the camera values of the first region it is in.
void CSysCameraRegionManager::calledDuringExec() {
	for (CameraRegionMember * member = this->members; member != NULL; member = member->next) {
		member->active = FALSE;
		for (CameraRegion * region = this->regions; region != NULL; region = region->next) {
			if (IsInVolume(&member->position, region->volume.vectors)) {
				member->active = TRUE;
				member->mode = region->mode;
				member->cameraPosition = region->cameraPosition;
				member->plane = region->plane;
				member->duration = region->duration;
				break;
			}
			if (member->active) {
				break;
			}
		}
	}
}

// Address: 0x0018AD50
// Status: matching
// Symbol: _$E1
// Address: 0x0018C990
// Status: matching
// Symbol: _$E2
// Address: 0x001EFC74
CSysCameraRegionManager g_CameraRegionManager;

// Address: 0x00039B30
// Status: matching
// CSysCameraRegionManager::`scalar_deleting_destructor', generated with the vtable.

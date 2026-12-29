/* JSRF Decompilation: JSRF/Stage/CSysChallengeRegionManager.cpp
g_ChallengeRegionManager: the challenges of the mission, their steps and the players that try them.
*/

#include "CSysChallengeRegionManager.hpp"

// Address: 0x00015110
// Status: matching
// CSysChallengeRegionManager::`scalar_deleting_destructor', generated with the global.

// Address: 0x00015130
// Status: matching
// Takes every member through the steps of every region. A step asks the member to be inside its volumes in a
// state and to gather an amount or stay a while, or only to be in the state; the fail volumes make it fail
// the region. The progress of a member is made at the first test and stays until the region is freed.
void CSysChallengeRegionManager::TestMembers() {
	for (ChallengeMember * member = this->members; member != NULL; member = member->next) {
		for (ChallengeRegion * region = this->regions; region != NULL; region = region->next) {
			if (region->progress[member->controllerIndex] == NULL) {
				region->progress[member->controllerIndex] = (ChallengeProgress *)operator new(sizeof(ChallengeProgress));
				region->progress[member->controllerIndex]->done = FALSE;
				region->progress[member->controllerIndex]->failed = FALSE;
				region->progress[member->controllerIndex]->step = 0;
				region->progress[member->controllerIndex]->time = 0.0f;
				region->progress[member->controllerIndex]->amount = 0.0f;
			}
			ChallengeProgress * progress = region->progress[member->controllerIndex];
			if (progress != NULL && progress->failed == 0 && progress->done == 0) {
				ChallengeStep * step = &region->data->steps[progress->step];
				switch (step->kind) {
				case eCHALLENGESTEP_GRINDDISTANCE:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_GRIND) {
							progress->amount = member->amount + progress->amount;
							if (progress->amount >= step->amount) {
								progress->step++;
								progress->amount = 0.0f;
								progress->time = 0.0f;
							}
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_GRINDSECONDS:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_GRIND) {
							progress->time = progress->time + (1.0f / 60.0f);
							if (progress->time >= step->seconds) {
								progress->step++;
								progress->amount = 0.0f;
								progress->time = 0.0f;
							}
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_WALLRIDEDISTANCE:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_WALLRIDE) {
							progress->amount = member->amount + progress->amount;
							if (progress->amount >= step->amount) {
								progress->step++;
								progress->amount = 0.0f;
								progress->time = 0.0f;
							}
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_WALLRIDESECONDS:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_WALLRIDE) {
							progress->time = progress->time + (1.0f / 60.0f);
							if (progress->time >= step->seconds) {
								progress->step++;
								progress->amount = 0.0f;
								progress->time = 0.0f;
							}
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_AIRTRICK:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_AIRTRICK) {
							progress->step++;
							progress->amount = 0.0f;
							progress->time = 0.0f;
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_TAG:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_TAG) {
							progress->step++;
							progress->amount = 0.0f;
							progress->time = 0.0f;
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_UNUSED6:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_UNUSED5) {
							progress->step++;
							progress->amount = 0.0f;
							progress->time = 0.0f;
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_JUMP:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_JUMP) {
							progress->step++;
							progress->amount = 0.0f;
							progress->time = 0.0f;
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_LANDING:
					if (this->IsInsideVolumes(&member->position, step->volumes, step->volumeCount)) {
						if (member->state == eCHALLENGESTATE_LANDING) {
							progress->step++;
							progress->amount = 0.0f;
							progress->time = 0.0f;
						}
					} else if (this->IsInsideVolumes(&member->position, step->failVolumes, step->failCount)) {
						progress->failed = TRUE;
						progress->step = 0;
						progress->amount = 0.0f;
						progress->time = 0.0f;
					}
					break;
				case eCHALLENGESTEP_DONE:
					progress->done = TRUE;
				}
			}
		}
	}
}

// Address: 0x0018ACF0
// Status: matching
// Symbol: _$E1
// Address: 0x0018C940
// Status: matching
// Symbol: _$E2
// Address: 0x0001EB994
CSysChallengeRegionManager g_ChallengeRegionManager;

// Address: 0x00014ED0
// Status: matching
ChallengeRegion * CSysChallengeRegionManager::AddRegion(ChallengeSteps * data) {
	ChallengeRegion * region = (ChallengeRegion *)operator new(sizeof(ChallengeRegion));
	region->data = data;
	for (UINT i = 0; i < 32; i++) {
		region->progress[i] = NULL;
	}
	region->next = NULL;
	*this->regionsTail = region;
	region->prevNext = this->regionsTail;
	this->regionsTail = &region->next;
	return region;
}

// Address: 0x00014F20
// Status: matching
// Frees the region with the progress of its members.
void CSysChallengeRegionManager::freeChallengeRegion(ChallengeRegion * region) {
	*region->prevNext = region->next;
	if (region->next != NULL) {
		region->next->prevNext = region->prevNext;
	} else {
		this->regionsTail = region->prevNext;
	}
	for (UINT i = 0; i < 32; i++) {
		if (region->progress[i] != NULL) {
			operator delete(region->progress[i]);
		}
	}
	operator delete(region);
}

// Address: 0x00014F90
// Status: matching
// Adds a member; a CPlayer keeps one.
ChallengeMember * CSysChallengeRegionManager::AddMember(UINT controllerIndex) {
	ChallengeMember * member = (ChallengeMember *)operator new(sizeof(ChallengeMember));
	member->controllerIndex = controllerIndex;
	member->position.x = 0.0f;
	member->position.y = 0.0f;
	member->position.z = 0.0f;
	member->state = eCHALLENGESTATE_NONE;
	member->amount = 0.0f;
	member->next = NULL;
	*this->membersTail = member;
	member->prevNext = this->membersTail;
	this->membersTail = &member->next;
	return member;
}

// Address: 0x00014FD0
// Status: matching
void CSysChallengeRegionManager::RemoveMember(ChallengeMember * member) {
	*member->prevNext = member->next;
	if (member->next != NULL) {
		member->next->prevNext = member->prevNext;
	} else {
		this->membersTail = member->prevNext;
	}
	operator delete(member);
}

// Address: 0x00015010
// Status: matching
// Where the member is, what it is doing and how much it has gathered.
void CSysChallengeRegionManager::SetMemberState(ChallengeMember * member, D3DVECTOR * position, int state, float amount) {
	member->position = *position;
	member->state = state;
	member->amount = amount;
}

// Address: 0x00015040
// Status: matching
// Whether the point is inside one of the volumes
BOOL CSysChallengeRegionManager::IsInsideVolumes(D3DVECTOR * point, AreaVolume * volumes, UINT count) {
	for (UINT i = 0; i < count; i++) {
		if (IsInVolume(point, volumes[i].vectors)) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00015090
// Status: matching
// Whether the member has finished the region; 0 if it has no progress yet.
UINT CSysChallengeRegionManager::IsRegionDone(ChallengeRegion * region, UINT controllerIndex) {
	ChallengeProgress * progress = region->progress[controllerIndex];
	if (progress != NULL) {
		return progress->done;
	}
	return 0;
}

// Address: 0x000150B0
// Status: matching
void CSysChallengeRegionManager::ClearRegionDone(ChallengeRegion * region, UINT controllerIndex) {
	ChallengeProgress * progress = region->progress[controllerIndex];
	if (progress != NULL) {
		progress->done = FALSE;
	}
}

// Address: 0x000150D0
// Status: matching
UINT CSysChallengeRegionManager::IsRegionFailed(ChallengeRegion * region, UINT controllerIndex) {
	ChallengeProgress * progress = region->progress[controllerIndex];
	if (progress != NULL) {
		return progress->failed;
	}
	return 0;
}

// Address: 0x000150F0
// Status: matching
void CSysChallengeRegionManager::ClearRegionFailed(ChallengeRegion * region, UINT controllerIndex) {
	ChallengeProgress * progress = region->progress[controllerIndex];
	if (progress != NULL) {
		progress->failed = FALSE;
	}
}

inline CSysChallengeRegionManager::~CSysChallengeRegionManager() {
}

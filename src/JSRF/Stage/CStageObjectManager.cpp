/* JSRF Decompilation: JSRF/Stage/CStageObjectManager.cpp
CStageObjectManager, which makes the stage objects of a mission and keeps its groups of cars, and
CStageSpawnGroup, the action that makes a list of them.
*/

#include "CStageObjectManager.hpp"
#include "CMotionStageObject.hpp" // CMotionStageObject
#include "CStageHitObject.hpp" // CStageHitObject
#include "CAnimatedStageObject.hpp" // CAnimatedStageObject
#include "CStageChildObject.hpp" // CStageChildObject
#include "../Actor/CSwingDoors.hpp" // CSwingDoors
#include "CStageParentObject.hpp" // CStageParentObject
#include "CClothStageObject.hpp" // CClothStageObject

// Address: 0x000BB1A0
// Status: matching
// Without skipCreatedCall it calls an empty function.
CStageObjectManager::CStageObjectManager(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, BOOL skipCreatedCall)
	: CActBase(lpParent, ActID, Flags) {
	this->ClearCarGroups();
	this->unused_0x94 = 0;
	this->drawInEvents = 1;
	g_stageObjectRng.seed(0x416C);
	if (skipCreatedCall == 0) {
		StageObjectManagerCreated(this);
	}
	this->spawnCount = 0;
	this->unused_0xA8 = 0;
	this->unused_0xAC = 0;
}

inline void CStageObjectManager::ClearCarGroups() {
	for (int i = 0; i < 20; i++) {
		this->carGroups[i] = (eACTID)0;
	}
}

// Address: 0x000BAC20
// Status: matching
CStageObjectManager::~CStageObjectManager() {
}

// Address: 0x000BB250
// Status: matching
// CStageObjectManager::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000BAC30
// Status: matching
// Makes the stage object of a spawn record. Only the stage is handed on.
eACTID CStageObjectManager::SpawnFromRecord(StageObjectSpawn * record, UINT stageID, UINT unused, int unused2) {
	this->spawnCount++;
	return SpawnStageObject(this, record, stageID, -1, -1);
}

// Address: 0x000BAC60
// Status: matching
// Makes a CCarGroup (a set of cars on a track) in the first free slot and returns its id, 0 without a slot.
int CStageObjectManager::AddCarSet(UINT id, int makeCars) {
	int result = 0;
	for (int slot = 0; slot < 20; slot++) {
		if (this->carGroups[slot] == 0) {
			result = g_lpActMan->GetFreeActionID(eACTID_STAGEOBJECTSET_MIN, eACTID_STAGEOBJECTSET_MAX);
			this->carGroups[slot] = (eACTID)result;
			CarGroupSpec spec;
			spec.position.x = 0.0f;
			spec.position.y = 0.0f;
			spec.position.z = 0.0f;
			spec.angles[0] = 0;
			spec.angles[1] = 0;
			spec.angles[2] = 0;
			spec.scale[0] = 1.0f;
			spec.scale[1] = 1.0f;
			spec.scale[2] = 1.0f;
			spec.id = id;
			new CCarGroup(this, (eACTID)result, eACTFLAG_OPAQUE1, &spec, makeCars);
			break;
		}
	}
	return result;
}

// Address: 0x000BAD50
// Status: matching
void CStageObjectManager::ForgetAction(eACTID ActID) {
	for (int i = 0; i < 20; i++) {
		if (this->carGroups[i] == ActID) {
			this->carGroups[i] = (eACTID)0;
			return;
		}
	}
}

// Address: 0x000BAD80
// Status: matching
// Deletes the cars of a CCarGroup, unless it has no track.
void CStageObjectManager::DeleteCarGroupCars(eACTID ActID) {
	CCarGroup * owner = (CCarGroup *)g_lpActMan->GetAction(ActID);
	if (owner != NULL && !(owner->flags & CCarGroup::FLAG_NO_TRACK)) {
		owner->DeleteAllCars();
	}
}

// Address: 0x000BADB0
// Status: matching
// Makes a car for a CCarGroup and returns what AddCar does; 0 without the group or its track.
int CStageObjectManager::AddCarToGroup(eACTID ActID, UINT flags, UINT id, float startDistance, float speed) {
	int result = 0;
	CCarGroup * owner = (CCarGroup *)g_lpActMan->GetAction(ActID);
	if (owner != NULL && !(owner->flags & CCarGroup::FLAG_NO_TRACK)) {
		result = owner->AddCar(flags, id, startDistance, speed);
	}
	return result;
}

// Address: 0x000BB270
// Status: matching
// Sorts the spawn records by kind and makes the objects of each kind.
CStageSpawnGroup::CStageSpawnGroup(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectSpawn * spawns, UINT count)
	: CActBase(lpParent, ActID, Flags) {
	StageObjectPlacement * buckets[24];
	UINT counts[24];
	UINT i;
	for (i = 0; i < 24; i++) {
		counts[i] = 0;
	}
	for (i = 0; i < count; i++) {
		counts[spawns[i].kind]++;
	}
	for (i = 0; i < 24; i++) {
		if (counts[i] > 0) {
			buckets[i] = (StageObjectPlacement *)operator new(counts[i] * sizeof(StageObjectPlacement));
		} else {
			buckets[i] = NULL;
		}
	}
	for (i = 0; i < 24; i++) {
		counts[i] = 0;
	}
	for (i = 0; i < count; i++) {
		buckets[spawns[i].kind][counts[spawns[i].kind]] = spawns[i].placement;
		counts[spawns[i].kind]++;
	}
	for (i = 0; i < 24; i++) {
		if (buckets[i] != NULL) {
			switch (i) {
			case 3:
			case 6:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
			case 16:
			case 17:
			case 18:
			case 19:
			case 20:
				this->MakeObjectsOfKind(i, buckets[i], counts[i]);
				break;
			default:
				this->children[i] = MakeStageObjects(this, i, buckets[i], counts[i]);
			}
			operator delete(buckets[i]);
			buckets[i] = NULL;
		}
	}
}

// Address: 0x000BAE00
// Status: matching
CStageSpawnGroup::~CStageSpawnGroup() {
}

// Address: 0x000BB420
// Status: matching
// CStageSpawnGroup::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000BAE10
// Status: matching
// Makes one action, effect or sound for each placement. The kinds that take a whole list
// are made by MakeStageObjects.
void CStageSpawnGroup::MakeObjectsOfKind(UINT kind, StageObjectPlacement * placements, UINT count) {
	eACTID id;
	for (UINT i = 0; i < count; i++) {
		id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_STAGEOBJECT_MIN, eACTID_STAGEOBJECT_MAX);
		// in this order: sorted by number, the cases compile differently
		switch (kind) {
		case 0xD:
			new CMotionStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 6:
			new CStageHitObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 8:
			new CStageHitEffect(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0xE:
			new CKnockableObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 9:
			new CAnimatedStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0x17:
			new CStageChildObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 10:
			new CStageCarObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i], 0, -1, -1);
			break;
		case 0xB:
			new CSwingDoors(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0xC:
			new CStageParentObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0x11:
			new CClothStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0xF:
			MakeEffect(placements[i].id, (D3DVECTOR *)&placements[i], placements[i].angles);
			break;
		case 0x10:
			MakeUnusedObject(placements[i].id, (D3DVECTOR *)&placements[i]);
			break;
		case 0x12:
			new CWaterStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case 0x13:
			AddSoundSource(placements[i].id, (D3DVECTOR *)&placements[i], placements[i].scale[0], placements[i].scale[1]);
			break;
		case 0x14:
			QueueStageSound(placements[i].id, (D3DVECTOR *)&placements[i]);
			break;
		}
	}
}

// Address: 0x000BB440
// Status: matching
// Makes the action that creates the objects of a list of spawn records, and returns its id.
eACTID CStageObjectManager::MakeSpawnAction(StageObjectSpawn * spawns, UINT count) {
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_STAGEOBJECT_MIN, eACTID_STAGEOBJECT_MAX);
	new CStageSpawnGroup(this, id, eACTFLAG_NONE, spawns, count);
	return id;
}

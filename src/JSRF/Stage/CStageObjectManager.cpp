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
	StageObjectPlacement * buckets[eSTAGEOBJECT_NUM];
	UINT counts[eSTAGEOBJECT_NUM];
	UINT i;
	for (i = 0; i < eSTAGEOBJECT_NUM; i++) {
		counts[i] = 0;
	}
	for (i = 0; i < count; i++) {
		counts[spawns[i].kind]++;
	}
	for (i = 0; i < eSTAGEOBJECT_NUM; i++) {
		if (counts[i] > 0) {
			buckets[i] = (StageObjectPlacement *)operator new(counts[i] * sizeof(StageObjectPlacement));
		} else {
			buckets[i] = NULL;
		}
	}
	for (i = 0; i < eSTAGEOBJECT_NUM; i++) {
		counts[i] = 0;
	}
	for (i = 0; i < count; i++) {
		buckets[spawns[i].kind][counts[spawns[i].kind]] = spawns[i].placement;
		counts[spawns[i].kind]++;
	}
	for (i = 0; i < eSTAGEOBJECT_NUM; i++) {
		if (buckets[i] != NULL) {
			switch (i) {
			case eSTAGEOBJECT_UNUSED3:
			case eSTAGEOBJECT_HIT:
			case eSTAGEOBJECT_HITEFFECT:
			case eSTAGEOBJECT_ANIMATED:
			case eSTAGEOBJECT_CAR:
			case eSTAGEOBJECT_SWINGDOORS:
			case eSTAGEOBJECT_PARENT:
			case eSTAGEOBJECT_MOTION:
			case eSTAGEOBJECT_KNOCKABLE:
			case eSTAGEOBJECT_EFFECT:
			case eSTAGEOBJECT_UNUSED16:
			case eSTAGEOBJECT_CLOTH:
			case eSTAGEOBJECT_WATER:
			case eSTAGEOBJECT_SOUNDSOURCE:
			case eSTAGEOBJECT_SOUND:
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
		case eSTAGEOBJECT_MOTION:
			new CMotionStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_HIT:
			new CStageHitObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_HITEFFECT:
			new CStageHitEffect(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_KNOCKABLE:
			new CKnockableObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_ANIMATED:
			new CAnimatedStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_CHILD:
			new CStageChildObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_CAR:
			new CStageCarObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i], 0, -1, -1);
			break;
		case eSTAGEOBJECT_SWINGDOORS:
			new CSwingDoors(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_PARENT:
			new CStageParentObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_CLOTH:
			new CClothStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED1 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_EFFECT:
			MakeEffect(placements[i].id, (D3DVECTOR *)&placements[i], placements[i].angles);
			break;
		case eSTAGEOBJECT_UNUSED16:
			MakeUnusedObject(placements[i].id, (D3DVECTOR *)&placements[i]);
			break;
		case eSTAGEOBJECT_WATER:
			new CWaterStageObject(this, id, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), &placements[i]);
			break;
		case eSTAGEOBJECT_SOUNDSOURCE:
			AddSoundSource(placements[i].id, (D3DVECTOR *)&placements[i], placements[i].scale[0], placements[i].scale[1]);
			break;
		case eSTAGEOBJECT_SOUND:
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

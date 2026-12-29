/* JSRF Decompilation: JSRF/Mission/MissionObjectManager.hpp
CMissionObjectManager (vtable 0x001CDC18), which owns the singletons of the mission objects, makes an object
from a record and answers questions about an object by its action id.
*/

#ifndef MISSIONOBJECTMANAGER_HPP
#define MISSIONOBJECTMANAGER_HPP

#include "../Stage/GraphSearch.hpp" // GraphSearch
#include "../Player/CPeopleShared.hpp" // CPeopleShared
#include "../Actor/CPeopleList.hpp" // CPeopleList
#include "MissionPlayerState.hpp" // MissionPlayerState
#include "CMissionGeometry.hpp" // CMissionGeometry
#include "../Actor/CMissionObject.hpp" // CMissionObject, CMissionMember
#include "../Player/PlayerHelpers.hpp" // vDiff
#include "../../MUSASHI/MMatrix.hpp"

// The part of a record's data that SetupRoute and its siblings read
struct MissionRecordData {
	D3DVECTOR position;   // 0x00
	union {
		D3DVECTOR target;        // 0x0C
		Angles    targetAngles;  // the heading, for the kinds that start with one
	};
	UINT      nodeCount;   // 0x18
};

// A record that SpawnMissionObject turns into a mission object
struct MissionRecord {
	UINT                    kind;      // 0x00
	int                     regionKind;
	MissionRegion *         region;
	int                     count;
	MissionRecordData * data;      // 0x10
};

typedef void (__cdecl * MissionSpawnFunc)(CMissionObject * object, MissionRecord * record);

// The kinds of mission objects: an enemy by the id of its file (eENEMY), and behind those the ones that a record places
enum eMISSIONOBJECTKIND {
	eMISSIONOBJECTKIND_PLACEDZAKO = 0x18,
	eMISSIONOBJECTKIND_PLACEDKIGURUMI,
	eMISSIONOBJECTKIND_PLACEDBARRICADE,
	eMISSIONOBJECTKIND_PLACEDROBO,
	eMISSIONOBJECTKIND_KEIKAN2,
	eMISSIONOBJECTKIND_NUM
};

// Functions called when an object of the kind is made, indexed by kind (0 for none)
extern MissionSpawnFunc g_missionSpawnFuncs[eMISSIONOBJECTKIND_NUM];

// The singletons the action makes
extern GraphSearch *  g_graphSearch;
extern MissionPlayerState *  g_missionPlayer;
extern CMissionGeometry *  g_missionGeometry;
extern CPeopleShared *  g_peopleShared;

struct CMissionObjectManager : CActBase {
	int defeatedCount;  // 0x44, the objects taken out of the mission so far (AddDefeated)
	int totalCount;  // 0x48, the sum of the counts of the objects made
	int unused_0x4C;

	CMissionObjectManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMissionObjectManager();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0FreezeCam();
	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void InitSingletons();
	void GetCounts(int * outDefeated, int * outTotal);
	void AddDefeated(int amount);
	BOOL IsBeaten(eACTID ActID);       // these four and the ones from SetGraph to SendAway do not use this
	BOOL IsDefeated(eACTID ActID);
	BOOL IsPainted(eACTID ActID);
	BOOL IsPaintedOrGone(eACTID ActID);
	void SetGraph(BoxGraph * graph);
	void ForcePlayerInRegion(eACTID ActID);
	void SendAway(eACTID ActID);
	int  CreatePeopleList(CActBase * lpParent, PeoplePathRecord * table);
	void SetupRoute(CMissionObject * object, MissionRecord * record);
	void SetupStill(CMissionObject * object, MissionRecord * record);
	void SetupRouteHeading(CMissionObject * object, MissionRecord * record);
	void SetupFacing(CMissionObject * object, MissionRecord * record);
	void SetCountFromRecord(CMissionObject * object, MissionRecord * record);
	void SetEmpty(CMissionObject * object, MissionRecord * record);
	void FreeSingletons();
	int  SpawnMissionObject(CActBase * lpParent, MissionRecord * record, BOOL taggable);
};

#endif

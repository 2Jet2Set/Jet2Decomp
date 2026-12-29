/* JSRF Decompilation: JSRF/Stage/CSysTagManager.hpp
CSysTagManager, the class of g_lpTagManager, and the actions of the tags: a TagList for each list of the
mission and a Tag for each tag in it.
*/

#ifndef CSYSTAGMANAGER_HPP
#define CSYSTAGMANAGER_HPP

#include "../Event/Action.hpp"

// A point that CSysTagManager::RunQueries looks up; queued with AddTagQuery
struct TagQuery {
	D3DVECTOR      position; // 0x00
	DWORD          tagID;    // 0x0C, the tag that the point is at
	DWORD          atGraffitiStop; // 0x10, in a graffiti stop that is finished
	DWORD          ownerActID; // its own tag is left out
	TagQuery * next;     // 0x18
};

#include "../Files/SaveData.hpp"
#include "../Files/MissionDatFile.hpp"
#include "../Player/CPlayer.hpp" // CModel
#include <xtl.h>
#include "CSysBoxRegionManager.hpp"
#include "CSysChallengeRegionManager.hpp"
#include "CSysRouteSectionManager.hpp"
#include "../Effect/CEffectManager.hpp"
#include "../Core/CBatchBuffer.hpp"

// RacePathManager.hpp has them too
BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
extern BOOL g_lighting;

// The volume of a tag or of one of its marks, for IsInVolume
struct TagVolume {
	// Six planes, a point and a normal each
	D3DVECTOR points[6];  // 0x00
	D3DVECTOR normals[6]; // 0x48
};

struct TagPointBlock {
	D3DVECTOR points[5]; // 0x00
	D3DVECTOR normal;    // 0x3C
	BYTE      pad_0x48[8];
};

// A mark of a tag in the mission file
struct TagMarkSource {
	TagVolume volume;
	D3DVECTOR position;
	D3DVECTOR cameraPosition;
};

// A mark of a tag as CSysTagManager keeps it
struct TagMark {
	TagVolume volume;         // the source's, transformed
	float     paintFade;      // how far it is painted, 0 to 1.5
	D3DVECTOR position;
	D3DVECTOR cameraPosition;
	DWORD     unused_0xAC;
	DWORD     unused_0xB0;
	DWORD     unused_0xB4;
};

// A tag in the mission file; RelocateTagRecord turns its offsets into pointers
struct TagData {
	TagVolume       volume;             // 0x00
	D3DVECTOR       position;           // 0x90
	TagMarkSource * marks;              // 0x9C
	UINT            markCount;          // 0xA0
	eTAGTYPE        type;               // 0xA4
	UINT            idInMssnDat;        // 0xA8, the number of its paint in the mission data file, eFILETYPE_MISSIONDAT
	TagPointBlock * pointsAndNormal;    // 0xAC, or NULL
	TagVolume *     graffitiStopVolume; // 0xB0, or NULL
	D3DMATRIX *     matrix;             // 0xB4, or NULL
};

// A tag as CSysTagManager keeps it. Behind it stand its marks, as in the mission file and as they are now,
// and the copies of the optional blocks of its TagData.
struct CSysTagManagerChild {
	TagData *                data;                   // 0x00, &bin
	TagVolume            volume;                 // 0x04, data->volume transformed by TransformTag
	TagMark *            marks;                  // 0x94
	UINT                     GMarkCnt;               // 0x98
	UINT                     id;                     // 0x9C, CSysTagManager::nextTagID << 4
	BOOL                     active;               // can be painted
	DWORD                    frontTagState;          // 0xA4, 3 bits per mark
	DWORD                    backTagState;           // 0xA8
	DWORD                    delayedFrontTagState;   // 0xAC
	DWORD                    delayedBackTagState;     // backTagState as it was 60 frames ago, from CSprayTagTimer
	DWORD                    rivalOwners;           // -1 when made, 3 bits per mark: the team owning it
	int                      stageID;                // 0xB8
	UINT                     tagIndex;               // 0xBC
	eTAGTYPE                 type;                    // bin.type
	BOOL                     excludeFromTagProgress; // 0xC4
	float                    stamina;                // frames of spraying left
	float                    maxStamina;             // what it began with
	DWORD                    targetKind;             // 0 the stage or a player, 1 an enemy, a manikin or a switch, 2 a boss
	D3DVECTOR                position;
	DWORD                    team;                   // of who carries it, -1 for none
	DWORD                    isGraffitiStop;         // a graffiti stop, which has an effect once it is finished
	DWORD                    ownerActID;             // who carries it, -1 for none
	UINT                     ownerPlayer;            // 0xEC
	UINT                     graffitiWarsOwner;      // 0xF0
	TagPointBlock *          transformedPoints;         // bin's, transformed
	TagVolume *          graffitiStopVolume;       // bin's, transformed
	float *                  transformedMatrix;        // bin's, transformed
	CSysTagManagerChild * *  prevByID;               // 0x100, in byID
	CSysTagManagerChild *    nextByID;               // 0x104
	CSysTagManagerChild * *  prevNext;                // in tagRoot
	CSysTagManagerChild *    next;                   // 0x10C
	CSysTagManagerChild * *  secondTagPrevNext;          // in secondTagRoot
	CSysTagManagerChild *    secondTagNext;
	TagData                  bin;                    // 0x118, the mission file's
};

struct CSysTagManager {
	UINT                     nextTagID;            // 0x04, starts at 1
	CSysTagManagerChild *    byID[256];            // 0x08, chain heads by id & 0xFF
	CSysTagManagerChild * *  byIDTail[256];        // 0x408, where the next link is stored
	CSysTagManagerChild *    tagRoot;              // 0x808, every tag
	CSysTagManagerChild * *  tagPtr;               // 0x80C
	CSysTagManagerChild *    secondTagRoot;           // 0x810
	CSysTagManagerChild * *  secondTagPtr;            // 0x814
	TagQuery *           queryRoot;     // 0x818
	TagQuery * *         queryPtr;      // 0x81C

	CSysTagManager();
	virtual ~CSysTagManager();

	// as FindTag; CStageCarObject has it
	CSysTagManagerChild * find(UINT id);

	void AddTagQuery(TagQuery * query);
	CSysTagManagerChild * FindTag(UINT id);
	CSysTagManagerChild * getTagList();
	int  getTotalTagCount();
	UINT getFinishedTagCount(BOOL delayed);
	UINT countTagsByPlayer(UINT playerIndex, UINT unused);
	int  getGraffitiWarsScore(UINT player);
	BOOL allTagsFinished(BOOL delayed);
	void updateSaveDataTagState();
	void ClearQueries();
	void RunQueries();
	void TransformTag(CSysTagManagerChild * tag);
	UINT AddTag(TagData * binData, UINT stageId, UINT tagIndex, BOOL excludeFromTagProgress, float gStamina, DWORD kind, DWORD ownerActID, DWORD team);
	void RemoveTag(UINT id);
	void RefreshTag(UINT id);
	void SetTagActive(UINT id, BOOL active);
	BOOL IsTagActive(UINT id);
	void SetTagPosition(UINT id, D3DVECTOR * position);
};
extern CSysTagManager g_lpTagManager;

struct BatchDrawRecord;

// eACTID_STAGEOBJECTMANAGER (vtable 0x001CD9E0): makes the stage objects of the mission and keeps the ids
// of the car groups it made.
struct StageObjectSpawn;
struct CStageObjectManager : CActBase {
	eACTID carGroups[20];  // 0x44, 0 for a free slot
	DWORD  unused_0x94;
	DWORD  unused_0x98;
	DWORD  unused_0x9C;
	UINT   spawnCount;     // counts the calls of SpawnFromRecord
	BOOL   drawInEvents;
	DWORD  unused_0xA8;
	DWORD  unused_0xAC;

	CStageObjectManager(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, BOOL skipCreatedCall);
	~CStageObjectManager();
	eACTID SpawnFromRecord(StageObjectSpawn * record, UINT stageID, UINT unused, int unused2);
	void   ForgetAction(eACTID ActID);
	// Deletes the cars of the CCarGroup with this action ID, unless it has no track
	void   DeleteCarGroupCars(eACTID ActID);
	// Makes a car for the CCarGroup with this action ID; 0 without one
	void   SetDrawInEvents(BOOL newDrawInEvents);
	int    AddCarToGroup(eACTID ActID, UINT flags, UINT id, float startDistance, float speed);
	// Makes a CCarGroup in the first free slot; returns its action ID, 0 without a slot
	int    AddCarSet(UINT id, int makeCars);
	// Makes the action that makes the objects of the list
	eACTID MakeSpawnAction(StageObjectSpawn * spawns, UINT count);
	void   ClearCarGroups();
};

// How a Tag looks from one camera
struct TagView {
	BOOL   active;      // 0x00
	eACTID actID;       // 0x04, the camera's
	DWORD  playerIndex;        // the camera's player, whose own marks fade out
	float  fade;        // 0x0C
	float  distance;    // 0x10, from the camera
	float  marks[10];   // 0x14, the opacity of the sign at each mark
};

// A tag of the mission (vtable 0x001CA558). The type of its mission data selects the model
// of its signs in miscFiles.
struct Tag : CActBase {
	enum {
		MODE_OFF,
		MODE_PAINT,
		MODE_CHANGE_HANDS   // the marks go from one side to the other
	};

	UINT              mssnID;       // 0x44
	UINT              stageID;      // 0x48
	int               statePlayer;  // 0x4C
	int               stateRival;   // 0x50
	TagData *         binData;      // 0x54
	UINT              managerTagId; // its id in CSysTagManager
	UINT              tagIndex;     // 0x5C
	UINT              mode;
	CModel *  miscFiles[6];    // FileGet(eFILETYPE_MISC, 0, 1, 6..10 and 8)
	void *            miscFile7;    // 0x7C, FileGet(eFILETYPE_MISC, 0, 4, 4)
	float             miscFile7Frame;
	BatchTexture      texture;      // 0x84, of the paint
	MissionDatRecordHead * mssnDatData1; // 0x8C, FileGet(eFILETYPE_MISSIONDAT, mssnID, 0, idInMssnDat)
	BatchDrawRecord *   mssnDatData2; // 0x90, FileGet(eFILETYPE_MISSIONDAT, mssnID, 1, idInMssnDat)
	TagView       views[4];     // 0x94
	UINT              viewCount;    // 0x184
	int               regionHandle;
	int               effectHandle;  // -1 for none

	Tag(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags, UINT mssnID, UINT stageID, UINT tagIndex, TagData * binData);
	virtual ~Tag();

	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase)      { DrawListDefault(phase); }
	virtual void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void RegisterView();
	void UpdateViews();
	void DrawPaint(UINT phase);
};

// A tag of a mission's list
struct MssnBinTag {
	UINT kind;        // 0 a Tag, 1 and 2 an object of CStageObjectManager
	UINT tagIndex;
	TagData * data;   // for kind 0
};
struct MssnBinTagList {
	MssnBinTag * tags;
	UINT         count;
};

// The action that was made for a tag of the list
struct TagMeta {
	DWORD  kind;  // 0 a Tag, 1 and 2 an object of CStageObjectManager
	eACTID actID;
};

// The tags of a mission (vtable 0x001CA510)
struct TagList : CActBase {
	UINT      missionID;     // 0x44
	UINT      stageID;       // 0x48
	MssnBinTagList * mssnBinTagList; // 0x4C
	TagMeta * tags;          // 0x50
	UINT      len;           // 0x54

	TagList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, UINT mssnID, UINT stageID, MssnBinTagList * mssnBinTagList);
	virtual ~TagList();

	void SetMode(UINT val);
};

struct CMission;

void TransformVolume(D3DVECTOR * out, D3DVECTOR * in);
void SetTagListMode(eACTID TagListActID, UINT Value);
void RelocateTagRecord(TagData * record);
eACTID allocateTag(CActBase * parent, UINT mssnID, UINT stageID, UINT tagIndex, TagData * binData);
eACTID spawnTags(CMission * mssn, UINT mssnID, UINT stageID, MssnBinTagList * mssnBinTagList);

#endif

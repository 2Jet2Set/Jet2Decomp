/* JSRF Decompilation: JSRF/Mission/MissionStats.hpp
What CMission hands to the pause screen and the windows: the summary that FillPauseSummary and
CMission::FillMissionStats fill, with the mission's pause options (set by CMission::setPauseOptions).
*/

#ifndef MISSIONSTATS_HPP
#define MISSIONSTATS_HPP

// An object of the map in the mission's file
struct MapObject {
	int type;           // 0x00, 1, 2 and 0xC to 0x22 pins, 3 a line, 4 the mark of the end
	D3DVECTOR position; // 0x04, in hundredths
};

enum eMISSIONTYPE {
	eMISSIONTYPE_FLAGS       = 4,
	eMISSIONTYPE_TAGS,
	eMISSIONTYPE_BALL        = 7,
	eMISSIONTYPE_JETGRAFFITI = 9, // this and the next three: the test runs
	eMISSIONTYPE_JETTECH,
	eMISSIONTYPE_JETDASH,
	eMISSIONTYPE_JETFLAG
};

struct PauseOptions {
	UINT        missionKind;  // 0x00
	char *      pauseMarquee; // 0x04, in the current language
	UINT        mapObjectCnt; // 0x08
	MapObject * mapObjects;   // 0x0C, from the mission's file
	UINT        lapCount;     // 0x10
	DWORD       unused_0x14;  // 0x14
	DWORD       unused_0x18;  // 0x18
};

struct MissionStats {
	UINT   totalTags;      // 0x00
	UINT   finishedTags;   // 0x04
	int    objectsTotal;   // 0x08, from CMissionObjectManager::GetCounts
	DWORD  extraDefeated;    // 0x0C, always 0
	int    objectsDefeated; // 0x10, from it too
	UINT   itemWeightsWithCamera[4][8];    // 0x14, by level, from MissionBin::playerItemWeights
	UINT   itemWeightsWithoutCamera[4][8]; // 0x94, by level, from there too
	PauseOptions * pauseOptions; // 0x114
};

#endif

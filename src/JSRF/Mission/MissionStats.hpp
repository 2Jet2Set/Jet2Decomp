/* JSRF Decompilation: JSRF/Mission/MissionStats.hpp
What CMission hands to the pause screen and the windows: the summary that FillPauseSummary and
CMission::FillMissionStats fill, with the mission's pause options (set by CMission::setPauseOptions).
*/

#ifndef MISSIONSTATS_HPP
#define MISSIONSTATS_HPP

// The pictures on the map of a mission, and so what a map object of the mission is
enum eMAPSPRITE {
	eMAPSPRITE_TAG,
	eMAPSPRITE_EXIT,      // the word
	eMAPSPRITE_STARTGOAL, // the words
	eMAPSPRITE_LINE,      // from one map object to the next
	eMAPSPRITE_ARROW,     // at the head of the path; a map object of this type says that there is a path
	eMAPSPRITE_FLAG,      // also a soul
	eMAPSPRITE_BALL,
	eMAPSPRITE_PERSON,    // another player, or one to talk to
	eMAPSPRITE_PATHPOINT,
	eMAPSPRITE_PLAYER,
	eMAPSPRITE_STAR,      // the enemies that stand out
	eMAPSPRITE_ENEMY,
	eMAPSPRITE_STAGENAME  // of the first stage, the others follow (eSTAGE)
};

// An object of the map in the mission's file
struct MapObject {
	int type;           // 0x00, eMAPSPRITE
	D3DVECTOR position; // 0x04, in hundredths
};

// The kind of a mission, as its sprite on the start window calls it (models 15 to 27 of the SprNorm file)
enum eMISSIONTYPE {
	eMISSIONTYPE_STREETTAG,
	eMISSIONTYPE_STREETCHALLENGE, // asks whether the player is ready
	eMISSIONTYPE_SHOWDOWN,
	eMISSIONTYPE_CITYRUSH,
	eMISSIONTYPE_FLAG,
	eMISSIONTYPE_GRAFFITIWARS,
	eMISSIONTYPE_TAGGERSTAG,
	eMISSIONTYPE_BALLHOG,
	eMISSIONTYPE_URBANBATTLE,
	eMISSIONTYPE_JETGRAFFITI,     // this and the next three: the test runs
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

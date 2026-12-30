/* JSRF Decompilation: JSRF/SharedTables.hpp
The tables that the whole game shares: the names of the stages and the characters by language, the maps'
cameras, the stages of the test runs, the portraits and the scores.
*/

#ifndef SHAREDTABLES_HPP
#define SHAREDTABLES_HPP

#include "Files/SaveData.hpp"   // ePLAYERCHARID
#include "Mission/StageFlagRecord.hpp"

// The number of a stage (StageIndex gives it for a stage id)
enum eSTAGE {
	eSTAGE_SHIBUYATERMINAL,
	eSTAGE_CHUOSTREET,
	eSTAGE_DOGENZAKAHILL,
	eSTAGE_HIKAGESTREET,
	eSTAGE_ROKKAKUDAIHEIGHTS,
	eSTAGE_SEWAGEFACILITY,
	eSTAGE_KIBOGAOKAHILL,
	eSTAGE_SEWAGEBOTTOM,       // the bottom point of the sewage facility
	eSTAGE_RESIDENTIALZONE,
	eSTAGE_99THSTREET,
	eSTAGE_DINOSAURIANSQUARE,
	eSTAGE_EXPOSTADIUM,
	eSTAGE_HIGHWAYZERO,
	eSTAGE_PHARAOHPARK,
	eSTAGE_LASTSTAGE,          // Akumu's
	eSTAGE_TOKYOLINE,          // the train's
	eSTAGE_TOWER,
	eSTAGE_SHOWAPARK,          // this and the next four: for the versus games
	eSTAGE_RADENPARK,
	eSTAGE_TSUZURAPARK,
	eSTAGE_REGULATORYDISTRICT,
	eSTAGE_SECONDSTADIUM,
	eSTAGE_GARAGE
};

// By language, then by stage number and by character
extern char ** g_stageNames[5];
extern char ** g_charNames[5];

// The camera of a stage's map: what it looks at, where it sits and its angles in degrees; the city map has its own
extern D3DVECTOR g_stageCameraTargets[23];
extern D3DVECTOR g_cityMapTarget;
extern D3DVECTOR g_stageCameraPositions[23];
extern D3DVECTOR g_cityMapEye;
extern D3DVECTOR g_stageCameraAngles[23];
extern D3DVECTOR g_cityMapAngles;
// Number of points of the path of each stage
extern int g_stagePathCounts[48];

// The id of each stage, and the stages that have each test run
extern int g_iStageIndexToId[24];
extern int g_iJetGraffitiStageIds[13];
extern int g_iJetTechStageIds[13];
extern int g_iJetDashStageIds[13];
extern int g_iJetFlagStageIds[13];

// The portrait of the character that a stage unlocks, and the tags that come with some characters
extern int g_iStageToCharIdArrayIndex[14];
extern UINT g_tagIdsPoisonJam[5];
extern UINT g_tagIdsImmortals[5];
extern UINT g_tagIdsZeroBeat[5];

extern StageFlagRecord g_stageFlagRecords[23];

// Portraits are numbered in the order of the character page: the character of each portrait, the icon file of each
// portrait and the portrait of each character
extern ePLAYERCHARID g_portraitCharIds[24];
extern UINT g_charIconIds[24];
extern int g_charPortraitIds[24];

// By language: "has joined you" with the character's name, and the names of the ranks
extern char * g_hasJoinedYou[5];
extern char ** g_lpszTestRunRankNames[5];

// The scores of the ranks by rank, then by stage of the test run
extern DWORD g_dwJetGraffitiScoresPerStage[6][13];
extern DWORD g_dwJetTechScoresPerStage[6][13];
extern DWORD g_dwJetDashScoresPerStage[6][6];
extern DWORD g_dwJetFlagScoresPerStage[6][7];

#endif

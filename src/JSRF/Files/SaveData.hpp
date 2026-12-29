/* JSRF Decompilation: JSRF/Files/SaveData.hpp
Save data and closely-related runtime data.
*/

#ifndef SAVEDATA_HPP
#define SAVEDATA_HPP

#include <xtl.h>


// Data structure actually saved to disk
// Numeric IDs of playable characters, used in a few places (e.g. SaveData)
enum ePLAYERCHARID {
    ePLAYERCHARID_BEAT,
    ePLAYERCHARID_CORN,
    ePLAYERCHARID_GUM,
    ePLAYERCHARID_COMBO,
    ePLAYERCHARID_RHYTH,
    ePLAYERCHARID_SODA,
    ePLAYERCHARID_YOYO,
    ePLAYERCHARID_NT3000,
    ePLAYERCHARID_GARAM,
    ePLAYERCHARID_BOOGIE,
    ePLAYERCHARID_CUBE,
    ePLAYERCHARID_LOVESHOCKERS,
    ePLAYERCHARID_POISONJAM,
    ePLAYERCHARID_NOISETANK,
    ePLAYERCHARID_IMMORTALS,
    ePLAYERCHARID_DOOMRIDERS,
    ePLAYERCHARID_RAPID99,
    ePLAYERCHARID_POTTS,
    ePLAYERCHARID_GOUJI,
    ePLAYERCHARID_ROBOY,
    ePLAYERCHARID_CLUTCH,
    ePLAYERCHARID_JAZZ,
    ePLAYERCHARID_AKUMU,
    ePLAYERCHARID_ZEROBEAT
};

struct sdData {
	DWORD m_dwReturnChapterNo;
	DWORD m_dwReturnMissionNo;
	DWORD m_dwSpawnPosIndex;
	DWORD m_dwPlaytimeFrames;
	DWORD m_dwUnlockedChars;

	// Boolean flags read and written by missions
	DWORD m_dwChapterFlags[16]; // Reset every chapter
	DWORD m_dwGlobalFlags [16]; // Never reset
	DWORD m_dwRiddleTapeFlags[16]; // Never reset; the tapes taken (0-12), the
// street challenges and tutorials done, the
// stages on the map

	DWORD m_dwSpawnedSouls  [8]; // Souls that have appeared on streets
	DWORD m_dwCollectedSouls[8]; // Souls that have been acquired
	DWORD m_dwHeldSouls     [8]; // Souls currently usable, i.e. not stolen

	DWORD m_dwTrials[16];

	// Which tags have been sprayed and by who
	// Indexed by stage, tag ID, and player/rival tag; rival tags don't
	// count towards completion and can be painted over.  Each entry is a
	// packed bit array of 3 bits per "G" mark, valued 7 if nothing is
	// painted or 0-3 to indicate player 1-4 painted it (in story mode,
	// rival graffiti is considered painted by players 2-4).
	DWORD m_dwTagState[16][80][2];

	struct sdSettings {
		DWORD    m_dwVolumeMusic; // the bits of a float
		DWORD    m_dwVolumeSfx;
		BOOL     m_bRumbleEnabled;
		unsigned unused_0x0C[29];
	} m_Settings;

	DWORD m_dwGarageMusic;
	DWORD m_dwBgmEnabled[8];

	// The ten sewer switches in bits 0-9, the noise tanks from bit 100 on
	DWORD m_dwNoiseTanks[32];

	struct sdTestRunScore {
		DWORD         m_dwScore;
		unsigned char m_ucCharacter;
		unsigned char m_ucScoreRank; // Used by Jet Tech
		unsigned char m_ucTimeRank;  // Used by other test runs
		unsigned char padding;
	} m_HighScores[16][4][5];

	DWORD m_dwChapterTimer;
	DWORD m_dwGlobalTimer;

	DWORD m_dwSelectedTags     [5]; // Like CSaveData but for P1 in 1player
	DWORD m_dwCustomTagSelected[5]; // Like CSaveData but for P1 in 1player

	DWORD m_dwEventsSeen[16];
};

// Chapters, the first two digits of a mission, that are not one of the story
enum eCHAPTER {
	eCHAPTER_AFTERENDING = 9,
	eCHAPTER_TUTORIAL    = 0x22
};

// Missions that every chapter of the story has, by the last two digits
enum eMISSIONNO {
	eMISSIONNO_CHARACTERS   = 95, // the character select, from Roboy's menu
	eMISSIONNO_CHAPTERSTART,
	eMISSIONNO_CONTINUE           // the character select, from the title menu
};

// Numeric IDs for selecting different listss of state flags
enum eFLAGLIST {
	eFLAGLIST_MISSION,
	eFLAGLIST_CHAPTER,
	eFLAGLIST_GLOBAL,
	eFLAGLIST_RIDDLETAPE
};

// Numeric IDs for tag sizes (should maybe put somewhere else?)
enum eTAGTYPE {
	eTAGTYPE_SS,
	eTAGTYPE_S,
	eTAGTYPE_M,
	eTAGTYPE_L,
	eTAGTYPE_XL,
	eTAGTYPE_GRAFFITISTOP
};

// Numeric IDs for different test run categories
enum eTESTRUN {
	eTESTRUN_GRAFFITI,
	eTESTRUN_TECH,
	eTESTRUN_DASH,
	eTESTRUN_FLAG
};

// Unpacked version of sdTestRunScore
struct STestRunScoreUnpacked {
	DWORD         m_dwScore;
	ePLAYERCHARID m_Character;
	DWORD         m_dwScoreRank; // Used by Jet Tech
	DWORD         m_dwTimeRank;  // Used by other test runs
	DWORD         m_dwYear;      // Here onwards is unused timestamp
	DWORD         m_dwMonth;
	DWORD         m_dwDay;
	DWORD         m_dwHour;
	DWORD         m_dwMinute;
	DWORD         m_dwSecond;
};

// Numeric IDs for different timers
enum eTIMER {
	eTIMER_MISSION,
	eTIMER_CHAPTER,
	eTIMER_GLOBAL
};

// Info showed in save/load menu
struct SSaveDescription {
	DWORD m_dwChapter;
	DWORD m_dwPlaytimeSeconds;
};

// Shared scratch memory of 128 KB. Save data is staged here while it is decoded, and a
// copy of the active save data is kept here while a tutorial, test run or
// versus mission borrows it.
// Aligned: a function that uses it and reads a stack parameter keeps a frame pointer for that (Decode, with its
// large frame, a biased one). It is 32 like the other aligned globals; any value over 4 gives the same code.
extern __declspec(align(32)) BYTE g_scratchPad[0x20000];

// Save data-ish data structure used at runtime
struct CSaveData {
	sdData m_SaveData;
	sdData m_SaveBack; // Holds save data during test runs/tutorials

	DWORD  m_dwMissionFlags[16];       // Reset every mission transition
	DWORD  m_dwMissionTimer;           // Reset at the end of every mission

	// Indexed like sdData.m_HighScores; true if score is most recent and
	// also made leaderboard
	BOOL m_bMostRecentHighScore[16][4][5];

	// Tags indexed by single or multiplayer, then gang (GGs, Golden
	// Rhinos/Zero Beat, Poison Jam, Immortals) or player, then size
	DWORD m_dwSelectedTags    [2][4][5]; // IDs of tags in use
	BOOL  m_bCustomTagSelected[2][4][5]; // True means tag ID is for custom
	                                     // graffiti list, not ingame list

	UINT  GetReturnChapterNo();
	UINT  GetReturnMissionNo();
	BOOL  CheckFlagCondition  (DWORD dwCond);
	void  WriteStateFlag      (DWORD dwFlagVal);
	void  IncreaseChapter     ();
	void  SetReturnMissionNo  (DWORD dwVal);
	void  SetSpawnPosIndex    (DWORD dwVal);
	DWORD GetSpawnPosIndex    ();
	void  UnlockCharacter     (ePLAYERCHARID CharId);
	void    LockCharacter     (ePLAYERCHARID CharId);
	BOOL  IsCharacterUnlocked (ePLAYERCHARID CharId);
	BOOL  CheckFlagConditions (DWORD * lpdwConds , DWORD dwCount);
	void  WriteStateFlags     (DWORD * lpdwWrites, DWORD dwCount);
	BOOL  CheckFlagConditionUnpacked(eFLAGLIST FlagList, DWORD dwIndex);
	void  WriteStateFlagUnpacked    (eFLAGLIST FlagList, DWORD dwIndex, DWORD dwVal);
	void  SetSoulSpawned      (DWORD dwSoulId);
	BOOL  GetSoulSpawned      (DWORD dwSoulId);
	void  SetSoulCollected    (DWORD dwSoulId);
	BOOL  GetSoulHeld         (DWORD dwSoulId);
	BOOL  IsSoulSpawnedUncollected(DWORD dwSoulId);
	void  ClearHeldSouls      ();
	void  RestoreHeldSouls    ();
	DWORD GetHeldSoulCount        ();
	DWORD GetTotalSoulsInStage(DWORD dwStageId);
	DWORD GetHeldSoulsInStage (DWORD dwStageId);
	BOOL  GetSoulCollectedByType(eTAGTYPE Type, DWORD dwIndex);
	void  SetTrialBit(DWORD dwStageId, DWORD dwIndex);
	int   GetTagState         (DWORD dwStageId, DWORD dwIndex, BOOL bRivalTag);
	void  SetTagState         (DWORD dwStageId, DWORD dwIndex, BOOL bRivalTag, DWORD dwVal);
	void  SetTagCovered       (DWORD dwStageId, DWORD dwIndex, BOOL bRivalTag, DWORD dwGangOrPlayer);
	void         SetVolumeSettings   (float   fVolMusic  , float   fVolSfx);
	void  GetVolumeSettings   (float * lpfOutMusic, float * lpfOutSfx);
	void  SetRumbleEnabled    (BOOL bVal);
	BOOL  GetRumbleEnabled    ();
	void  SetGarageMusic      (DWORD dwSongId);
	DWORD GetGarageMusic      ();
	void  SetBgmEnabled   (DWORD dwIndex);
	void  SetNoiseTankDone    (DWORD dwIndex);
	BOOL  GetNoiseTankDone    (DWORD dwIndex);
	DWORD CountNoiseTanksDone ();
	BOOL  GetHighScore        (DWORD dwStageId, eTESTRUN Type, DWORD dwRank, STestRunScoreUnpacked * lpOut);
	void  IncreaseTimer       (eTIMER Timer);
	DWORD GetTimer            (eTIMER Timer);
	void  SetTimer            (eTIMER Timer, DWORD frames);
	void  SetSelectedTag      (DWORD dwGangOrPlayer, eTAGTYPE Type, DWORD dwTagId, BOOL bMultiplayer);
	DWORD GetSelectedTag      (DWORD dwGangOrPlayer, eTAGTYPE Type,                BOOL bMultiplayer);
	void  SetCustomTagSelected(DWORD dwGangOrPlayer, eTAGTYPE Type, BOOL  bActive, BOOL bMultiplayer);
	BOOL  GetCustomTagSelected(DWORD dwGangOrPlayer, eTAGTYPE Type,                BOOL bMultiplayer);
	void  SetEventSeen        (DWORD dwEventId);
	BOOL  GetEventSeen        (DWORD dwEventId);
	void  IncreasePlaytime    ();
	DWORD GetSaveDataSize     ();
	BOOL  Decode              (void *    lpvSaveData);
	void  Encode              (void * lpvOutSaveData);
	void  GetSaveDescription  (SSaveDescription * lpOutDesc);
	void  ClearStateFlags     (DWORD FlagList);
	void  ResetTimer          (eTIMER Timer);
	void  Reset();
	void  ResetSelectedTags   ();

	void  SaveDataResetTutorial  ();
	void  SaveDataResetTestRun   ();
	void  SaveDataResetVsMission    ();
	void  SaveDataBackup         ();
	void  SaveDataRestoreTutorial();
	void  SaveDataRestoreTestRun ();
	void  SaveDataRestoreVsMission  ();

	CSaveData();
	virtual ~CSaveData();
	void    AddHighScore(DWORD dwStageId, eTESTRUN Type, STestRunScoreUnpacked * lpScore);
};
extern CSaveData g_SaveData;

// A save slot as kept in the save file buffer
struct SaveSlot {
	BOOL  used;      // 0x00
	DWORD chapter;   // 0x04
	DWORD playtime;  // 0x08, seconds
	DWORD unused_0x0C;
};

// Mapping from graffiti soul to which stage it's found in (-1 for no stage),
// used by SaveData but appears to be stored with other data related to
// graffiti souls
extern int g_soulIdToStageIndex[286];

#endif

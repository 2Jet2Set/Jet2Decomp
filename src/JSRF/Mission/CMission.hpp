/* JSRF Decompilation: JSRF/Mission/CMission.hpp
CMission, CMissionManager, CCharacterSelect and the classes of CMission.cpp, with the mission files they read.
*/

#ifndef CMISSION_HPP
#define CMISSION_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp" // eFLAGLIST
#include <xtl.h>
#include "../Files/CResourceManager.hpp"
#include "CModel.hpp"

// Mission bin data
enum CoordinateType {
	COORDTYPE_START     = 0,
	COORDTYPE_DEST      = 1,
	COORDTYPE_STARTDEST = 2
};

struct Coordinates {
	UINT           type; // CoordinateType
	UINT           unused_0x04;
	D3DVECTOR      startPos;
	int            startAngles[3];
	D3DVECTOR      endPos;
};

// Where and how a player begins. eGLOBAL_PLAYERSTART_BASE points at one for each player slot.
struct PlayerStart {
	DWORD     state;
	DWORD     startFlags;
	float     startSpeed; // CPlayer::ResetAtStart
	D3DVECTOR startPosition;
	int       startAngles[3];
	DWORD     movementState;
	DWORD     recordOffset;
	DWORD *   inputRecord;
	struct Route * path;
};

// What CPlayer's constructor gets
struct PlayerSetup {
	PlayerStart * member;                      // 0x00
	UINT                     charId;           // 0x04, ePLAYERCHARID
	DWORD                    unused_0x08;              // 0x08, always 0
	int                      controller;       // 0x0C
	UINT                     screenIndex;       // 0x10
	DWORD                    willPlayVictoryDance; // 0x14
	eACTID                   cameraActID;      // 0x18
	UINT                     controllerIndex;  // 0x1C
	int                      team;             // 0x20
	int                      hasBackTag;       // 0x24, 1 puts a tag on the player's back
};

// Makes the players of the four pads and of the 28 other slots from the globals
struct CPlayerSlots : CActBase {
	PlayerSetup arr[32];       // 0x44
	PlayerStart           perPlayer[64];            // 0x544, from 32 on the copies of the players in victory state
	eACTID                           stateIDs[32];  // 0x1244, -1 while the slot has no player state

	CPlayerSlots(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags);
	virtual ~CPlayerSlots();
	virtual void Exec0Default();
	virtual void Exec0Event();
};

// An argument of a mission's command
union CmdArg {
	int    i;
	float  f;
	char * s;
};

// The commands of a mission: Cmd::header.opcode, and MissionExit::opcode at the end
enum eCMD {
	// listeners: each writes its flags when what it waits for has come
	CMD_LISTENOFFSCREENTIMER        = 0,
	CMD_LISTENPLAYERPASSEDPLANE     = 1,
	CMD_LISTENPLAYERTAGGED          = 2,
	CMD_LISTENCOMBOSCORE            = 3,
	CMD_LISTENTALKTRIGGER           = 4,
	CMD_LISTENSOULHELD              = 5,
	CMD_LISTENCOMBOLENGTH           = 6,
	CMD_LISTENNTAGSFINISHED         = 7,
	CMD_LISTENTAGCLEAR              = 8,
	CMD_LISTENENEMIESBEATEN         = 10,     // all of a group
	CMD_LISTENALLENEMIESBEATEN      = 11,     // all of every group
	CMD_LISTENDEFEATCOUNT           = 12,
	CMD_LISTENENEMIESDEFEATED       = 13,     // all of a group
	CMD_LISTENALLENEMIESDEFEATED    = 14,
	CMD_LISTENENEMYPAINTEDORGONE    = 15,     // one of a group
	CMD_LISTENSTAMINAORLESS         = 16,     // in percent
	CMD_LISTENCHALLENGEDONE         = 17,
	CMD_LISTENCHALLENGEFAILED       = 18,
	CMD_LISTENPLAYERLAP             = 19,
	CMD_LISTENEVERYONELOST          = 20,
	CMD_LISTENONSCREENTIMERZERO     = 21,
	CMD_LISTENYES                   = 22,
	CMD_LISTENNO                    = 23,
	CMD_LISTENPLAYERINBOX           = 24,
	CMD_LISTENPLAYERNOTINBOX        = 25,
	CMD_LISTENPLAYERBUSY            = 26,     // not steered by its pad, or in a cutscene
	CMD_LISTENPLAYERFREE            = 27,
	CMD_LISTENLAPSCOMPLETE          = 28,
	CMD_LISTENSOULCOUNT             = 29,
	CMD_LISTENENEMYPAINTED          = 30,     // one of a group
	CMD_LISTENNOISETANKCOUNT        = 31,
	CMD_LISTENMISSIONFLAGS          = 32,
	CMD_LISTENONSCREENTIMERLEFT     = 33,     // in seconds
	CMD_LISTENPLAYERACTION          = 34,
	CMD_LISTENNCANSORFEWER          = 35,
	CMD_LISTENNCANSORMORE           = 36,
	CMD_LISTENTEAMBACKTAGSGONE      = 37,
	CMD_LISTENTEAMBACKTAGDAMAGE     = 38,     // in percent, of the whole team
	CMD_SETTRIALBIT                 = 39,
	CMD_LISTENTEAMWON               = 41,     // flags or ball
	CMD_LISTENVERSUSOVER            = 42,     // also notes the winning teams and lets them dance
	CMD_RANKRACE                    = 43,
	// files
	CMD_LOADCURRENTPLAYER           = 44,
	CMD_LOADCHARACTER               = 45,
	CMD_LOADENEMY                   = 46,
	CMD_LOADSTAGEOBJ                = 47,
	CMD_LOADCAROBJ                  = 48,
	CMD_LOADTALKEVENT               = 49,
	CMD_LOADEVENT                   = 50,
	CMD_LOADSPRNORM                 = 51,
	CMD_LOADMISC                    = 52,
	CMD_LOADPEOPLE                  = 53,
	CMD_LOADCHARICON                = 54,
	CMD_LOADEFFECT                  = 55,
	CMD_LOADMAP                     = 56,
	CMD_LOADCURRENTCHARICON         = 57,
	CMD_FREECURRENTPLAYER           = 58,
	CMD_FREECHARACTER               = 59,
	CMD_FREEENEMY                   = 60,
	CMD_FREESTAGEOBJ                = 61,
	CMD_FREECAROBJ                  = 62,
	CMD_FREETALKEVENT               = 63,
	CMD_FREEEVENT                   = 64,
	CMD_FREESPRNORM                 = 65,
	CMD_FREEMISC                    = 66,
	CMD_FREEPEOPLE                  = 67,
	CMD_FREECHARICON                = 68,
	CMD_FREEEFFECT                  = 69,
	CMD_FREEMAP                     = 70,
	CMD_FREECURRENTCHARICON         = 71,
	// players and timers
	CMD_SPAWNPLAYER                 = 72,
	CMD_SPAWNCHARACTER              = 73,
	CMD_MOVEPLAYER                  = 74,
	CMD_SETPLAYERPATH               = 75,
	CMD_SETPLAYERRECORDING          = 76,
	CMD_REMOVEPLAYER                = 77,
	CMD_GAMEOVER                    = 78,
	CMD_SPAWNPOVPLAYER              = 79,
	CMD_RESETACTIONCOUNTERS         = 80,
	CMD_SETPLAYERQUANTITIES         = 81,
	CMD_SHOWCHARSELECT              = 82,
	CMD_SETONSCREENTIMER            = 83,
	CMD_DECREASEONSCREENTIMER       = 84,
	CMD_INCREASEOFFSCREENTIMER      = 85,
	CMD_INCREASEONSCREENTIMER       = 86,
	CMD_WAIT                        = 87,
	CMD_SETOFFSCREENTIMER           = 88,
	CMD_SPAWNCHOSENCHARACTER        = 90,     // the one in eGLOBAL_CHARID_P1
	// what stands in the stage
	CMD_CREATEPLANEREGION           = 92,
	CMD_REMOVEPLANEREGION           = 93,
	CMD_SPAWNPICKUPS                = 94,
	CMD_REMOVEPICKUPS               = 95,
	CMD_SPAWNSTATIONARYCARS         = 96,
	CMD_REMOVESTATIONARYCARS        = 97,
	CMD_SPAWNOBJECTS                = 98,
	CMD_REMOVEOBJECTS               = 99,
	CMD_PLACETALKCHARACTER          = 100,
	CMD_REMOVETALKCHARACTER         = 101,
	CMD_SPAWNPEDESTRIANS            = 102,
	CMD_REMOVEPEDESTRIANS           = 103,
	CMD_CREATECAMERAREGION          = 104,
	CMD_REMOVECAMERAREGION          = 105,
	CMD_CREATECHALLENGEREGION       = 106,
	CMD_REMOVECHALLENGEREGION       = 107,
	CMD_CREATEDEATHWARP             = 108,
	CMD_REMOVEDEATHWARP             = 109,
	CMD_SPAWNSOUL                   = 110,
	CMD_REMOVESOUL                  = 111,
	CMD_CREATEBOXREGION             = 112,
	CMD_REMOVEBOXREGION             = 113,
	CMD_CREATEEXITNAMEREGION        = 114,
	CMD_REMOVEEXITNAMEREGION        = 115,
	CMD_CREATERACEPATH              = 116,
	CMD_REMOVERACEPATH              = 117,
	CMD_SPAWNMYSTERYTAPE            = 118,
	CMD_REMOVEMYSTERYTAPE           = 119,
	CMD_SPAWNFLAGS                  = 120,
	CMD_REMOVEFLAGS                 = 121,
	CMD_PLACEBALL                   = 122,
	CMD_CREATETELEPORTER            = 124,
	CMD_REMOVETELEPORTER            = 125,
	CMD_WAITPLAYERFREE              = 126,
	CMD_WAITFRAME                   = 127,
	CMD_SPAWNTAGS                   = 132,
	CMD_SPAWNTAGSOFF                = 133,
	CMD_SPAWNTAGSKEEPBACK           = 134,    // what is painted over stays as the back of the tag
	CMD_REMOVETAGS                  = 135,
	CMD_UNPAINTTAGS                 = 136,
	CMD_PAINTTAGS                   = 137,    // as a gang's or a player's
	CMD_CLEARHELDSOULS              = 138,
	CMD_RESTOREHELDSOULS            = 139,
	CMD_SPAWNGRAFFITISOUL           = 140,    // once, with a view of it
	CMD_SETENEMYGRAPH               = 160,
	CMD_CLEARENEMYGRAPH             = 161,
	CMD_SPAWNENEMYGROUP             = 162,
	CMD_WAKEENEMYGROUP              = 163,
	CMD_DESPAWNENEMYGROUP           = 164,
	CMD_DESPAWNALLENEMYGROUPS       = 165,
	CMD_ADDCAR                      = 166,
	CMD_REMOVECARSET                = 167,
	CMD_SENDAWAYENEMYGROUP          = 170,
	// texts, sound and screen
	CMD_SHOWTEXT1                   = 190,
	CMD_SHOWTRANSMISSION            = 191,
	CMD_SHOWTEXT                    = 192,
	CMD_SHOWSINGLETEXT1             = 193,    // one that no other follows
	CMD_SHOWSINGLETRANSMISSION      = 194,
	CMD_SHOWSINGLETEXT              = 195,
	CMD_PLAYVOICELINE               = 196,
	CMD_PLAYMUSIC                   = 197,
	CMD_PLAYGARAGEMUSIC             = 199,
	CMD_SETBGMENABLED               = 200,
	CMD_SHOWCOUNTDOWN               = 202,
	CMD_SHOWOVERLAY                 = 203,
	CMD_SHOWDISC                    = 204,
	CMD_HIDEDISC                    = 205,
	CMD_SHOWSCREENELEMENT           = 206,
	CMD_HIDESCREENELEMENT           = 207,
	CMD_SETPAUSEOPTIONS             = 208,
	CMD_PREVIEWCHARACTERS           = 209,
	CMD_SETEVENTSEEN                = 210,
	CMD_PLAYPROFKCOMMENT            = 211,
	CMD_UNLOCKCHARACTER             = 214,
	CMD_LOCKCHARACTER               = 215,
	// what the mission stops for
	CMD_OPENWINDOWMENU              = 226,
	CMD_PLAYEVENT                   = 227,
	CMD_GAMEOVERIFDEADORLOST        = 228,
	CMD_PLAYVICTORYDANCE            = 229,
	CMD_EXITMISSION                 = 230,
	CMD_PLAYTALKEVENT               = 231,
	CMD_ASKYESNO1                   = 232,    // in text window 1
	CMD_ASKYESNO0                   = 233,
	CMD_ASKYESNO2                   = 234,
	CMD_ENDEFFECTS                  = 235,
	CMD_SHOWRACERESULTS             = 236,
	CMD_SHOWCOPSPAWN                = 237,
	CMD_FADETOBLACK                 = 238,
	CMD_SHOWMISSIONSTART            = 239,    // sets the pause options; opens the window only if args[7] names one
	CMD_SHOWFLAGRESULTS             = 242,
	CMD_SHOWBALLRESULTS             = 243,
	CMD_SHOWBACKTAGRESULTS          = 244,
	CMD_SHOWTAGRESULTS              = 245,
	CMD_ENDCHARSELECT               = 246,
	CMD_ENDTESTRUN                  = 247,
	CMD_SHOWROBOYMENU               = 248,
	CMD_EXITAFTEREVENT              = 249,    // once a seen event is left with a button
	// the kinds of a MissionExit
	CMD_INSTANTEXIT                 = 251,
	CMD_FADEEXIT                    = 252,
	CMD_CUTEXIT                     = 253,
	CMD_QUITEXIT                    = 254,
	CMD_NEXTCHAPTEREXIT             = 255,
	CMD_MENUMISSIONEXIT             = 257,
};

struct CmdHeader {
	StateFlagList conditions; // the command runs when they hold
	StateFlagList writes;     // set when it finishes
	int           opcode;     // eCMD
};

struct Cmd {
	CmdHeader header;
	CmdArg    args[16];
};

struct CmdList {
	Cmd * cmds;
	UINT  count;
};

struct AreaSource;
struct BoxGraph;
struct CameraRegionSource;
struct ChallengeSteps;
struct CharPreviewList;
struct CopSpawnData;
struct DeathWarpSource;
struct ExitNameRegionSource;
struct GraffitiSoul;
struct MapObject;
struct MissionBinFlagList;
struct MissionBinPickupList;
struct MissionExit;
struct MissionRecord;
struct MssnBinTagList;
struct MysteryTapePlacement;
struct PeoplePathList;
struct PlaneRegionSource;
struct RacePathSource;
struct RaceSectionSource;
struct Route;
struct StageObjectSpawnList;
struct TalkCharacter;
struct TeleporterSource;

// The enemies of a group, by their numbers in MissionBin::enemies
struct EnemyGroup {
	int * enemies;
	UINT  count;
};

struct BinDeathBall {
	D3DVECTOR position;
	DWORD     unused_0x0C;
};

// The effects that a mission switches off (MissionBin::missionFlags[4]); GetMissionEffects gives those that
// it leaves on
enum eMISSIONEFFECT {
	eMISSIONEFFECT_GRIND          = 1 <<  0,
	eMISSIONEFFECT_WIND           = 1 <<  1,
	eMISSIONEFFECT_DUST           = 1 <<  2,
	eMISSIONEFFECT_WALLRIDERIBBON = 1 <<  3,
	eMISSIONEFFECT_SKATETRAIL     = 1 <<  4,
	eMISSIONEFFECT_SKATERIBBON    = 1 <<  5,
	eMISSIONEFFECT_BOOSTTRAIL     = 1 <<  6,
	eMISSIONEFFECT_BOOST          = 1 <<  7, // its particles and the picture that it draws out
	eMISSIONEFFECT_STAGESHADOWS   = 1 <<  8,
	eMISSIONEFFECT_STREAK         = 1 <<  9,
	eMISSIONEFFECT_LENSFLARE      = 1 << 10,
	eMISSIONEFFECT_SLIDE          = 1 << 11,
	eMISSIONEFFECT_WATERTRAIL     = 1 << 12,
	eMISSIONEFFECT_HEADWIND       = 1 << 13
};

// The head of a mission's .bin file. The lists behind it are offsets until resolveMissionBinPtrs has run.
struct MissionBin {
	UINT                   stageId;                   // 0x00
	UINT                   missionFlags[5];           // 0x04
	UINT                   pickupRespawnSeconds;      // 0x18
	BOOL                   multipleControllers;       // 0x1C
	UINT                   professorKMode;            // 0x20
	BYTE                   pad_0x24[0x34 - 0x24];
	Resource *             resources;                 // 0x34
	UINT                   resourceCount;
	Coordinates *          coordinates;               // 0x3C
	UINT                   coordinateCount;
	MssnBinTagList *       tagLists;                  // 0x44
	UINT                   tagListCount;
	MissionRecord *        enemies;                   // 0x4C
	UINT                   enemyCount;
	BoxGraph *             enemyGraphs;               // 0x54
	UINT                   enemyGraphCount;
	EnemyGroup *           enemyGroupLists;           // 0x5C
	UINT                   enemyGroupListCount;
	PlaneRegionSource *    planeRegions;              // 0x64
	UINT                   planeRegionCount;
	RaceSectionSource *    portals;                   // 0x6C
	UINT                   portalCount;
	TeleporterSource *     teleporters;               // 0x74
	UINT                   teleporterCount;
	AreaSource *           boxRegionLists;            // 0x7C
	UINT                   boxRegionListCount;
	MissionBinPickupList * pickupLists;               // 0x84
	UINT                   pickupListCount;
	StageObjectSpawnList * objectLists;               // 0x8C
	UINT                   objectListCount;
	StageObjectSpawnList * stationaryCarsLists;       // 0x94
	UINT                   stationaryCarsListCount;
	PeoplePathList *       pedestrianLists;           // 0x9C
	UINT                   pedestrianListCount;
	TalkCharacter *        talkCharacters;            // 0xA4
	UINT                   talkCharacterCount;
	GraffitiSoul *         graffitiSouls;             // 0xAC
	UINT                   graffitiSoulCount;
	ChallengeSteps *       challengeRegionLists;      // 0xB4
	UINT                   challengeRegionListCount;
	void *                 unused_0xBC;               // 0xBC
	UINT                   unused_0xC0;
	ExitNameRegionSource * exitNameRegions;           // 0xC4
	UINT                   exitNameRegionCount;
	RacePathSource *       racePathLists;             // 0xCC
	UINT                   racePathListCount;
	CameraRegionSource *   cameraRegions;             // 0xD4
	UINT                   cameraRegionCount;
	Route *                playerPaths;               // 0xDC
	UINT                   playerPathCount;
	PlayerStart **         recordings;                // 0xE4
	UINT                   recordingCount;
	MapObject *            mapObjects;                // 0xEC
	UINT                   mapObjectCount;
	DeathWarpSource *      deathWarps;                // 0xF4
	UINT                   deathWarpCount;
	CopSpawnData *         copSpawnCameras;           // 0xFC
	UINT                   copSpawnCameraCount;
	MissionBinFlagList *   flagLists;                 // 0x104
	UINT                   flagListCount;
	MysteryTapePlacement * mysteryTapes;              // 0x10C
	UINT                   mysteryTapeCount;
	BinDeathBall *         deathBalls;                // 0x114
	UINT                   deathBallCount;
	CharPreviewList *      characterPreviewLists;     // 0x11C
	UINT                   characterPreviewListCount;
	BYTE                   pad_0x124[0x174 - 0x124];
	CmdList                immediateCmds;             // 0x174
	CmdList                listenerCmds;              // 0x17C
	CmdList                nonblockingCmds;           // 0x184
	CmdList                blockingCmds;              // 0x18C
	MissionExit *          missionExits;              // 0x194
	UINT                   missionExitCount;
	BYTE                   playerItemWeights[0x21C - 0x19C];
	UINT                   totalTags;                 // 0x21C
};

// An entry of MissionBin::missionExits
struct MissionExit {
	int    opcode;     // eCMD, from CMD_INSTANTEXIT on
	CmdArg args[16];
};

// A car set that the mission has made (CStageObjectManager::AddCarSet)
struct MissionCarSet {
	eACTID                 actID;
	int                    key;
	MissionCarSet *   next;
	MissionCarSet * * ptrToNextOfPrev;
};

// The actions made for one of the bin's lists
struct ActIdList {
	eACTID * items;
	UINT     count;
};

#include "MissionStats.hpp"

// What Professor K comments on (CMission::profKModeSettings): [0], about the first player's side
enum ePROFKFIRST {
	ePROFKFIRST_FLAGTAKEN    = 1 <<  0,
	ePROFKFIRST_BALLTAKEN    = 1 <<  1,
	ePROFKFIRST_BALLONGROUND = 1 <<  2,
	ePROFKFIRST_PLAYEROUT    = 1 <<  3,
	ePROFKFIRST_TWOLEFT      = 1 <<  4,
	ePROFKFIRST_FLAGSTRAIL   = 1 <<  5,
	ePROFKFIRST_RACETRAIL    = 1 <<  6,
	ePROFKFIRST_FLAGSLEAD    = 1 <<  7,
	ePROFKFIRST_RACELEAD     = 1 <<  8,
	ePROFKFIRST_AREADONE     = 1 <<  9
};

// [1], about what the first player does
enum ePROFKPLAYER {
	ePROFKPLAYER_COMBO        = 1 <<  0,
	ePROFKPLAYER_GRINDCOMBO   = 1 <<  1,
	ePROFKPLAYER_GOODJOB      = 1 <<  2,
	ePROFKPLAYER_LONGIDLE     = 1 <<  3,
	ePROFKPLAYER_LOWSTAMINA   = 1 <<  4,
	ePROFKPLAYER_BURNS        = 1 <<  5,
	ePROFKPLAYER_DROWNS       = 1 <<  6,
	ePROFKPLAYER_PIT          = 1 <<  7,
	ePROFKPLAYER_GRAFFITISOUL = 1 <<  8,
	ePROFKPLAYER_NOTFINISHED  = 1 <<  9
};

// [3], about whoever it is
enum ePROFKANYONE {
	ePROFKANYONE_FLAGTAKEN    = 1 <<  0,
	ePROFKANYONE_BALLTAKEN    = 1 <<  1,
	ePROFKANYONE_BALLONGROUND = 1 <<  2,
	ePROFKANYONE_PLAYEROUT    = 1 <<  3,
	ePROFKANYONE_TWOLEFT      = 1 <<  4,
	ePROFKANYONE_LASTMINUTE   = 1 <<  5,
	ePROFKANYONE_TAGSLEAD     = 1 <<  6,
	ePROFKANYONE_FLAGSLEAD    = 1 <<  7,
	ePROFKANYONE_RACELEAD     = 1 <<  8,
	ePROFKANYONE_TAGSTRAIL    = 1 <<  9,
	ePROFKANYONE_FLAGSTRAIL   = 1 << 10,
	ePROFKANYONE_RACETRAIL    = 1 << 11,
	ePROFKANYONE_FIRSTLAPOVER = 1 << 12,
	ePROFKANYONE_LASTLAP      = 1 << 13
};

// A mission: loads its files and runs its commands. In each frame the function of the state
// nextState is called.
struct CMission : CActBase {
	// What a text of a command does when it has ended (showTextSequencing and the two like it)
	enum {
		SEQUENCE_END,
		SEQUENCE_NEXT,       // the text of the next command follows
		SEQUENCE_WRITE_NEXT, // the same, once the command's flags are written
		SEQUENCE_WRITE_END,
		SEQUENCE_STOP        // of the next command: its text is not shown
	};

	BOOL   loadOnly;                           // 0x44
	UINT   setupProgress;                      // 0x48, 1 the bin is loaded, 2 the stage too, 3 all is made
	UINT   chapter;                            // 0x4C
	UINT   idDigits34;                         // 0x50
	UINT   nextIdDigits34;                     // 0x54
	UINT   missionId;                          // 0x58, chapter << 16 | idDigits34
	UINT   nextState;                          // 0x5C
	DWORD  unused_0x60;
	struct Resource * resources;               // 0x64
	UINT   resourceCnt;                        // 0x68
	UINT   resourcePendingIndex;               // 0x6C
	BOOL   resourceLoading;                    // 0x70, one of them is being read
	DWORD * portalsAllocated;                  // 0x74
	DWORD * planeRegionsAllocated;             // 0x78
	DWORD * boxRegionListsAllocated;           // 0x7C
	DWORD * exitNameRegionsAllocated;          // 0x80
	DWORD * racePathListsAllocated;            // 0x84
	DWORD * cameraRegionsAllocated;            // 0x88
	DWORD * deathWarpsAllocated;               // 0x8C
	DWORD * teleportersAllocated;              // 0x90
	DWORD * challengeRegionListsAllocated;     // 0x94
	D3DVECTOR endPositions[32];                // 0x98, by player slot
	ActIdList * enemyGroupListsAllocated; // 0x218, count is not used
	ActIdList * objectListsAllocated;      // 0x21C
	ActIdList * stationaryCarsListsAllocated; // 0x220
	DWORD * pickupListsAllocated;              // 0x224
	DWORD * graffitiSoulsAllocated;            // 0x228
	eACTID * tagListActIDs;                    // 0x22C
	DWORD * pedestrianListsAllocated;          // 0x230
	DWORD * mysteryTapesAllocated;             // 0x234
	BOOL   hasPendingLoaderCmd;                // 0x238
	UINT   pendingNonblockingCmdIndex;         // 0x23C
	MissionCarSet *  carSets;              // 0x240, the head of a list
	MissionCarSet ** carSetsTail;          // 0x244, the last entry's next, or carSets
	DWORD  showText1Active; // 0x248, a text of a blocking command is showing
	DWORD  showText1Ended; // 0x24C, it has ended and its sequencing step is due
	UINT   showText1PageFrames; // 0x250, frames a page stays; counts down on the last page
	UINT   showText1PageCountdown; // 0x254, frames left of the page; reloaded from showText1PageFrames
	Cmd *  currentShowText1; // 0x258
	UINT   showText1Sequencing; // 0x25C
	UINT   showText1Delay; // 0x260
	DWORD  transmissionActive; // 0x264, one is showing
	DWORD  transmissionEnded; // 0x268, it has ended and its sequencing step is due
	UINT   transmissionPageFrames; // 0x26C, frames a page stays; counts down on the last page
	UINT   transmissionPageCountdown; // 0x270, frames left of the page; reloaded from transmissionPageFrames
	Cmd *  currentShowTransmission; // 0x274
	UINT   transmissionSequencing; // 0x278
	UINT   transmissionDelay; // 0x27C
	DWORD  showTextActive; // 0x280, one is showing
	DWORD  showTextEnded; // 0x284, it has ended and its sequencing step is due
	UINT   showTextPageFrames; // 0x288, frames a page stays; counts down on the last page
	UINT   showTextPageCountdown; // 0x28C, frames left of the page; reloaded from showTextPageFrames
	Cmd *  currentShowText; // 0x290
	UINT   showTextSequencing;                 // 0x294
	DWORD  showTextDelay;           // 0x298
	int    choiceMade; // 0x29C, a choice was made in the window menu
	int    yesNoResponses[4];                  // 0x2A0
	UINT   nextImmediateCmdIndex;              // 0x2B0
	UINT   returnState;                        // 0x2B4
	PlayerStart perPlayer[32];                 // 0x2B8, by player slot
	PlayerStart victoryStarts[32];             // 0x938
	Cmd *  currentBlockingCmd;                 // 0xFB8
	UINT   frameCountdown;                       // 0xFBC
	DWORD  inputSkipFrames;                     // 0xFC0, frames left in which the pads are not read
	int    copSpawnViewActID;                  // 0xFC4
	eACTID childActID;                         // 0xFC8
	UINT   winningTeams[4];                        // 0xFCC
	UINT   winningTeamCount;                     // 0xFDC
	int    pendingWaitFrames;                  // 0xFE0
	Cmd *  pendingWaitCmd;                      // 0xFE4, the CMD_WAIT that is counted down
	DWORD  selectButtonPressed;                // 0xFE8, a button was pressed in the character select
	DWORD  selectFadeStarted;                  // 0xFEC, the character select is fading out
	DWORD  keepStage;                           // 0xFF0, the stage is not freed: the tutorial needs it
	UINT   profKModeSettings[4];               // 0xFF4, ePROFKFIRST, ePROFKPLAYER, none, ePROFKANYONE
	DWORD  profKClipsPlayed[4];                // 0x1004, the bits of profKModeSettings that are done
	int    lastFlagsLeft;                      // 0x1014, the flags left at the last pass
	int    lastBallTeam;                       // 0x1018, the team that carried the ball at the last pass
	DWORD  ballState;
	DWORD  deadCount;                          // 0x1020, how many players have died
	UINT   deadPlayers[4];                     // 0x1024, their slots, the first to die first
	BOOL   musicIs10;                           // 0x1034, the music of the command is the jingle 10
	DWORD  inputsSkipped;                      // 0x1038, SkipPlayerInputs ran this frame
	UINT   activeController;                   // 0x103C
	MissionBin *  bin;               // 0x1040
	eACTID *  talkCharactersAllocated;         // 0x1044
	DWORD  m_dwOnscreenTimerFrames;            // 0x1048
	UINT   stageId;                            // 0x104C
	void * stageFile;                          // 0x1050
	PauseOptions pauseOptions;             // 0x1054

	CMission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT chapter, UINT idDigits34, BOOL loadOnly);
	virtual ~CMission();
	virtual void Exec0Default();
	virtual void Exec0Event();
	virtual void Exec0CoveredPause();
	virtual void Exec0UncoveredPause();

	// The states: which row of the four tables runs
	enum {
		STATE_QUEUE_MISSION_BIN,
		STATE_WAIT_MISSION_BIN,
		STATE_WAIT_FOR_LAST_MISSION,   // a mission made ahead waits here until ~CMission of the one before sends it on
		STATE_QUEUE_MISSION_DAT,
		STATE_WAIT_MISSION_DAT,
		STATE_QUEUE_MARK,
		STATE_WAIT_MARK,
		STATE_READ_RESOURCE_LIST,
		STATE_LOAD_RESOURCES,
		STATE_QUEUE_STAGE1,
		STATE_WAIT_STAGE1,
		STATE_QUEUE_STAGE2,
		STATE_WAIT_STAGE2,
		STATE_WAIT_FOR_SETUP,   // until the manager calls setupFromBin
		STATE_RUN_IMMEDIATE_CMDS,
		STATE_RUN_CMDS,
		STATE_OPEN_WINDOW_MENU,
		STATE_WAIT_WINDOW_MENU_CHOICE,
		STATE_START_EVENT,
		STATE_END_EVENT,
		STATE_START_GAME_OVER_MUSIC,
		STATE_WAIT_GAME_OVER_MUSIC,
		STATE_SHOW_GAME_OVER_MENU,
		STATE_WAIT_GAME_OVER_CHOICE,
		STATE_SEND_TO_VICTORY_PLACE,
		STATE_WAIT_VICTORY_PLACE,
		STATE_START_VICTORY_MUSIC,
		STATE_WAIT_VICTORY_MUSIC,
		STATE_START_VICTORY_DANCE,
		STATE_END_VICTORY_DANCE,
		STATE_START_TALK_EVENT,
		STATE_WAIT_TALK_EVENT,
		STATE_PAUSE_FOR_RECONNECT,
		STATE_END_RECONNECT_PAUSE,
		STATE_SHOW_TEXT_WINDOW1,
		STATE_WAIT_TEXT_WINDOW1,
		STATE_START_YES_NO_CHOICE1,
		STATE_FINISH_YES_NO_CHOICE1,
		STATE_SHOW_TEXT_WINDOW0,
		STATE_WAIT_TEXT_WINDOW0,
		STATE_START_YES_NO_CHOICE0,
		STATE_FINISH_YES_NO_CHOICE0,
		STATE_SHOW_TEXT_WINDOW2,
		STATE_WAIT_TEXT_WINDOW2,
		STATE_START_YES_NO_CHOICE2,
		STATE_FINISH_YES_NO_CHOICE2,
		STATE_END_EFFECTS_STEP1,
		STATE_END_EFFECTS_STEP2,
		STATE_END_EFFECTS,
		STATE_EFFECTS_ENDED,   // nothing leaves this state
		STATE_START_RACE_RESULTS_DELAY,
		STATE_WAIT_RACE_RESULTS_DELAY,
		STATE_START_RACE_RESULTS_MUSIC,
		STATE_WAIT_RACE_RESULTS_MUSIC,
		STATE_SHOW_RACE_RESULTS,
		STATE_WAIT_RACE_RESULTS_ANSWER,
		STATE_MAKE_COP_SPAWN_VIEW,
		STATE_WAIT_COP_SPAWN_VIEW,
		STATE_FADE_TO_BLACK,
		STATE_LEAVE_AFTER_FADE,
		STATE_OPEN_MISSION_START_WINDOW,
		STATE_WAIT_MISSION_START_WINDOW,
		STATE_END_CHARACTER_SELECT,
		STATE_LEAVE_CHARACTER_SELECT,
		STATE_SHOW_ROBOY_MENU,
		STATE_LEAVE_BY_ROBOY_EXIT,
		STATE_RANK_BY_FLAGS,
		STATE_WAIT_FLAG_RESULTS_DELAY,
		STATE_START_FLAG_RESULTS_MUSIC,
		STATE_WAIT_FLAG_RESULTS_MUSIC,
		STATE_SHOW_FLAG_RESULTS,
		STATE_WAIT_FLAG_RESULTS_ANSWER,
		STATE_SEND_PLAYERS_ALONG_PATH,
		STATE_WAIT_BALL_RESULTS_DELAY,
		STATE_START_BALL_RESULTS_MUSIC,
		STATE_WAIT_BALL_RESULTS_MUSIC,
		STATE_SHOW_BALL_RESULTS,
		STATE_WAIT_BALL_RESULTS_ANSWER,
		STATE_START_BACK_TAG_RESULTS_MUSIC,
		STATE_WAIT_BACK_TAG_RESULTS_MUSIC,
		STATE_SHOW_BACK_TAG_RESULTS,
		STATE_WAIT_BACK_TAG_RESULTS_ANSWER,
		STATE_RANK_BY_TAGS,
		STATE_WAIT_TAG_RESULTS_DELAY,
		STATE_START_TAG_RESULTS_MUSIC,
		STATE_WAIT_TAG_RESULTS_MUSIC,
		STATE_SHOW_TAG_RESULTS,
		STATE_WAIT_TAG_RESULTS_ANSWER,
		STATE_START_TEST_RUN_MUSIC,
		STATE_WAIT_TEST_RUN_MUSIC,
		STATE_SHOW_TEST_RUN_CLEAR,
		STATE_END_TEST_RUN,
		STATE_WAIT_PLAYER_FREE,
		STATE_START_INSTANT_EXIT,
		STATE_END_INSTANT_EXIT,
		STATE_START_FADE_EXIT,
		STATE_END_FADE_EXIT,
		STATE_START_CUT_EXIT,
		STATE_END_CUT_EXIT,
		STATE_START_QUIT_EXIT,
		STATE_END_QUIT_EXIT,
		STATE_EXIT_NEXT_CHAPTER,
		STATE_END_FINAL_CHAPTER_EXIT,
		STATE_START_MENU_MISSION_EXIT,
		STATE_END_MENU_MISSION_EXIT,
		STATE_OPEN_UNCOVERED_PAUSE,
		STATE_WAIT_UNCOVERED_PAUSE_CLOSED,
		STATE_RESTART_MISSION,
		STATE_WAIT_RESTART,
		STATE_OPEN_PAUSE_MENU,
		STATE_WAIT_PAUSE_MENU,
		STATE_START_CAN_THROW,
		STATE_WAIT_CAN_THROW,
		STATE_START_CAN_FLIGHT,
		STATE_REGISTER_PLAYER_FILE,
		STATE_START_CAN_CATCH,
		STATE_WAIT_CAN_CATCH,
		STATE_RESTART_WITH_NEW_PLAYER,
		STATE_DELETE_WHEN_NEXT_MISSION_READY,
		STATE_NUM
	};

	// What each of the four Exec0 functions calls for a state; NULL for nothing
	typedef void (CMission::*StateMethod)();
	void Nop0Arg() { }   // what the tables hold for a state with nothing to do
	static StateMethod fMissionDefaultMethods[STATE_NUM];
	static StateMethod fMissionUncoveredPauseMethods[STATE_NUM];
	static StateMethod fMissionCoveredPauseMethods[STATE_NUM];
	static StateMethod fMissionEventMethods[STATE_NUM];

	UINT setupFromBin(BOOL loadBin); // returns setupProgress
	void WaitMssnBin();
	void WaitMssnDat();
	void ReadResourceList();
	void LoadResources();
	void WaitStage1();
	void StartEvent();
	void EndEvent();
	void ShowGameOverMenu();
	void StartVictoryDance();
	void StartTalkEvent();
	void WaitTalkEvent();
	void ShowRaceResults();
	void WaitCopSpawnView();
	void OpenMissionStartWindow();
	void ShowFlagResults();
	void WaitResultsAnswer();
	void SendPlayersAlongPath();
	void ShowBallResults();

	void ShowBackTagResults();
	void ShowTagResults();
	void StartInstantExit();
	void EndInstantExit();
	void StartFadeExit();
	void StartCutExit();
	void EndCutExit();
	void StartQuitExit();
	void EndQuitExit();
	void exitNextChapter();
	void StartMenuMissionExit();
	void EndFadeExit();
	void RestartMission();
	void WaitRestart();
	void StartCanThrow();
	void WaitCanThrow();
	void RegisterPlayerFile();
	void RestartWithNewPlayer();
	void DeleteWhenNextMssnReady();
	void LeaveByExit(UINT exitIndex);
	void AddCarToSet(int key, UINT flags, UINT carId, float startDistance, float speed);
	BOOL IsWinningTeam(UINT team);
	BOOL CheckLapsComplete(int lapCount, DWORD dwPathIndex);

	void QueueMssnBin();
	void QueueMssnDat();
	void QueueMark();
	void WaitMark();
	void QueueStage1();
	void QueueStage2();
	void WaitStage2();
	void OpenWindowMenu();
	void WaitWindowMenuChoice();
	void StartGameOverMusic();
	void WaitGameOverMusic();
	void WaitGameOverChoice();
	void SendToVictoryPlace();
	void WaitVictoryPlace();
	void StartVictoryMusic();
	void WaitVictoryMusic();
	void PauseForReconnect();
	void EndReconnectPause();
	void ShowTextWindow1();
	void WaitTextWindow1();
	void StartYesNoChoice1();
	void FinishYesNoChoice1();
	void ShowTextWindow0();
	void WaitTextWindow0();
	void StartYesNoChoice0();
	void FinishYesNoChoice0();
	void ShowTextWindow2();
	void WaitTextWindow2();
	void StartYesNoChoice2();
	void FinishYesNoChoice2();
	void EndEffectsStep1();
	void EndEffectsStep2();
	void EndEffects();
	void StartRaceResultsDelay();
	void WaitRaceResultsDelay();
	void StartRaceResultsMusic();
	void WaitRaceResultsMusic();
	void MakeCopSpawnView();
	void FadeToBlack();
	void WaitMissionStartWindow();
	void ShowRoboyMenu();
	void RankByFlags();
	void WaitFlagResultsDelay();
	void StartFlagResultsMusic();
	void WaitFlagResultsMusic();
	void WaitBallResultsDelay();
	void StartBallResultsMusic();
	void WaitBallResultsMusic();
	void StartBackTagResultsMusic();
	void WaitBackTagResultsMusic();
	void RankByTags();
	void WaitTagResultsDelay();
	void StartTagResultsMusic();
	void WaitTagResultsMusic();
	void StartTestRunMusic();
	void WaitTestRunMusic();
	void ShowTestRunClear();
	void WaitPlayerFree();
	void EndFinalChapterExit();
	void OpenUncoveredPause();
	void WaitUncoveredPauseClosed();
	void WaitCanCatch();
	void CreateStage();
	void RemoveCarSet(eACTID key);

	void RemoveAllCarSets();
	void UpdateScriptTexts();
	void SetGameFlags();
	void setPauseOptions(Cmd * args);
	void ShowDisc(Cmd * cmd);
	void HideDisc(Cmd * cmd);
	void ShowScreenElement(Cmd * cmd);
	void HideScreenElement(Cmd * cmd);
	void RankRace();
	UINT EveryoneLostOrDead();
	UINT CountTeams();
	void CollectTeams();
	void PlayVictoryDances();
	void FreeBinData();
	void FillMissionStats(MissionStats * out);
	int  IsProfKSettingOn(int index, UINT mask);
	void playProfKClipForPlayer(UINT clipID, UINT playerID, UINT flagsLeft);
	void playProfKClipForTeam(UINT clipID, int team, UINT flagsLeft);
	void SkipPlayerInputs();
	UINT CollectNearbyCharacters(ePLAYERCHARID * buf);
	void DeleteOtherPlayers();

	void UpdateProfKCommentary();

	void EndVictoryDance();
	void LeaveAfterFade();
	void EndCharacterSelect();
	void LeaveCharacterSelect();
	void LeaveByRoboyExit();
	void EndTestRun();
	void StartCanFlight();
	void StartCanCatch();
	void runListenerCmds(Cmd * cmds, UINT count);
	int  startBlockingCall();                                  // returns the opcode, or -1
	void SetStateForCmd(int opcode);
	void runNonblockingCmd(Cmd * cmds, UINT index);
	int  RunUntilBlockingCmd();                                // returns the opcode, or -1
	void runNonblockingCmds(Cmd * calls, UINT count);
	void RunImmediateCmds();
	void runNonblockingCmdsWithWait();
	void RunCmds();
	void OpenPauseMenu();
	void WaitPauseMenu();
};

// Makes the missions one after the other, or runs the title's demo or the key recorder
struct CMissionManager : CActBase {
	// The steps, after the functions that stepTable runs in them
	enum {
		STEP_LOAD_FIRST_MISSION,
		STEP_FINISH_MISSION_LOAD,
		STEP_LOAD_NEXT_MISSION,
		STEP_FINISH_NEXT_MISSION_LOAD,
		STEP_WAIT_OLD_MISSION_GONE,
		STEP_WAIT_NEXT_MISSION_LOAD,
		STEP_SWAP_IN_NEXT_MISSION,
		STEP_RUN_MISSION,
		STEP_QUEUE_PRESSOR_TEXTURE,
		STEP_WAIT_PRESSOR_TEXTURE,
		STEP_START_KEY_RECORDER,
		STEP_RUN_KEY_RECORDER_MENU,
		STEP_CREATE_KEY_RECORDER_MISSION,
		STEP_FINISH_KEY_RECORDER_MISSION,
		STEP_START_KEY_RECORDER_MISSION,
		STEP_WAIT_KEY_RECORDER_MISSION_END,
		STEP_PREPARE_KEY_SAVE,
		STEP_RUN_KEY_SAVE,
		STEP_QUEUE_TITLE_FILE,
		STEP_START_TITLE_DEMO,
		STEP_END_TITLE_DEMO,
		STEP_NUM
	};

	UINT   step;                  // 0x44
	BOOL   titleFileLoaded;       // 0x48
	BOOL   resetPlayerGlobals;      // 0x4C
	DWORD  missionActID;          // 0x50
	UINT   highlightedPlayer;     // 0x54
	UINT   decrementHeldFrames;   // 0x58, frames that left has been held
	UINT   incrementHeldFrames;   // 0x5C, frames that right has been held
	UINT   keyStringIndices[4];   // 0x60
	UINT   keyNumbers[4];         // 0x70, NN of D:\KeyNN.dat, 0 for none
	DWORD  keyRecorded[4];        // 0x80
	void * playerBlocks[4];       // 0x90, the start of each player, with the pad's record behind it
	DWORD  keyRecordSizes[4];     // 0xA0, the bytes of each record

	virtual ~CMissionManager();
	void Exec0Default();
	void DrawListDefault(unsigned);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }

	CMissionManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

// The camera on the chosen character
struct CSelectedCharCamera : CDrawBase {
	DWORD cameraActive;
	float cameraFrame;

	CSelectedCharCamera(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CSelectedCharCamera();
	void Exec0Default();
	void DrawListDefault(unsigned phase);
};

// A character that is shown once it is unlocked: in the character select, or around a player that is placed
struct CharPreview {
	DWORD charId;       // 0x00
	int   kind;         // 0x04, 0: a talk character, 1: a player that follows a path
	DWORD talkCharIndex; // 0x08
	DWORD pathIndex;    // 0x0C, in MissionBin::playerPaths
	int   coordIndex;   // 0x10, in MissionBin::coordinates, below 0 for none
	DWORD talkEvent;    // 0x14
	DWORD pad_0x18[2];
};
struct CharPreviewList {
	CharPreview * previews;
	UINT          count;
};

// The character select: a preview for the highlighted character and one on each side of it
struct CCharacterSelect : CActBase {
	enum {
		LOAD_IDLE,  // until another character is highlighted
		LOAD_START,
		LOAD_NEXT,
		LOAD_WAIT   // for the file
	};

	CharPreviewList *        charPreviews;
	Coordinates *            coords;        // 0x48
	Route *                  playerPaths[3]; // 0x4C, by the pathIndices of the slot
	PlayerStart   perPlayer[32];            // 0x58, by player slot
	D3DVECTOR                endPos[32];    // 0x6D8
	UINT                     loadStep;     // LOAD_
	UINT                     highlightedSlot; // 0x85C
	UINT                     pendingIndex;
	UINT                     pendingChars[9]; // 0x864, the characters still to be loaded
	UINT                     pendingCount;  // 0x888

	UINT *                   previewIndices; // 0x88C
	UINT                     charCount;     // 0x890
	int *                    playerSlots;             // 0x894
	int *                    nextPlayerSlots;         // 0x898
	int *                    pathIndices;             // 0x89C

	CCharacterSelect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CharPreviewList * charPreviewList, Coordinates * coords, Route * playerPaths1, Route * playerPaths2, Route * playerPaths3);
	virtual ~CCharacterSelect();
	virtual void Exec0Default();
	UINT FindSelectedSlot();
	int  AssignFreeSlot(int preview);
	BOOL IsCharResourcesLoaded(int slot);
	UINT CollectPendingChars(int slot);
	void FreeCharsOutsideWindow(int slot);
	int  IsSelectedAnimationDone();
	void RebuildSlotTables(int slot);
	void PlaceSelectedPlayer(int entry);
};

// The small view of the highlighted character, drawn into a texture
struct CharPreviewTexture : CDrawBase {
	DWORD    cameraActive;
	void *   lpMiscFile; // 0x9C
	float    cameraFrame;
	unsigned fromActMan; // 0xA4

	CharPreviewTexture(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CharPreviewTexture();
	void Exec0Default();
	void DrawListDefault(unsigned phase);
};

// The large view of the highlighted character
struct CharPreviewView : CDrawBase {
	DWORD    cameraActive;
	void *   lpMiscFile; // 0x9C
	float    cameraFrame;

	CharPreviewView(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CharPreviewView();
	void Exec0Default();
	void Exec1Default();
	void DrawListDefault(unsigned phase);
};

// The can that the player has thrown
struct CThrownCan : CActBase {
	D3DVECTOR                velocity;     // 0x44, a frame
	int                      spin[3];      // 0x50
	int                      angles[3];    // 0x5C
	CModel * can;           // 0x68
	D3DVECTOR                position;     // 0x6C
	CThrownCan(CActBase * lpParent, eACTID ActID, eACTFLAG Flags,
	                     D3DVECTOR * startPos, D3DVECTOR * startVelocity, int * startAngles);
	virtual ~CThrownCan();
	void Exec0Event();
	void DrawListEvent(unsigned phase);
};

struct CCanThrowCamera : CDrawBase {
	DWORD cameraActive;

	CCanThrowCamera(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CCanThrowCamera();
	void DrawListEvent(unsigned phase);
};

struct CPlayerStandIn;

struct CCanThrow : CActBase {
	enum {
		STATE_BEGIN,
		STATE_WINDUP,
		STATE_THROW
	};

	UINT              state;
	CPlayerStandIn *    standIn;
	eACTID            childActID;  // CThrownCan
	D3DVECTOR *       pos;       // 0x50
	int *             rotation;  // 0x54

	CCanThrow(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags, D3DVECTOR * pos, int * rotation);
	virtual ~CCanThrow();
	void Exec0Event();
};

// The can in flight, while the new character is loaded
struct CCanFlight : CActBase {
	float                     speed;     // 0x44, upwards
	CModel * can;         // 0x48
	D3DVECTOR                 position;  // 0x4C
	int                       angles[3]; // 0x58
	int                       spin[3];   // 0x64
	float                     height;    // 0x70

	CCanFlight(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags, D3DVECTOR * pos, int * angles);
	virtual ~CCanFlight();
	void Exec0Event();
	void DrawListEvent(unsigned phase);
};

// The camera on the can in flight
struct CCanFlightCamera : CDrawBase {
	void * miscFile; // 0x98, the camera's path
	float  frame;    // 0x9C

	CCanFlightCamera(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CCanFlightCamera();
	void Exec1Event();
	void DrawListEvent(unsigned phase);
};

struct CCanCatch : CActBase {
	enum {
		STATE_BEGIN,
		STATE_WAIT_FOR_CAN,
		STATE_CATCH
	};

	DWORD          state;
	CPlayerStandIn * standIn;
	eACTID         childActID;  // CFallingCan
	D3DVECTOR *    pos;       // 0x50
	int *          rotation;  // 0x54

	CCanCatch(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * pos, int * rotation);
	virtual ~CCanCatch();
	void Exec0Event();
};

// The can that comes down to the new character
struct CFallingCan : CActBase {
	D3DVECTOR                 start;       // 0x44
	D3DVECTOR                 target;      // 0x50, where it goes without a player
	float                     t;           // 0x5C, frames flown
	float                     duration;    // 0x60
	int                       spin[3];     // 0x64
	int                       angles[3];   // 0x70
	CModel * can;           // 0x7C
	D3DVECTOR                 position;    // 0x80

	CFallingCan(CActBase * lpParent, eACTID ActID, eACTFLAG Flags,
	                     D3DVECTOR * startPos, D3DVECTOR * parentPos, int * rotation);
	virtual ~CFallingCan();
	void Exec0Event();
	void DrawListEvent(unsigned phase);
};

struct CCanCatchCamera : CDrawBase {
	DWORD cameraActive;

	CCanCatchCamera(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CCanCatchCamera();
	void Exec1Event();
	void DrawListEvent(unsigned phase);
};


namespace missionSteps {
	void __fastcall loadFirstMission(CMissionManager * manager);
	void __fastcall finishMissionLoad(CMissionManager * manager);
	void __fastcall loadNextMission(CMissionManager * manager);
	void __fastcall waitOldMissionGone(CMissionManager * manager);
	void __fastcall waitNextMissionLoad(CMissionManager * manager);
	void __fastcall swapInNextMission(CMissionManager * manager);
	void __fastcall runMission(CMissionManager * manager);
	void __fastcall queuePressorTexture(CMissionManager * manager);
	void __fastcall waitPressorTexture(CMissionManager * manager);
	void __fastcall startKeyRecorder(CMissionManager * manager);
	void __fastcall runKeyRecorderMenu(CMissionManager * manager);
	void __fastcall createKeyRecorderMission(CMissionManager * manager);
	void __fastcall finishKeyRecorderMission(CMissionManager * manager);
	void __fastcall startKeyRecorderMission(CMissionManager * manager);
	void __fastcall waitKeyRecorderMissionEnd(CMissionManager * manager);
	void __fastcall prepareKeySave(CMissionManager * manager);
	void __fastcall runKeySave(CMissionManager * manager);
	void __fastcall queueTitleFile(CMissionManager * manager);
	void __fastcall startTitleDemo(CMissionManager * manager);
	void __fastcall endTitleDemo(CMissionManager * manager);
}

#include "../../MUSASHI/CQuadBatch.hpp"

void ResetPlayerGlobals();
void FillPauseSummary(struct MissionStats * out);
void SetStageAnimGroup(int animGroup);
int TextureKeyForKind(int kind);
UINT GetMissionEffects();
void resolveMissionBinPtrs(MissionBin * mssn);
// Whether Professor K remarks on this: a bit of CMission::profKModeSettings
BOOL testProfKMode(UINT index, UINT mask);
BOOL IsMissionLoaded();
void MissionCreate(UINT chapter, UINT idDigits34, BOOL loadOnly);
BOOL setupMssnFromBin(BOOL loadBin);

#endif

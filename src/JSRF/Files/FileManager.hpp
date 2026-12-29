/* JSRF Decompilation: JSRF/Files/FileManager.hpp
FileManager, which reads the files of the game and holds them, and the records of the mission and Misc files.
Its other files are declared in the headers that include this one.
*/

#ifndef FILEMANAGER_HPP
#define FILEMANAGER_HPP

#include "../Event/Action.hpp"
#include "../Hud/Timer.hpp" // CModel
#include "MotionFile.hpp"
#include "MissionDatFile.hpp"
#include "LoadedFiles.hpp"
#include "EnemyFile.hpp"
#include "CCacheBuilder.hpp" // SCacheTable
#include "../Core/CBatchBuffer.hpp" // CBatchBuffer, BatchDrawRecord (after CLensFlare.hpp, see the note there)
#include <xtl.h>
#include "Language.hpp"
#include "Files.hpp"
#include "../Mission/CGizaModel.hpp"
#include "../Mission/CMission.hpp" // MissionBin

struct EventData;

// Mission files ///////////////////////////////////////////////////////////////

// A mission file read by FileManager
struct LoadedMissionBin {
	UINT                id;
	MissionBin *        buf;
	LoadedMissionBin ** ptrToNextOfPrev;
	LoadedMissionBin *  next;
};

// The mission data read by FileManager::readMissionDat: two tables with one entry per tag of the mission
struct LoadedMissionDat {
	UINT                    id;               // 0x00
	LoadedMissionDat ** ptrToNextOfPrev;  // 0x04
	LoadedMissionDat *  next;             // 0x08
	MissionDatRecordHead ** recordHeads;      // 0x0C, 0x50-byte copies of the records
	BatchDrawRecord **      drawRecords;      // 0x10, a BatchDrawRecord for each
	UINT                    count;            // 0x14, from the mission file
};

void resolveMissionBinPtrs(MissionBin * mssn);


// Texture stage key for a draw kind: 0x100 for 0, 0x101 for 1, else -1
int TextureKeyForKind(int kind);

// Misc files //////////////////////////////////////////////////////////////////

// The Misc table (FileManager::miscFiles), built by readMisc: the motions are in Misc.bin, the
// rest is made from Misc.dat.
struct MiscFiles {
	FileSection * fileBuf;       // 0x00, Misc.bin, freed with the table
	DWORD        textureKeysFirst[3]; // 0x04, texture keys
	DWORD        textures[10];  // 0x10, texture keys
	UINT         textureCount;  // 0x38
	UINT *       partTextures[18];  // 0x3C, the third section, by model
	CModel *   models[18];      // 0x84
	UINT *       gizaPartTextures[1]; // 0xCC, the fifth section
	CGizaModel * gizaModels[1];              // 0xD0
	UINT *       shadowPartTextures[1]; // 0xD4, the seventh section
	CShadowModel * shadowModels[1];     // 0xD8
	Motion *     motions[9];       // 0xDC, relocated by RelocateMotion
	CameraAnim * cameraMotions[5];  // 0x100, relocated by RelocateCameraMotion
};

// FileManager /////////////////////////////////////////////////////////////////

struct FileManager;
struct LoadedCharacter;
struct LoadedSharedAnims;
// The entries of the five tables by file type: fileInitializers, fileReaders, fileCheckers, fileGetters, fileFreers
typedef BOOL   (FileManager::*FileInitializer)(UINT id);
typedef BOOL   (FileManager::*FileReader)();
typedef BOOL   (FileManager::*FileChecker)(UINT id);
typedef void * (FileManager::*FileGetter)(UINT id, UINT y, UINT z);
typedef void   (FileManager::*FileFreer)(UINT id);

struct CarObject;
struct CharIconRecord;
struct FileSection;
struct FileSectionEntry;
struct GarageRecord;
struct LoadedCharacter;
struct LoadedSharedAnims;
struct MapRecord;
struct CModel;
struct SprNormFiles;
struct StageObjFile;
struct StagePtrs;
struct TalkEventNode;

// How a model of an enemy's file is made and drawn (EnemyReader::modelFlags); the names are those of eMODELFLAG
// and eMODELDRAW
enum eENEMYMODEL {
	eENEMYMODEL_SKINNED      = 1 <<  0,
	eENEMYMODEL_OUTLINED     = 1 <<  1,
	eENEMYMODEL_WHOLEONLY    = 1 <<  2,
	eENEMYMODEL_SHADOW       = 1 <<  3, // CShadowModel
	eENEMYMODEL_GIZA         = 1 <<  4, // CGizaModel
	eENEMYMODEL_LAYERED      = 1 <<  6, // CLayeredModel
	eENEMYMODEL_ONEMATRIX    = 1 <<  7, // a vertex moves with one matrix, without weights
	eENEMYMODEL_SCALED       = 1 <<  8,
	eENEMYMODEL_PLAIN        = 1 <<  9,
	eENEMYMODEL_TOON         = 1 << 10, // not tested: what is neither plain nor by material
	eENEMYMODEL_BYMATERIAL   = 1 << 11,
	eENEMYMODEL_LIT          = 1 << 12,
	eENEMYMODEL_PAINT        = 1 << 13, // CPaintModel
	eENEMYMODEL_CULLED       = 1 << 14,
	eENEMYMODEL_PLAINSHADERS = 1 << 15,
	eENEMYMODEL_STAGELIGHT   = 1 << 16  // eTEXTUREKIND_STAGE
};

// The enemy being read
struct EnemyReader {
	UINT   enemyId;       // 0x6F8
	UINT   state;         // 0x6FC, the read state (readEnemy); starts at 2 when g_EnemySoundFileMap has no sound effects for it, else 0
	void * file;          // 0x700, the file being read
	UINT * modelFlags;    // 0x704, eENEMYMODEL of each model
};

struct EventState {
	UINT       progress;            // 0x748, 4: the event is already loaded
	eLANGUAGE language;            // 0x74C
};

// The event being read; EventState has the state of the read and the language of the text
struct EventReader {
	UINT       eventId;             // 0xC04
	BOOL       reading;             // 0xC08, set when an event is started, cleared when it is read
};

// The six font textures of the game (g_fontFileNames) and the read of them
struct FontReader {
	DWORD  textures[6];     // 0x1598, texture handles
	UINT   state;           // 0x15B0, read state of readFont
	UINT   index;           // 0x15B4, the file being read
	void * file;            // 0x15B8
	BOOL   loaded;          // 0x15BC
	BOOL   freshLoad;       // 0x15C0, 1 when a load starts, 0 when the fonts were already loaded
	BOOL   soundLoaded;     // 0x15C4, the sound effects of the bank 8
};

// The list of the car objects and the read of one
struct CarObjectReader {
	CarObject *    list;     // 0x161C
	CarObject **   tail;     // 0x1620
	CarObject *    cur;      // 0x1624, the one being read
	UINT            id;       // 0x1628
	UINT            state;    // 0x162C
	DWORD           subState;         // 0x1630, only cleared by the constructor
	FileSection *   file;     // 0x1634, the .bin, then the .dat
	FileSection *   section;  // 0x1638
	FileSectionEntry * entry; // 0x163C, the next section of the file
	BOOL            pending;  // 0x1640, set by initCarObj, cleared when the read is over
};

// The list of garages and the read of one
struct GarageReader {
	GarageRecord *  list;             // 0x1724
	GarageRecord ** tail;             // 0x1728
	GarageRecord *  cur;              // 0x172C, the one being read
	UINT                id;               // 0x1730
	UINT                state;            // 0x1734
	DWORD               subState;         // 0x1738, only cleared by the constructor
	FileSection *       file;             // 0x173C, the .bin, then the .dat
	FileSection *       section;          // 0x1740
	FileSectionEntry *  entry;            // 0x1744, the next section of the file
	BOOL                pending;          // 0x1748, 0 once the garage is loaded
};

struct FileManager : CActBase {
	BOOL readPending; // 0x44
	UINT currentFileType; // 0x48, eFILETYPE of the file being read
	UINT currentFileId; // 0x4C
	BOOL pathFilePending; // 0x50, BeginReadFromPath started a read that FinishRead has not finished
	BOOL tempFileExists; // 0x54
	BOOL pathFileShouldBeCached; // 0x58
	void ** pathFileBuf; // 0x5C, where the file buffer goes
	HANDLE file; // 0x60
	OVERLAPPED pathFileOverlapped; // 0x64
	char pathFileName[260]; // 0x78, the D: path of the file
	UINT fileSize; // 0x17C
	UINT readAttempts; // 0x180, read attempts, cleared when a read starts
	BYTE pad_0x184[0x188 - 0x184];
	LARGE_INTEGER pathFilePerfCount; // 0x188
	LARGE_INTEGER queuePerfCount; // 0x190, when the file was queued
	LoadedMissionBin *       missionBins;                  // 0x198
	LoadedMissionBin **      ptrToNextOfLastMissionBin;    // 0x19C
	LoadedMissionBin *       pendingMissionBin;            // 0x1A0
	UINT                     nextMissionBinReadSwitch;     // 0x1A4
	UINT                     missionId;                    // 0x1A8
	LoadedMissionDat *   missionDats;                    // 0x1AC, the mission data read
	LoadedMissionDat **  missionDatsTail;                    // 0x1B0
	LoadedMissionDat *   missionDatReading;                    // 0x1B4, the one being read
	UINT                     missionDatState;                    // 0x1B8, its read state
	UINT                     missionDatId;                    // 0x1BC, its id
	MissionDatRecord *       missionDatFile;                    // 0x1C0, its file
	StagePtrs * stages; // 0x1C4
	StagePtrs ** stagesTail;               // 0x1C8
	StagePtrs * stagePending; // 0x1CC
	UINT stgBinLoadState; // 0x1D0
	UINT stageId; // 0x1D4
	FileSection * stageFileBuf; // 0x1D8
	UINT stageNextModelSet; // 0x1DC
	UINT stageModelSetEnd; // 0x1E0
	LoadedCharacter * characters; // 0x1E4
	LoadedCharacter ** ptrToNextOfLastCharacter; // 0x1E8
	LoadedCharacter * pendingCharacter; // 0x1EC
	LoadedSharedAnims * sharedAnims; // 0x1F0
	LoadedSharedAnims ** ptrToNextOfLastSharedAnims; // 0x1F4
	LoadedSharedAnims * pendingSharedAnims; // 0x1F8
	UINT playerSoundUsers[24]; // 0x1FC, by player
	UINT nextCurrentCharReadSwitch; // 0x25C
	UINT characterId; // 0x260
	BYTE pad_0x264[0x268 - 0x264];
	void * currentPlayerTempFileBuf; // 0x268
	UINT currentPlayerIndex; // 0x26C
	UINT currentPlayersReading; // 0x270, 1 while the current players are read
	UINT commonSoundUsers; // 0x274
	EnemyFile enemyRecords[24]; // 0x278, by enemy id
	EnemyReader enemyReader; // 0x6F8
	PeopleFile      peopleRecords[1];                 // 0x708, indexed by the people id
	UINT                     peopleId;                     // 0x738
	UINT                     peopleState;                  // 0x73C, read state
	FileSection *            peopleFile;                   // 0x740, the .dat
	void *                   peopleSound;                  // 0x744, the sound effect file
	EventState eventState; // 0x748
	FileSection * eventFileBuf; // 0x750
	FileSection * eventFiles[300]; // 0x754
	EventReader eventReader; // 0xC04
	EventData * events[300]; // 0xC0C
	DWORD eventLoaded[300]; // 0x10BC
	UINT talkEventState; // 0x156C
	BYTE pad_0x1570[0x1574 - 0x1570];
	DWORD unused_0x1574;   // 0x1574
	int talkEventId; // 0x1578
	DWORD unused_0x157C;           // 0x157C
	DWORD unused_0x1580;            // 0x1580
	TalkEventNode * talkEvents;      // 0x1584
	MiscFiles *          miscFiles;                   // the Misc files loaded
	MiscFiles *          miscFilesLoading;                   // the Misc files being loaded
	UINT                     miscReadState;                   // read state
	FileSection *            miscDat;                   // Misc.dat
	FontReader fonts; // 0x1598
	StageObjFile * stageObjList; // 0x15C8
	StageObjFile ** stageObjTail; // 0x15CC
	StageObjFile * stageObjPending; // 0x15D0
	UINT stageObjFileNumber; // 0x15D4
	UINT stageObjId; // 0x15D8
	UINT stageObjState; // 0x15DC
	UINT unused_0x15E0;           // 0x15E0
	FileSection * stageObjFileBuf; // 0x15E4
	FileSection * stageObjSection; // 0x15E8
	FileSectionEntry * stageObjEntry; // 0x15EC, the next section of the file
	FileSection * stageObjCurrentSection; // 0x15F0
	BYTE pad_0x15F4[0x15F8 - 0x15F4];
	BOOL stageObjPendingRead; // 0x15F8
	SprNormFiles * sprNormLoaded; // 0x15FC
	SprNormFiles * sprNormPending; // 0x1600
	UINT sprNormReadState; // 0x1604
	BYTE pad_0x1608[0x160C - 0x1608];
	FileSection * sprNormFileBuf; // 0x160C
	FileSection * sprNormSection; // 0x1610, the section being built
	FileSectionEntry * sprNormNextSection; // 0x1614, its entry in the file
	BOOL sprNormReadPending; // 0x1618
	CarObjectReader carObjects; // 0x161C
	BYTE pad_0x1644[0x1658 - 0x1644];
	CharIconRecord * icons; // 0x1658
	CharIconRecord ** ptrToNextOfLastIcon; // 0x165C
	CharIconRecord * pendingIcon; // 0x1660
	UINT iconId; // 0x1664, the icon asked for; the player index while reading the current players
	UINT iconReadState; // 0x1668
	DWORD unused_0x166C;   // 0x166C
	FileSection * iconFileBuf; // 0x1670, D:\Media\Disp\charicon\charNN.dat
	FileSection * iconSection; // 0x1674, the section being built
	FileSectionEntry * iconNextSection; // 0x1678, its entry in the file
	BOOL iconReadPending; // 0x167C
	MapRecord * mapList; // 0x1680
	MapRecord ** mapTail; // 0x1684
	MapRecord * mapPending; // 0x1688
	UINT mapId; // 0x168C
	UINT mapState; // 0x1690
	DWORD unused_0x1694;      // 0x1694
	FileSection * mapFile; // 0x1698
	FileSection * mapSection; // 0x169C
	FileSectionEntry * mapNextSection; // 0x16A0
	FileSection * mapCurrentSection; // 0x16A4
	DWORD unused_0x16A8;    // 0x16A8
	BOOL mapReadPending; // 0x16AC
	UINT effectState; // 0x16B0, read state of readEffect
	FileSection * effectFileBuf; // 0x16B4
	DWORD effectId; // 0x16B8
	DWORD unused_0x16BC;        // 0x16BC
	DWORD effectQueued[25]; // 0x16C0
	GarageReader garages; // 0x1724
	TitleFile title; // 0x174C
	UINT titleState; // 0x1774
	FileSection * titleDat; // 0x1778
	LoadedDemo playdemo; // 0x177C, playdemoNN.dat
	EndingFile ending; // 0x179C
	UINT endingState; // 0x17B8
	DWORD unused_0x17BC;
	LoadedDemo endingDemo; // 0x17C0, playdemo01.dat
	DWORD logoTextures[2]; // 0x17E0
	UINT logoTexCount; // 0x17E8
	UINT logoState; // 0x17EC
	FileSection * logoFile; // 0x17F0
	ProgressFile progress; // 0x17F4
	UINT progressReadStatus; // 0x1808
	FileSection * progressBuf; // 0x180C, A:\Media\Progress\Progress.dat
	MarkFile mark; // 0x1810
	UINT                     markReadState;                // 0x1850
	FileSection *            listDat;                      // 0x1854
	FileSection *            modelDat;                     // 0x1858
	FileSection *            wallDat;                      // 0x185C
	FileSection *            keyboard1Dat;                 // 0x1860
	FileSection *            font1Dat;                     // 0x1864
	FileSection *            texDat;                       // 0x1868
	FileSection *            motionDat;                    // 0x186C
	FileSection *            cameraDat;                    // 0x1870
	IndexedFile markTex; // 0x1874
	UINT markTexState; // 0x1880
	BYTE pad_0x1884[0x1888 - 0x1884];
	TagImageFile tagImage; // 0x1888
	UINT                     tagGangOrPlayer;              // 0x1894
	UINT                     tagSize;                      // 0x1898
	UINT                     tagReadState;
	UINT                     tagGangCount;                   // the number of players or gangs
	UINT                     tagFallbackUsed;
	UINT                     returnChapterNo;              // 0x18A8
	IndexedFile markDefault; // 0x18AC
	UINT                     markDefaultState;                   // its read state
	BYTE pad_0x18BC[0x18C0 - 0x18BC];
	IndexedFile file27; // 0x18C0, the file types 27 and 28 have no reader: these stay zero
	BYTE pad_0x18CC[0x18DC - 0x18CC];
	IndexedFile file28; // 0x18DC
	BYTE pad_0x18E8[0x18F4 - 0x18E8];
	BOOL cacheTableEntryReadDone; // 0x18F4
	UINT cacheTableEntryReadState; // 0x18F8
	void * cacheTableEntryBuf; // 0x18FC
	SCacheTable * cacheTableFileBuf; // 0x1900
	UINT cacheTableReadState; // 0x1904, read state of readCacheTable
	int cacheTableId; // 0x1908
	BOOL cacheTableRead; // 0x190C
	SCacheTable * dmCacheTableBuffer; // 0x1910
	UINT dmCacheTableReadState; // 0x1914, read state of readDmCacheTable
	int dmCacheTableId; // 0x1918
	BOOL dmCacheTableRead; // 0x191C, dmCacheTableBuffer read
	FileManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~FileManager();
	virtual void Exec0Default();
	virtual void Exec0Event()          { this->Exec0Default(); }
	virtual void Exec0CoveredPause()   { this->Exec0Default(); }
	virtual void Exec0FreezeCam()      { this->Exec0Default(); }

	BOOL readEmptyFile() { return FALSE; }   // what the table holds for a file type with nothing to read
	void Nop1Arg(UINT type) { }
	static FileInitializer fileInitializers[33];
	static FileReader      fileReaders[33];
	static FileChecker     fileCheckers[33];
	static FileGetter      fileGetters[33];
	static FileFreer       fileFreers[33];

	BOOL QueueFile(eFILETYPE FileType, UINT dwFileId);
	BOOL BeginReadFromPath(char * filePath, void ** buf);
	BOOL FinishRead();
	void AbandonRead();
	BOOL CacheCreateDirectory(char * lpcPath);

	BOOL readCacheTableEntry();
	BOOL checkCacheTableEntry(char * id);
	void * getCacheTableEntry(char * id, UINT y, UINT z);
	BOOL initCacheTableEntry(char * path);
	void freeCacheTableEntry(UINT id);
	BOOL readCacheTable();
	BOOL checkCacheTable(int id);
	SCacheTable * getCacheTable(int id, UINT y, UINT z);
	BOOL readDmCacheTable();
	void SetupEffectDirectories();

	// The cache tables, the car objects, the ending and the enemies
	BOOL checkDmCacheTable(UINT id);
	SCacheTable * getDmCacheTable(UINT id, UINT y, UINT z);
	BOOL initCacheTable(int id);
	void freeCacheTable(UINT id);
	BOOL initDmCacheTable(int id);
	void freeDmCacheTable(int id);
	BOOL initCarObj(UINT id);
	BOOL checkCarObj(UINT id);
	void * getCarObj(UINT id, UINT y, UINT z);
	BOOL readCarObj();
	void freeCarObj(UINT id);
	BOOL initEnding(UINT id);
	BOOL checkEnding(UINT id);
	void * getEnding(UINT id, UINT y, UINT z);
	void MakeEndingTextures(FileSection * file);
	void KeepEndingPlayDemo(DemoFile * file);
	BOOL readEnding();
	void freeEnding(UINT id);
	BOOL initEnemy(UINT id);
	BOOL checkEnemy(UINT id);
	void * getEnemy(UINT id, UINT y, UINT z);
	void ParseEnemyBin(FileSection * file);
	void ParseEnemyDat(FileSection * file);

	// The graffiti files; readMark hands each file to its loader
	BOOL readMarkDefault();
	BOOL readMarkPressOrTex();
	BOOL initMarkPressOrTex(UINT id);
	BOOL ReadCustomTagFile(UINT id);
	BOOL WriteCombinedImage();
	BOOL WriteCombinedXlImage();
	BOOL WriteTagTexture(UINT index);
	void CopyTagToImage(UINT size, UINT gang);
	UINT checkMarkPressOrTex(UINT id);
	TagImageFile * getMarkPressOrTex(UINT id, UINT y, UINT z);
	BOOL initMark(UINT id);
	BOOL checkMark(UINT id);
	MarkFile * getMark(UINT id, UINT y, UINT z);
	void BuildListModels(FileSection * file);
	void SetListBins(FileSection * file);
	void BuildModels(FileSection * file);
	void SetModelBins(FileSection * file);
	void BuildWallModels(FileSection * file);
	void SetWallBins(FileSection * file);
	void BuildKeyboard1Models(FileSection * file);
	void SetKeyboard1Bins(FileSection * file);
	void SetKeyboard2Bins(FileSection * file);
	void BuildFont1Models(FileSection * file);
	void SetFont1Bins(FileSection * file);
	void ParseMarkTextures(FileSection * file);
	void SetMotionDat(FileSection * file);
	void SetCameraDat(FileSection * file);

	BOOL readMark();
	void freeMark(UINT id);
	BOOL initMisc(UINT id);
	BOOL checkMisc(UINT id);
	void * getMisc(UINT id, UINT y, UINT z);
	void ParseMiscBin(FileSection * file, MiscFiles * misc);
	void ParseMiscDat(FileSection * file, MiscFiles * misc);
	BOOL readMisc();
	void freeMisc(UINT id);
	BOOL initMissionBin(UINT id);
	BOOL readMissionBin();
	BOOL checkMissionBin(UINT missionId);
	MissionBin * getMissionBin(UINT id, int y, int z);
	BOOL initMissionDat(UINT id);
	BOOL checkMissionDat(UINT id);
	void * getMissionDat(UINT id, UINT y, UINT z);
	void freeMissionBin(UINT fileId);
	BOOL readMissionDat();
	void freeMissionDat(UINT id);
	BOOL initPeople(UINT id);
	BOOL checkPeople(UINT id);
	void * getPeople(UINT id, UINT y, UINT z);
	void ParsePeopleBin(FileSection * file);
	void ParsePeopleDat(FileSection * file);
	BOOL readPeople();
	void freePeople(UINT id);

	// Player files (PlayerFileLoaders.hpp declares the types)
	BOOL initCurrentPlayer(UINT id);
	BOOL checkCurrentPlayer(UINT id);
	BOOL initPlayer(UINT id);
	BOOL checkPlayer(UINT id);
	LoadedSharedAnims * GetLoadedSharedAnims(UINT id);
	void ParseSharedAnims(FileSection * file, LoadedSharedAnims * anims);
	void ParsePlayerBin(FileSection * file, LoadedCharacter * character);
	void ParsePlayerDat(FileSection * file, LoadedCharacter * character);
	BOOL readCurrentPlayer();
	void * getCurrentPlayer(UINT id, UINT y, UINT z);
	void freeCurrentPlayer(UINT id);
	BOOL readPlayer();

	// The rest of the player files, Progress, CharIcon, CurrentCharIcon and SprNorm
	void * getPlayer(UINT id, UINT y, UINT z);
	void freePlayer(UINT id);
	BOOL initEmptyFile(UINT id);
	BOOL CheckFile27(UINT id);
	IndexedFile * GetFile27(UINT id, UINT y, UINT z);
	BOOL CheckFile28(UINT id);
	IndexedFile * GetFile28(UINT id, UINT y, UINT z);
	BOOL initProgress(UINT id);
	BOOL checkProgress(UINT id);
	ProgressFile * getProgress(UINT id, UINT y, UINT z);
	void freeProgress(UINT id);
	void BuildProgressModels(FileSection * file);
	BOOL readProgress();
	BOOL initCharIcon(UINT id);
	BOOL checkCharIcon(UINT id);
	void * getCharIcon(UINT id, UINT y, UINT z);
	BOOL initCurrentCharIcon(UINT id);
	BOOL checkCurrentCharIcon(UINT id);
	CModel * getCurrentCharIcon(UINT id, UINT y, UINT z);
	BOOL readCharIcon();
	void freeCharIcon(UINT id);
	BOOL readCurrentCharIcon();
	void freeCurrentCharIcon(UINT id);
	BOOL initSprNorm(UINT id);
	BOOL checkSprNorm(UINT id);
	void * getSprNorm(UINT id, UINT y, UINT z);
	BOOL readSprNorm();

	// Enemy and event files (FileManagerEnemies.cpp, EventFiles.cpp)
	BOOL readEnemy();
	void freeEnemy(UINT id);
	void SetAkumuModelFlags();
	void SetArmModelFlags();
	void SetArmedModelFlags();
	void SetBarricadModelFlags();
	void SetBenzModelFlags();
	void SetEffectModelFlags();
	void SetFireModelFlags();
	void SetHarrierModelFlags();
	void SetHayashiModelFlags();
	void SetHeliModelFlags();
	void SetKeikanModelFlags();
	void SetKigurumiModelFlags();
	void SetLastStageModelFlags();
	void SetLightModelFlags();
	void SetManikinModelFlags();
	void SetNoiseModelFlags();
	void SetPatcarModelFlags();
	void SetRoboModelFlags();
	void SetSwitchModelFlags();
	void SetTankModelFlags();
	void SetTowerModelFlags();
	void SetTrainModelFlags();
	void SetZakoModelFlags();
	void SetHorizontalNormals();
	BOOL initEvent(UINT id);
	BOOL checkEvent(UINT id);
	void * getEvent(UINT id, UINT y, UINT z);

	// Event, font and garage readers (EventFiles.cpp, FontGarageFiles.cpp)
	BOOL readEvent();
	void freeEvent(UINT id);
	BOOL initFont(UINT id);
	BOOL checkFont(UINT id);
	DWORD getFont(UINT id, UINT y, UINT z);
	BOOL readFont();
	void freeFont(UINT id);
	BOOL initGarage(UINT id);
	BOOL checkGarage(UINT id);
	void * getGarage(UINT id, UINT y, UINT z);
	BOOL readGarage();
	void freeGarage(UINT id);
	BOOL initMarkDefault(UINT id);
	BOOL checkMarkDefault(UINT id);
	IndexedFile * getMarkDefault(UINT id, UINT y, UINT z);
	void freeMarkDefault(UINT id);

	// Map, stage and effect file readers (MapStageLoaders.cpp).
	void freeSprNorm(UINT id);
	BOOL initMap(UINT id);
	BOOL checkMap(UINT id);
	void * getMap(UINT id, UINT y, UINT z);
	BOOL readMap();
	void freeMap(UINT id);
	BOOL initStage1(UINT stageId);
	BOOL checkStage1(UINT stageId);
	StageBin * getStage1(UINT stageId, UINT y, UINT z);
	BOOL initStage2(UINT stageId);
	BOOL checkStage2(UINT stageId);
	BOOL getStage2(UINT stageId, UINT y, UINT z);
	void freeStage2(UINT id);
	void makeStagePath(char * dst, char * suffix);
	BOOL readStage1();
	void freeStage1(char * path);
	BOOL readStage2();
	BOOL initEffect(UINT id);
	BOOL checkEffect(UINT id);
	void * getEffect(UINT id, UINT y, UINT z);

	// Effect and stage object files (EffectAndStageObjFiles.cpp)
	BOOL readEffect();
	void freeEffect(UINT id);
	BOOL initStageObj(UINT id);
	BOOL checkStageObj(UINT id);
	void * getStageObj(UINT kind, UINT y, UINT z);
	BOOL readStageObj();
	void freeStageObj(UINT id);
	BOOL initTalkEvent(UINT id);

	// Talk events, the Mark texture list, title and logo files
	BOOL readTalkEvent();
	BOOL checkTalkEvent(UINT id);
	TalkEventNode * getTalkEvent(UINT id, BOOL y, DWORD z);
	void freeTalkEvent(UINT id);
	BOOL initMarkTex(UINT index);
	DWORD checkMarkTex(DWORD id);
	IndexedFile * getMarkTex(DWORD id, DWORD y, DWORD z);
	BOOL readMarkTex();
	void freeMarkTex(DWORD id);
	BOOL initTitle(DWORD id);
	DWORD checkTitle(DWORD id);
	void * getTitle(UINT id, int kind, DWORD z);
	void MakeTitleBinTables(FileSection * file);
	void MakeTitleDatTables(FileSection * file);
	void KeepTitlePlayDemo(DemoFile * file);
	BOOL readTitle();
	void freeTitle(DWORD id);
	BOOL initLogo(DWORD id);
	BOOL checkLogo(DWORD id);
	void * getLogo(UINT id, DWORD y, DWORD z);
	void freeLogo(DWORD id);
	void MakeLogoTextures(FileSection * file);
	BOOL readLogo();
};

// People sound effects
char * makeSoundEffectFilepath(int id);
UINT AddWavInfo(UINT id, void * fileBuf);
BOOL ReleaseWavInfo(UINT id);

// Frees a buffer that VirtualAlloc made
void virtualFree(void * ptr);

#endif

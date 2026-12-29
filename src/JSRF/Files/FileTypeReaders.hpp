/* JSRF Decompilation: JSRF/Files/FileTypeReaders.hpp
The records the file type readers of FileTypeReaders.cpp build, and the headers
of the files they read.
*/

#ifndef FILETYPEREADERS_HPP
#define FILETYPEREADERS_HPP

#include "FileManager.hpp"

// CSysColiManager::RelocateTree (CollisionTreeNode * node, int offset) is declared in
// CSysColiManager.hpp, which does not compile together with the headers this one
// includes (it redefines ColliderSphere and ColliderSphereQuery of
// CPlayer.hpp and the query types of CLensFlare.hpp). readCarObj calls it from section 3 of the .bin.
struct CollisionTreeNode;
#include "../Stage/CSysTagManager.hpp" // TagData, RelocateTagRecord
#include "../Mission/CPaintModel.hpp" // CPaintModel, CLayeredModel

// A car object (D:\Media\StgObj\CarObj<id>.bin and .dat; 0x70 bytes, a list
// node of the car objects loaded). Each array is built from a section of the
// files: a table of one pointer per entry and its count.
struct CarObject {
	UINT          id;               // 0x00
	void **       tracks;           // 0x04, section 0 of the .bin
	UINT          trackCount;       // 0x08
	DWORD *       textures1;        // 0x0C, section 0 of the .dat: texture handles
	UINT          textures1Count;   // 0x10
	DWORD *       textures2;        // 0x14, section 1 of the .dat: texture handles
	UINT          textures2Count;   // 0x18
	void **       partTextures1;    // 0x1C, section 1 of the .bin
	UINT          partTextures1Count; // 0x20
	void **       partTextures2;    // 0x24, section 2 of the .bin
	UINT          partTextures2Count; // 0x28
	CModel **   models1;            // 0x2C, section 2 of the .dat: models, drawn with partTextures1[i]
	UINT          models1Count;     // 0x30
	CModel **   models2;            // 0x34, section 3 of the .dat: models, drawn with partTextures2[i]
	UINT          models2Count;     // 0x38
	void **       table4;           // 0x3C, the table FileGet kind 4 returns; the reader does not fill it
	UINT          table4Count;       // 0x40
	CollisionTreeNode ** colliders;     // 0x44, section 3 of the .bin, relocated by RelocateTree
	UINT          colliderCount;    // 0x48
	TagData **    tags;             // 0x4C, section 4 of the .bin, relocated by RelocateTagRecord
	UINT          tagCount;         // 0x50
	void **       recordTables;     // 0x54, section 5 of the .bin
	UINT          recordTableCount; // 0x58
	void **       boxParts;         // 0x5C, section 6 of the .bin
	UINT          boxPartCount;     // 0x60
	void *        dat;              // 0x64, the .dat file
	CarObject ** ptrToNextOfPrev;  // 0x68
	CarObject *  next;             // 0x6C
};

// An enemy record seen from FileManager + id * 0x30, as readEnemy addresses it
// Layout: stand-in (a pad of 0x278 bytes over FileManager, so that a record is reached from the reader's address)
struct EnemyRecordFrame {
	BYTE                  pad_0x00[0x278];
	EnemyFile             record;     // 0x278
};

// The start of an enemy model file (the header ParseEnemyDat reads)
struct EnemyModelFile {
	DWORD pad_0x00[4];
	UINT  texturesOffset;      // 0x10, a section of texture entries
	UINT  modelsOffsetOffset;  // 0x14, the offset of the offset of the models section
};

// Events //////////////////////////////////////////////////////////////////////

#include "../Event/EventData.hpp"
#include "../Event/EventMapping.hpp"
#include "Language.hpp"
struct FileSection * CopyEffectRecords(struct FileSection * file, struct EffectRecord * record);
void AssignEffectTextures(struct EffectRecord * records, struct FileSection * file);
void CreateEffectModels(struct EffectRecord * records, struct FileSection * file);
void BindEffectModels(struct EffectRecord * records, struct FileSection * file);
void BindEffectSprites(struct EffectRecord * records, struct FileSection * file);

// The initializers of the enemies (the table at 0x001EC370) set modelFlags to a flags table (one per enemy: the
// flags of each of its models, see ParseEnemyDat)
typedef void (FileManager::*EnemyInitializer)();
extern EnemyInitializer enemyInitializers[24];
extern int g_EnemySoundFileMap[24];
extern char * enemyFilenames[24];
extern int g_enemyEffectFiles[24];

// The files of the sound effects of an enemy, selected by g_enemyEffectFiles
char * EffectFilePath(int id, int kind);
void LoadEffects(int id, void ** buf);
void RetainEffectBin(int id, void ** buf);
void ReleaseEffects(int id);

// The font of the game /////////////////////////////////////////////////////

extern char * g_fontFileNames[1];
extern int g_eventDrawModesWithSecondMesh[5];
extern int g_eventDrawModesWithoutSecondMesh[5];

// Garage files ///////////////////////////////////////////////////////////////

// A garage (0x40 bytes, a list node): the textures, models and tables of
// D:\Media\Garage\Garage<language><id>.bin and .dat
struct GarageRecord {
	UINT                id;               // 0x00
	DWORD *             textures1;        // 0x04, .dat section 0
	UINT                textures1Count;   // 0x08
	DWORD *             textures2;        // 0x0C, .dat section 1
	UINT                textures2Count;   // 0x10
	void **             partTextures;     // 0x14, .bin section 0, by model
	UINT                partTexturesCount; // 0x18
	CModel **         models;             // 0x1C, .dat section 2
	UINT                modelCount;       // 0x20
	Motion **           animations;       // 0x24, .bin section 1, relocated by RelocateMotion
	UINT                animationCount;   // 0x28
	void **             tables;           // 0x2C, .bin section 2
	UINT                tableCount;       // 0x30
	void *              file;             // 0x34, the .bin
	GarageRecord ** ptrToNextOfPrev;  // 0x38
	GarageRecord *  next;             // 0x3C
};

#endif

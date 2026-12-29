/* JSRF Decompilation: JSRF/Files/EffectAndStageObjFiles.hpp
The records of the effect files and of the stage object files.
*/
#ifndef EFFECTANDSTAGEOBJFILES_HPP
#define EFFECTANDSTAGEOBJFILES_HPP
#include "FileManager.hpp"
#include "../Effect/ParticleParams.hpp"

// The steps of readEffect, in effectState
enum eREADEFFECTPROGRESS {
	eREADEFFECTPROGRESS_READCOMMONDAT,
	eREADEFFECTPROGRESS_PARSECOMMONDAT,
	eREADEFFECTPROGRESS_READCOMMONBIN,
	eREADEFFECTPROGRESS_PARSECOMMONBIN,
	eREADEFFECTPROGRESS_READDAT,
	eREADEFFECTPROGRESS_PARSEDAT,
	eREADEFFECTPROGRESS_READBIN,
	eREADEFFECTPROGRESS_PARSEBIN,
	eREADEFFECTPROGRESS_READSOUND,
	eREADEFFECTPROGRESS_PARSESOUND,
	eREADEFFECTPROGRESS_DONE           = 0xE
};

struct EffectFileState {
	DWORD textures[2];
	FileSection * file; // the .bin
	BOOL loaded;
};
// The records of an effect, linked by ParticleParams::next
struct EffectRecordList {
	ParticleParams * records;
	UINT             references; // files loaded that hold the effect
};
// EffectKind::flags
enum eEFFECTKINDFLAG {
	eEFFECTKINDFLAG_AGESUNSEEN = 1 <<  0, // goes on while it is not drawn
	eEFFECTKINDFLAG_CULLED     = 1 <<  1, // by a sphere of the radius
	eEFFECTKINDFLAG_ENDS       = 1 <<  2, // deletes itself with its last particle
	eEFFECTKINDFLAG_FREEZECAM  = 1 <<  3  // goes on in the freeze camera
};

struct EffectKind {
	int recordIndex;
	int secondRecordIndex;
	ParticleParams * settings;
	ParticleParams * endSettings;
	int unused_0x10;
	int * unused_0x14;
	float radius;     // of the sphere a system of the kind is culled by
	DWORD flags;      // eEFFECTKINDFLAG
	BYTE kind;
	BYTE pad_0x21[3];
	float scale;
};
extern EffectFileState g_effectFileStates[25];
extern EffectRecordList g_effectSharedRecords[137];
extern int * g_effectRecordIds[25];
extern char * g_effectPaths[26];
extern char g_effectPathBuffer[260];
extern int g_effectReadState;
extern EffectKind g_effectKinds[133];

UINT * CopyEffectRecords(UINT * filePos, ParticleParams * record);
void AssignEffectTextures(ParticleParams * records, FileSectionEntry * part);
void CreateEffectModels(ParticleParams * records, FileSectionEntry * part);
void BindEffectModels(ParticleParams * records, FileSectionEntry * part);
void BindEffectAnimations(ParticleParams * records, FileSectionEntry * part);

// The files of the sound effects of an enemy, selected by g_enemyEffectFiles
char * EffectFilePath(int id, int kind);
void LoadEffects(int id, FileSection ** buf);
void RetainEffectBin(int id, FileSection ** buf);
void __cdecl ReleaseEffects(int id);

// A stage object file (a node of FileManager::stageObjList): the tables built from the sections of
// D:\Media\StgObj\StgObj<n><m>.bin and .dat
struct StageObjFile {
	UINT          fileNumber;           // 0x00, of the file on the disc; several ids share one
	UINT          id;             // 0x04
	DWORD *       textures1;      // 0x08, .dat section 0: texture handles
	UINT          textures1Count; // 0x0C
	DWORD *       textures2;      // 0x10, .dat section 1: texture handles
	UINT          textures2Count; // 0x14
	UINT **       partTextures;   // 0x18, .bin section 0
	UINT          partTexturesCount; // 0x1C
	CModel **   models;           // 0x20, .dat section 2, drawn with partTextures[i]
	UINT          modelCount;     // 0x24
	Motion **     motions;        // 0x28, .bin section 1, relocated by RelocateMotion
	UINT          motionCount;    // 0x2C
	void **       collisionTrees; // 0x30, .bin section 2, relocated by RelocateTree
	UINT          collisionTreeCount; // 0x34
	void **       recordTables;   // 0x38, .bin section 3
	UINT          recordTableCount; // 0x3C
	void **       pathsAndChildren; // 0x40, .bin section 4, partly relocated by AddIfNonZero
	UINT          pathsAndChildrenCount; // 0x44
	void **       boxParts;       // 0x48, .bin section 5
	UINT          boxPartCount;   // 0x4C
	FileSection * bin;            // 0x50, the .bin file
	CBufferEntryList * device;  // 0x54, made by the model interface for the models
	StageObjFile ** ptrToNextOfPrev; // 0x58
	StageObjFile *  next;     // 0x5C
};

#include "TalkEventFiles.hpp"
extern char * g_grfFileNames[175];
extern char * g_titleFileNames[6];
extern char * logoFilenames[6];

#endif

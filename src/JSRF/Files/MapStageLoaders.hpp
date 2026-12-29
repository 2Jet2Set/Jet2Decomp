/* JSRF Decompilation: JSRF/Files/MapStageLoaders.hpp
The records of the map and stage files.
*/
#ifndef MAPSTAGELOADERS_HPP
#define MAPSTAGELOADERS_HPP

#include "IconAndSprNormLoaders.hpp"

// Map file list entry; the .bin stays resident, the .dat is freed when its textures and models are made.
struct MapRecord {
	UINT id;
	DWORD * textures;
	UINT textureCount;
	UINT ** partTextures;
	UINT partTexturesCount;
	CModel ** models;
	UINT modelCount;
	Motion ** motions;
	UINT motionCount;
	void ** tables;
	UINT tableCount;
	FileSection * file;
	MapRecord ** prevNext;
	MapRecord * next;
};

// The stage list node (0x14 bytes).
struct StagePtrs {
	UINT stageId;
	StageBin * stageBin;
	void * stageBinFileBuf;
	StagePtrs ** prevNext;
	StagePtrs * next;

};

#endif

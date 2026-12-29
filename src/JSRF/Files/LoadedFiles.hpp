/* JSRF Decompilation: JSRF/Files/LoadedFiles.hpp
The files of which FileManager holds one at a time (the title, the ending, the graffiti lists, a tag's image).
Its constructor clears each whole, and FileGet gives its address.
*/

#ifndef LOADEDFILES_HPP
#define LOADEDFILES_HPP

#include "FileSection.hpp"

struct CModel;
struct Motion;

// A:\Media\Title\<language>.dat and .bin (eFILETYPE_TITLE)
struct TitleFile {
	CModel **     models;            // 0x00, .dat section 1
	UINT          modelCount;        // 0x04
	UINT **       partTextures;      // 0x08, .bin section 0, by model
	UINT          partTexturesCount; // 0x0C
	DWORD *       textures;          // 0x10, .dat section 0
	UINT          textureCount;      // 0x14
	Motion **     motions;           // 0x18, .bin section 1
	UINT          motionCount;       // 0x1C
	FileSection * bin;               // 0x20
	BOOL          loaded;            // 0x24
};

// A:\Media\Ending\tex_<language>.dat (eFILETYPE_ENDING)
struct EndingFile {
	FileSection * texFile;           // 0x00, freed after MakeEndingTextures
	DWORD         textures[5];       // 0x04, texture handles
	BOOL          read;              // 0x18
};

// A:\Media\Progress\Progress.dat (eFILETYPE_PROGRESS)
struct ProgressFile {
	CModel *      models[3];         // 0x00, the first three sections
	Motion *      motion;            // 0x0C, the fourth
	BOOL          read;              // 0x10
};

// The .bin files of A:\Media\Mark (eFILETYPE_MARK)
struct MarkFile {
	DWORD         unused_0x00[9];
	FileSection * listBin;           // 0x24, List_<language>.bin
	FileSection * modelBin;          // 0x28
	FileSection * wallBin;           // 0x2C
	FileSection * keyboard1Bin;      // 0x30
	FileSection * keyboard2Bin;      // 0x34
	FileSection * font1Bin;          // 0x38
	BOOL          read;              // 0x3C
};

// The images of a tag, copied to the cache drive (eFILETYPE_MARKPRESSORTEX)
struct TagImageFile {
	void *        file;              // 0x00, the one being copied
	BOOL          done;              // 0x04
	BOOL          multiplayer;       // 0x08
};

// A file asked for by its index (eFILETYPE_MARKTEX, eFILETYPE_MARKDEFAULT and the types 27 and 28, which have no reader)
struct IndexedFile {
	void *        file;              // 0x00
	BOOL          done;              // 0x04
	UINT          index;             // 0x08
};

#endif

/* JSRF Decompilation: JSRF/Files/IconAndSprNormLoaders.hpp
Types of the object at 0x00033B40-0x000352CF: the loaders for the character
icon files (eFILETYPE 13 and 16: the icons D:\Media\Disp\charicon\charNN.dat of
a chosen character and of the current players) and the loader for the SprNorm
sprite files (eFILETYPE 10) of FileManager.

FileManager (FileManager.hpp) declares the methods and members.
*/

#ifndef ICONANDSPRNORMLOADERS_HPP
#define ICONANDSPRNORMLOADERS_HPP

#include "FileManager.hpp"
#include "../Mission/CPaintModel.hpp" // CLayeredModel

// Relocates a section of a loaded file (FileTypeReaders.cpp)
void RelocateSection(FileSection * file);

// Updates the first message window of a speaker icon (CMessageWindowManager.cpp)
void ReleaseSpeakerWindow(int iconCharacter);

// A loaded character icon (0x30 bytes, a list node of FileManager::icons): the
// three models and their part textures, and the two textures
struct CharIconRecord {
	UINT                  id;               // 0x00, the number of the file charNN.dat
	BOOL                  current;          // 0x04, loaded for the current players (freed with them)
	DWORD                 textureKeys[2];   // 0x08
	UINT *                partTextures[3];  // 0x10, copies of the contents of the second section
	CModel *            models[3];          // 0x1C, built from the third section
	CharIconRecord ** ptrToNextOfPrev;  // 0x28
	CharIconRecord *  next;             // 0x2C
};

// The sprite files loaded by readSprNorm (0x28 bytes, FileManager + 0x15FC): the
// textures, the part textures, the models and the motions of the language's
// SprNorm file
struct SprNormFiles {
	DWORD *        textures;      // 0x00, texture handles
	UINT           textureCount;  // 0x04
	UINT **        partTextures;  // 0x08, one entry per entry of the section (null if empty)
	UINT           partTexturesCount; // 0x0C
	CModel **    models;          // 0x10
	UINT           modelCount;    // 0x14
	Motion **      motions;       // 0x18, relocated with RelocateMotion
	UINT           motionCount;   // 0x1C
	FileSection *  file;          // 0x20, the .bin (kept loaded)
	DWORD          entryList;     // 0x24, the buffers the models share
};

#endif

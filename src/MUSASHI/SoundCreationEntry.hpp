/* JSRF Decompilation: MUSASHI/SoundCreationEntry.hpp
What a sound manager makes a sound from; the flags say which of the fields count. The game gives the manager a list of them
for a bank: a head with the format of the bank, one for each sound and one for each copy of a sound (SoundBankPlay.cpp). */

#ifndef SOUNDCREATIONENTRY_HPP
#define SOUNDCREATIONENTRY_HPP

// Of DirectSound for Windows, for the head of the list; the Xbox has no such buffer
#define DSBCAPS_PRIMARYBUFFER 0x00000001

// The members that count, in the flags of SoundCreationEntry
enum {
	SOUND_ENTRY_BUFFER_FLAGS = 0x1,
	SOUND_ENTRY_INDEX = 0x2,
	SOUND_ENTRY_SOURCE = 0x4,
	SOUND_ENTRY_MODULE = 0x8,
	SOUND_ENTRY_DIRECTORY = 0x10,
	SOUND_ENTRY_RESOURCE_TYPE = 0x20,
	SOUND_ENTRY_FILE_NAME = 0x40,
	SOUND_ENTRY_RESOURCE_NAME = 0x80,
	SOUND_ENTRY_DATA = 0x100,
	SOUND_ENTRY_REGION_LENGTH = 0x200,          // the sound is streamed
	SOUND_ENTRY_DATA_SIZE = 0x400,
	SOUND_ENTRY_LANGUAGE = 0x800,
	SOUND_ENTRY_ALGORITHM = 0x1000,
	SOUND_ENTRY_FORMAT = 0x2000,
	SOUND_ENTRY_START_FLAGS = 0x8000,
	SOUND_ENTRY_GROUP = 0x10000,
	SOUND_ENTRY_ADD_SOURCE = 0x20000,           // to the sound at the index
	SOUND_ENTRY_BUFFER_LATER = 0x80000000       // the buffer waits for CreateNotifiedBuffer
};

// How StartPlaying starts a sound
enum {
	SOUND_START_FROM_START = 0x1,
	SOUND_START_REPEAT = 0x2,
	SOUND_START_FADE_IN = 0x4,
	SOUND_START_COPY = 0x10,                    // a copy that doesn't play, or a new one when all do
	SOUND_START_DEFAULT = 0x20,                 // with the flags of the description too
	SOUND_START_HARDWARE_LOOP = 0x40,
	SOUND_START_FURTHEST_COPY = 0x80,           // with COPY: when all play, the one that has come furthest
	SOUND_START_DEFERRED = 0x80000000           // with the next update
};

struct SoundCreationEntry {
	DWORD size;                      // 0x00
	DWORD flags;                     // 0x04 SOUND_ENTRY_*
	DWORD bufferFlags;               // 0x08 DSBCAPS_*
	DWORD group;                     // 0x0C
	UINT  index;                     // 0x10 of the new sound, or of the one that gets a source more
	UINT  source;                    // 0x14 the sound to copy
	DWORD moduleOrFormat;            // 0x18
	DWORD typeOrDir;                 // 0x1C the type of the resource or the directory
	DWORD nameOrData;                // 0x20 the name of the resource, a wave in memory or the file
	DWORD sizeOrLanguage;            // 0x24 the language, the size of the data or the length of a region
	DWORD * algorithmGuid;           // 0x28
	DWORD unused_0x2C;               // 0x2C
	DWORD startFlags;                // 0x30 SOUND_START_*
	DWORD copyCount;                 // 0x34 with SOUND_START_COPY
};

#endif

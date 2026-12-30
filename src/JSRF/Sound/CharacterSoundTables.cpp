/* JSRF Decompilation: JSRF/Sound/CharacterSoundTables.cpp
Which sounds the messages use: the voice of each character, and the line for the number of flags left.
*/

#include "CharacterSoundTables.hpp"

// The voice of a character in the messages: its sound file, and the sounds of its name before and after a line
struct SoundRow {
	UINT character;
	UINT soundFile;
	UINT nameSoundIndex;
	UINT endNameSoundIndex;
};

// Address: 0x0021FBD8
static SoundRow g_characterSounds[24] = {
	{ 0, 11, 24, 25 }, { 1, 12, 24, 25 }, { 2, 13, 24, 25 },
	{ 3, 14, 24, 25 }, { 4, 15, 24, 25 }, { 5, 16, 24, 25 },
	{ 6, 17, 24, 25 }, { 7, 18, 24, 25 }, { 8, 19, 24, 25 },
	{ 9, 20, 24, 25 }, { 10, 21, 24, 25 }, { 11, 22, 24, 25 },
	{ 12, 23, 24, 25 }, { 13, 24, 24, 25 }, { 14, 25, 24, 25 },
	{ 15, 26, 24, 25 }, { 16, 28, 24, 25 }, { 17, 27, 24, 25 },
	{ 18, 31, 24, 25 }, { 19, 29, 24, 25 }, { 20, 30, 24, 25 },
	{ 21, 19, 24, 25 }, { 22, 32, 24, 25 }, { 23, 33, 24, 25 },
};

// Address: 0x0021FD58
static UINT g_flagsLeftLines[8] = { 0x0B, 0x0B, 0x0A, 0x09, 0x08, 0x07, 0x06, 0x05 };

// Address: 0x000FB280
// Status: matching
UINT CharacterSoundFile(UINT character) {
	if (character < 24) {
		return g_characterSounds[character].soundFile;
	}
	return 11;
}

// Address: 0x000FB2A0
// Status: matching
UINT CharacterNameSoundIndex(UINT character) {
	if (character < 24) {
		return g_characterSounds[character].nameSoundIndex;
	}
	return 24;
}

// Address: 0x000FB2C0
// Status: matching
UINT CharacterEndNameSoundIndex(UINT character) {
	if (character < 24) {
		return g_characterSounds[character].endNameSoundIndex;
	}
	return 25;
}

// Address: 0x000FB2E0
// Status: matching
UINT FlagsLeftLine(UINT flagsLeft) {
	if (flagsLeft < 8) {
		return g_flagsLeftLines[flagsLeft];
	}
	return 11;
}

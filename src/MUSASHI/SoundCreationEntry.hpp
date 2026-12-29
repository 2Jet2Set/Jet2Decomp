/* JSRF Decompilation: MUSASHI/SoundCreationEntry.hpp
What a sound manager makes a sound from; the flags say which of the fields count. The game gives the manager a list of them
for a bank: a head with the format of the bank, one for each sound and one for each copy of a sound (SoundBankPlay.cpp). */

#ifndef SOUNDCREATIONENTRY_HPP
#define SOUNDCREATIONENTRY_HPP

struct SoundCreationEntry {
	DWORD size;                      // 0x00 0x38
	DWORD flags;                     // 0x04
	DWORD bufferFlags;               // 0x08 (flag 0x1): 0x40110 or 0x40000 for a sound, 0x111 in the head
	DWORD group;                     // 0x0C group for the manager's slot 10 (flag 0x10000)
	UINT  index;                     // 0x10 index of the new object (or of the existing one, flag 0x20000)
	UINT  source;                    // 0x14 index of a sound object whose interface is used (flag 0x4)
	DWORD moduleOrFormat;            // 0x18 the module (flag 0x8) or the format (0x2000)
	DWORD typeOrDir;                 // 0x1C the resource type (flag 0x20) or the directory (0x10)
	DWORD nameOrData;                // 0x20 the resource name (flag 0x80), a RIFF wave in memory (0x100) or the file name (0x40)
	DWORD sizeOrLanguage;            // 0x24 the language word (flag 0x800), the size (0x400) or the region length (0x200)
	DWORD * algorithmGuid;           // 0x28 four words (flag 0x1000)
	DWORD unused_0x2C;               // 0x2C
	DWORD startFlags;                // 0x30 (flag 0x8000): 1, or 3 when the sound loops
	DWORD copyCount;                 // 0x34 (flag 0x8000 with bit 0x10 of 0x30)
};

#endif

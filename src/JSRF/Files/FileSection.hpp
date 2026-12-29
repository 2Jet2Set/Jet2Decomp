/* JSRF Decompilation: JSRF/Files/FileSection.hpp
The sections of the game's data files (Mark, Misc, the models, the stage files). A section starts with a
header (the count at +4) and its first entry at +0x10; every entry holds the
offset of its data and the offset of the next entry, both from the start of
the section that holds the entry, and the size of the data (0: no data).
The loaders walk the entries and replace the offsets by pointers. */

#ifndef FILESECTION_HPP
#define FILESECTION_HPP

#include <xtl.h>

struct FileSectionEntry {
	UINT offset;  // 0x00
	UINT next;    // 0x04
	UINT size;    // 0x08
	UINT unused_0x0C;
};
struct FileSection {
	UINT             unused_0x00;
	UINT             count; // 0x04
	UINT             unused_0x08;
	UINT             unused_0x0C;
	FileSectionEntry first; // 0x10
};

// What an entry of a section points to
#define SECTION_DATA(type, section, entry) ((type *)((BYTE *)(section) + (entry)->offset))
#define NEXT_ENTRY(section, entry)         ((FileSectionEntry *)((BYTE *)(section) + (entry)->next))

#endif

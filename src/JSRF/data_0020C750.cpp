/* JSRF Decompilation: JSRF/data_0020C750.cpp
Data only: the table and the global at the end of the object of TalkTriggers.cpp.
*/
// Layout: stand-in (the end of TalkTriggers.cpp in a file of its own, for the place of the registry's constructor in the linker's sort)

#include "Mission/CTalkRegistry.hpp"


extern DWORD g_keyIds[26];
// Address: 0x0020C6E8
DWORD g_keyIds[26] = {
	0, 1, 2, 3, 4, 5, 6, 7,
	8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
	0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
	0x105, 0x105
};


// Address: 0x0018AF20
// Status: matching
// Symbol: _$E1
// Address: 0x0018CAD0
// Status: matching
// Symbol: _$E2
// Address: 0x0020C750
CTalkRegistry g_talkRegistry;

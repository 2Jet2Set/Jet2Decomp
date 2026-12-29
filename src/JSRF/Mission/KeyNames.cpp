/* JSRF Decompilation: JSRF/Mission/KeyNames.cpp
Data only: the names of the ways to start the game and of the keys that the key recorder shows. An object of its
own: the strings lie behind CClearScreen's vtable, where only another object's can lie, and ahead of the strings
of CMissionEndMenu's tables, which one object would put first (the last table's strings come out first).
*/

#include "KeyNames.hpp"

// Address: 0x0020CF20
char * g_modeNames[8] = {
	"Mission",
	"LoadGame",
	"PlayDemo",
	"Normal Start",
	"Mark Edit",
	"Garage",
	"Multi Select",
	"Staff Roll "
};

// Address: 0x0020CF40
char * keyStrings[26] = {
	"Non",
	"Beat",
	"Corn",
	"Gum",
	"Combo",
	"Bis",
	"Soda",
	"Yoyo",
	"YoyoB",
	"Galam",
	"Sugar",
	"Cube",
	"LShocker",
	"PJam",
	"NTank",
	"Immortal",
	"HellMets",
	"Rapid99",
	"Pots",
	"Gouji",
	"TypeA",
	"Clutch",
	"Jazz",
	"TypeB",
	"ZeroBeat",
	"Garage"
};

/* JSRF Decompilation: JSRF/Menu/VersusModeSelect.hpp
The table of the versus games; the class is in CVersusModeSelect.hpp.
*/

#ifndef VERSUSMODESELECT_HPP
#define VERSUSMODESELECT_HPP

#include <stdlib.h>
#include "CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp, CVersusMenu, XGetDevices
#include "../Mission/RacePathManager.hpp"   // g_texIndexPerStage, IsFadeOver
#include "../../MUSASHI/MMatrix.hpp"

// The number of pads at the last call of ReadPads
extern UINT g_lastPadCount;

// A game that the picks of CVersusModeSelect can make
struct VsModeGame {
	int game;       // 0x00
	int kind;       // 0x04
	int stage;      // 0x08
	int count;      // 0x0C, playerCount
	int unused_0x10;
};
extern VsModeGame g_vsModeGames[0x6F];

// A line of the notice that a pad is missing, by language
struct VsModeLabel {
	int    language;
	char * text;
};

// A point of the page
struct VsModePoint {
	float x;
	float y;
};
struct VsModeRect {
	float x0;
	float y0;
	float x1;
	float y1;
};

#include "CVersusModeSelect.hpp"

#endif

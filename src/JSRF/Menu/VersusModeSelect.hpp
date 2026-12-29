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

// The row of the table of the games (0x22CEE0, 0x6F rows of five words) that holds a set of picks
struct VsModeGame {
	int game;       // 0x00, compared with CVersusModeSelect::game
	int kind;       // 0x04, with its kind
	int stage;      // 0x08, with its stage
	int count;      // 0x0C, with its playerCount
	int unused_0x10;
};
extern VsModeGame g_vsModeGames[0x6F];

// A line of the notice of state 10, shown when its language is the current one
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

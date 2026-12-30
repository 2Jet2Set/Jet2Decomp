/* JSRF Decompilation: JSRF/Menu/CharacterGridMoves.cpp
Data only: the two tables of cursor move functions of CCharacterGrid.
They are an object of their own: they start at an address that is not
divisible by 8, and the menu's own data behind them opens with a table that
needs that alignment, with one word of padding in between. Whether the object
has code is not known; no function is known to need it.
*/

#include "CharacterGridMenu.hpp"

// The searches that wrap around the grid, by direction. Nothing reads it.
// Address: 0x0020CC6C
MenuMoveFunc g_gridSearchFuncs[4] = {
	&CCharacterGrid::SearchCellRight,
	&CCharacterGrid::SearchCellLeft,
	&CCharacterGrid::SearchCellUp,
	&CCharacterGrid::SearchCellDown
};

// Address: 0x0020CC7C
MenuMoveFunc g_gridMoveFuncs[4] = {
	&CCharacterGrid::MoveCursorRight,
	&CCharacterGrid::MoveCursorLeft,
	&CCharacterGrid::MoveCursorUp,
	&CCharacterGrid::MoveCursorDown
};

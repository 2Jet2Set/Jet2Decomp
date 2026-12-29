/* JSRF Decompilation: JSRF/Menu/PauseScreenTables.hpp
The tables of the pause screen (PauseScreenTables.cpp).
*/

#ifndef PAUSESCREENTABLES_HPP
#define PAUSESCREENTABLES_HPP

#include <xtl.h>

// The goals of the stages by language: six strings per stage (the main goal, then five more)
extern char * (* g_stageGoals[5])[84];
// By language: the positions of the marks on the lines (the last is the title's), and the hint at the foot
extern D3DVECTOR * g_pausePositions[5];
extern char * g_backLineTexts[5];

#endif

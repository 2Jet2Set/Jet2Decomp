/* JSRF Decompilation: JSRF/Hud/StageScores.hpp
What StageScores.cpp needs; the class is in CStageScores.hpp.
*/

#ifndef STAGESCORES_HPP
#define STAGESCORES_HPP

#include <string.h>
#include "../Menu/CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp (CModel, Motion)
#include "../Menu/CUncoveredPauseMenu.hpp"   // RacePathManager.hpp (CModel), TextStringWidth, drawTextNow
#include "CTextBox.hpp"   // drawText
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/Language.hpp"

#include "../Menu/CRoboyMenuFull.hpp"

#include "../Menu/CBestScoreRow.hpp"
#include "../SharedTables.hpp"

extern UINT g_activeController;
void showCharacterJoinMessage(int character, int controller);

// The place of the preview sprite by cell, and by language the two lines on the buttons (A starts, B goes back)
extern D3DVECTOR g_stageCellPositions[];
extern char ** g_pressStart[5];

#include "CStageScores.hpp"

#endif

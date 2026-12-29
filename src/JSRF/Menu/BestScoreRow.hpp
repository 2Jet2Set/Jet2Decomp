/* JSRF Decompilation: JSRF/Menu/BestScoreRow.hpp
The labels of the best-score rows and the places of their portraits; the class is in CBestScoreRow.hpp.
*/

#ifndef BESTSCOREROW_HPP
#define BESTSCOREROW_HPP

#include "CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp (Language, SaveData.hpp)
#include "../Effect/CLensFlare.hpp"   // CModel
#include "../Hud/CTextBox.hpp"   // drawText, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"
#include "../SharedTables.hpp"

int __cdecl tint(float x);

// The labels of the five rows (0x00225A8C) and the places of their portraits (0x00225AA0)
extern char * g_bestScoreRankLabels[5];
extern D3DVECTOR g_bestScorePlaces[5];

#include "CBestScoreRow.hpp"

#endif

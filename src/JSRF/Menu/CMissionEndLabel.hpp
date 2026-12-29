/* JSRF Decompilation: JSRF/Menu/CMissionEndLabel.hpp
What CMissionEndLabel.cpp needs; the class is in CMissionEndLabels.hpp.
*/

#ifndef CMISSIONENDLABEL_HPP
#define CMISSIONENDLABEL_HPP

#include "../Mission/RacePathManager.hpp"   // CModel (CLensFlare.hpp), Language
#include "../Hud/CTextBox.hpp"   // TextStringWidth, drawText
#include "../../MUSASHI/MMatrix.hpp"
#include "../Hud/HudLayout.hpp"


// The texts of the entries, by language: return to the title, retry, return to the garage
extern char * * g_missionEndTexts[];

#include "../Mission/MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

#include "CMissionEndLabels.hpp"

#endif

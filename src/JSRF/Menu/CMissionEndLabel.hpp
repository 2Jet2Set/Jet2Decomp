/* JSRF Decompilation: JSRF/Menu/CMissionEndLabel.hpp
Declarations for the object at 0x0010F500 (see CMissionEndLabel.cpp): the action
CMissionEndLabel (vtable 0x001D24F0, 16 slots), a line of text with two sprites at the bottom of the
screen, made for a mission-manager window. It keeps a timer and starts it again when the cursor
of its parent moves.
*/

#ifndef CMISSIONENDLABEL_HPP
#define CMISSIONENDLABEL_HPP

#include "../Mission/RacePathManager.hpp"   // CModel (CLensFlare.hpp), Language
#include "../Hud/CTextBox.hpp"   // TextStringWidth, drawText
#include "../../MUSASHI/MMatrix.hpp"

extern D3DVECTOR g_spriteOrigin;

// The texts of the entries, by language: return to the title, retry, return to the garage
extern char * * g_missionEndTexts[];

#include "../Mission/MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

#include "CMissionEndLabels.hpp"

#endif

/* JSRF Decompilation: JSRF/Mission/MissionMap.hpp
What MissionMap.cpp needs; the class is in CMissionMap.hpp.
*/
#ifndef MISSIONMAP_HPP
#define MISSIONMAP_HPP
#include "../Hud/CCaption.hpp"
#include "../Menu/CChoiceBox.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "../Menu/CharacterGridMenu.hpp"
#include "../Hud/CSpriteChild.hpp"
#include "RacePathManager.hpp"   // g_talkRegistry, TalkCharacterNode
#include "../Hud/CDirectionArrow.hpp"   // CurrentFlagPosition
#include "../Files/Language.hpp"
#include "../SharedTables.hpp"

#include "MissionStats.hpp"


void FillPauseSummary(struct MissionStats * out);


#include "CMissionMap.hpp"

#include "../Player/CCarriedBall.hpp"

// The panels ask it for the current page
#include "../Menu/CPauseScreen.hpp"

// Texts of the panels by language: lists of strings
extern char ** g_pausePanelTexts[5];
extern char ** g_stagePanelTexts[5];

#include "../Hud/CCityPausePanel.hpp"

#include "../Hud/CMissionPausePanel.hpp"

#include "../Menu/CCityMap.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#endif

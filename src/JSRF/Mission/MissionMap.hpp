/* Object 0x001118F0-0x00113C1F: the map screen of a mission (CMissionMap) and the three
   panels of the 0x1167 object (CCityPausePanel, CMissionPausePanel, CCityMap).
   The class CMissionMap is in CMissionMap.hpp. */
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

// FillPauseSummary's block: the mission's pause options, from the 0x114 dword of its output
#include "MissionStats.hpp"


void FillPauseSummary(struct MissionStats * out);


#include "CMissionMap.hpp"

// The object at 0x001EB938
#include "../Player/CCarriedBall.hpp"

// The 0x1167 object: the panels below ask it for the current page
#include "../Menu/CPauseScreen.hpp"

// Texts of the 0x1167 panels by language: lists of strings
extern char ** g_pausePanelTexts[5];
extern char ** g_stagePanelTexts[5];

#include "../Hud/CCityPausePanel.hpp"

#include "../Hud/CMissionPausePanel.hpp"

#include "../Menu/CCityMap.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#endif

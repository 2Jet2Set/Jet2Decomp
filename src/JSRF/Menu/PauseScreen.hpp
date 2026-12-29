/* JSRF Decompilation: JSRF/Menu/PauseScreen.hpp
The items of the pause screen and the functions that make it; the class is in CPauseScreen.hpp.
*/

#ifndef PAUSESCREEN_HPP
#define PAUSESCREEN_HPP

#include "RoboyMenuFull.hpp"  // RoboyMenuPage
#include "CUncoveredPauseMenu.hpp"  // CUncoveredPauseMenu
#include "CChoiceBox.hpp"  // CChoiceBox
#include "CStageGoalsPage.hpp"
#include "../SharedTables.hpp"

// One item of a page (0x20 bytes)
struct PauseItem {
	int   id;      // 0x00
	int   page;    // 0x04, page opened by the item (page 0)
	BOOL  enabled; // 0x08
	DWORD value;   // 0x0C
	int   link[4]; // 0x10, neighbouring items: left, right, up, down
};


// Pages (7), items of page 0 (4 or 2) and page 1 (24), copied by the
// constructor and FillMainItems / FillCharacterItems
extern RoboyMenuPage g_pauseMenuPages[6];
extern PauseItem g_pauseMainItems[5];
#define g_pauseMainLastItems (g_pauseMainItems + 3)     // the last two items
extern PauseItem g_menuItemTemplate[24];
// Message by language for the CChoiceBox child of SelectItem
extern char * g_retryPrompts[];


#include "../Mission/MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);
DWORD StageIndex(DWORD dwStageId);
BOOL PauseAllSounds(int paused);
void PauseVoiceLine(int paused);
void showReconnectNAndStartMessage(UINT controllerId);

// Children (constructors thiscall)
#include "../Hud/CCityPausePanel.hpp"
#include "../Hud/CMissionPausePanel.hpp"
#include "CCityMap.hpp"
#include "CPauseMap.hpp"
#include "CCharacterPortraits.hpp"
#include "../Hud/CScrollingText.hpp"

#include "CPauseScreen.hpp"

void SetPauseMenuFlag(int kind, BOOL set);
void CreateUncoveredPause(CActBase * lpParent);
BOOL SpawnMenuFromFlags(CActBase * lpParent, DWORD missionId);

#endif

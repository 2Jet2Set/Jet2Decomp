/* JSRF Decompilation: JSRF/Menu/RoboyMenuFull.hpp
The pages and items of the full garage menu; the class is in CRoboyMenuFull.hpp.

g_roboyMenuPages has for each page the number of items, the one under the cursor and the page to go back to.
The items are arrays that the constructor fills; a page without items has none.
*/

#ifndef ROBOYMENUFULL_HPP
#define ROBOYMENUFULL_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Mission/RacePathManager.hpp" // RepeatTimer, g_rumble, controller helpers
#include <xtl.h>
#include "../SharedTables.hpp"

// One page of the menu, an entry of g_roboyMenuPages
struct RoboyMenuPage {
	int id;        // 0x00, its index
	int count;     // 0x04, the number of its items
	int selection; // 0x08, the item under the cursor
	int parent;    // 0x0C, the page that B leads to
};

// One item of a page
struct RoboyMenuItem {
	int  id;       // 0x00
	int  page;     // 0x04, the page it opens
	BOOL enabled;  // 0x08
	union {        // 0x0C, a setting or a choice
		int   value;
		float fValue;
	};
};

// An entry of a test run in the garage's file
struct RoboyMenuRecord {
	DWORD unused_0x00;
	int   stageIndex; // 0x04, index in the flags of the stages that are done
	DWORD value;    // RoboyMenuItem's value
	int   page;     // and page
};

extern RoboyMenuPage g_roboyMenuPages[17];
// The items of the main page
extern RoboyMenuItem g_roboyMenuRootItems[6];

// What SetPageChild makes and deletes
#include "CMainPage.hpp"
#include "CTestRunPage.hpp"
#include "SystemPage.hpp"
#include "CTutorialPage.hpp"
#include "../Hud/CStageScores.hpp"
#include "COptionsPage.hpp"
#include "CGarageMusicPage.hpp"

#include "CRoboyMenuFull.hpp"

void resetHighScores();
void showInsufficientMemory(int controller);


void CreateFullRoboyMenu(void* unused, DWORD inGarage);

#endif

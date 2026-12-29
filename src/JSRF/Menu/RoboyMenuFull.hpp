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

// One page of the menu (0x10 bytes; table at 0x0020CFC0)
struct RoboyMenuPage {
	int id;        // 0x00, the page's own index
	int count;     // 0x04, number of items
	int selection; // 0x08, selected item
	int parent;    // 0x0C, page reached by going back
};

// One item of a page (0x10 bytes)
struct RoboyMenuItem {
	int  id;       // 0x00
	int  page;     // 0x04, page opened by the item (page 0 and 6)
	BOOL enabled;  // 0x08
	union {        // 0x0C, setting or selection value
		int   value;
		float fValue;
	};
};

// Record of the file loaded by the constructor (FileGet), 0x10 bytes: the
// items of pages 8 to 11 are built from four runs of these
struct RoboyMenuRecord {
	DWORD unused_0x00;
	int   stageIndex; // 0x04, index into the per-stage completion flags
	DWORD value;    // copied to the item's value
	int   page;     // copied to the item's page
};

// Pages table at 0x0020CFC0 (17 pages)
extern RoboyMenuPage g_roboyMenuPages[17];
// Items of page 0 (six), copied by the constructor
extern RoboyMenuItem g_roboyMenuRootItems[6];

// Children of the menu, created and deleted by SetPageChild (constructors
// thiscall, ret 0xC; flag 0x100)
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

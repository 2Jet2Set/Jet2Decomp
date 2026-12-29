/* JSRF Decompilation: JSRF/Menu/CPauseScreen.hpp
CPauseScreen, the pause screen of a mission: a menu of seven pages, and what its pages and its
map show of the stage, the souls, the tags and the players.
*/

#ifndef CPAUSESCREEN_HPP
#define CPAUSESCREEN_HPP

#include "../Event/Action.hpp"
#include "../Hud/RepeatTimer.hpp"
#include "../Files/SaveData.hpp"

struct RoboyMenuPage;
struct PauseItem;
struct PauseOptions;
struct MapObject;

// One player found by the constructor (0x14 bytes)
struct PausePlayer {
	int       charId;     // 0x00, -1 except for the first player
	D3DVECTOR position;   // 0x04
	int       angle;      // 0x10, the player's angleY
};

// The pause menus that SetPauseMenuFlag allows
enum ePAUSEMENU {
	ePAUSEMENU_CITY,
	ePAUSEMENU_CITYFULL, // with the characters and saving
	ePAUSEMENU_MISSION,
	ePAUSEMENU_UNCOVERED // CUncoveredPauseMenu
};

// eGLOBAL_PAUSEMENUFLAGS, the menus that are allowed
enum ePAUSEMENUFLAG {
	ePAUSEMENUFLAG_CITYFULL  = 1 <<  0,
	ePAUSEMENUFLAG_UNCOVERED = 1 << 29,
	ePAUSEMENUFLAG_MISSION   = 1 << 30,
	ePAUSEMENUFLAG_CITY      = 1 << 31
};

void SetPauseMenuFlag(int kind, BOOL set);

// The pages of the pause screen
enum ePAUSEPAGE {
	ePAUSEPAGE_MAIN,
	ePAUSEPAGE_CHARACTERS,
	ePAUSEPAGE_SAVE,
	ePAUSEPAGE_NOTEBOOK,   // the goals of the stages
	ePAUSEPAGE_RETURN,     // to the game
	ePAUSEPAGE_RESTART
};

// The items of its main page; in MODE_MISSION there are only the last two
enum ePAUSEITEM {
	ePAUSEITEM_CHARACTERS,
	ePAUSEITEM_SAVE,
	ePAUSEITEM_NOTEBOOK,
	ePAUSEITEM_RETURN,
	ePAUSEITEM_RESTART
};

struct CPauseScreen : CDrawBase {
	enum {
		FLAG_CLOSES = 1 << 30 // the scrolling texts go with it
	};

	enum {
		MODE_CITY,
		MODE_CITY_FULL, // with the characters and saving
		MODE_MISSION
	};

	enum {
		STATE_NEW,
		STATE_OPENS,
		STATE_RUNS = 3,
		STATE_MESSAGE = 5, // until the message is closed
		STATE_ASKS,        // whether to start over
		STATE_CLOSES
	};

	// children
	enum {
		CHILD_PANEL,
		CHILD_STAGE_MAP,
		CHILD_CITY_MAP,
		CHILD_MARQUEE,
		CHILD_GOALS,
		CHILD_PORTRAITS
	};

	// shownMap
	enum {
		MAP_STAGE,
		MAP_CITY
	};

	DWORD               choice;
	DWORD               closed;
	RoboyMenuPage * pages;        // 0xA0
	PauseItem *      items[7];     // 0xA4
	eACTID              children[6];  // 0xC0
	RepeatTimer     timers[10];   // 0xD8
	DWORD               state;        // 0x128
	DWORD               flags;    // flag bits
	DWORD               missionId;    // constructor argument 5
	DWORD               stageId;      // 0x134, of the mission
	DWORD               file;         // 0x138, its high word
	DWORD               variant;      // 0x13C, its low word
	DWORD               missionIdCopy;            // copy of missionId
	BOOL                hasCityMap;   // any of stageOpen set
	int                 shownMap;  // what ShowMap shows
	int                 player1Portrait; // portrait of the character of player 1
	DWORD               unused_0x150;
	BOOL                stageOpen[23];
	DWORD               soulCount;    // soul count
	DWORD               heldSouls;    // souls held in the stage
	UINT                totalTags;
	UINT                finishedTags;
	int                 tagPercent;    // percentage finishedTags of totalTags
	PauseOptions *  pauseOptions; // 0x1C4
	PausePlayer  players[32];  // 0x1C8
	int                 playerCount;  // 0x448
	MapObject *  mapObjects;   // 0x44C, copy of the map objects of CMissionOverlay
	int                 mapObjectCnt; // 0x450
	int                 mode;         // 0x454, constructor argument 4
	int                 page;         // 0x458, ePAUSEPAGE

	CPauseScreen(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode, DWORD missionId);
	virtual ~CPauseScreen();
	virtual void Exec0Default();
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned);
	// Nothing is done or drawn in the UncoveredPause state

	void FillMainItems();
	void FillStageItems();
	void FillCharacterItems();
	int  GetPageSelection(int page);
	BOOL IsItemEnabled(int kind, int key);
	int  GetItemId(int page, int item);
	DWORD GetItemValue(int page, int item);
	void ShowMap(int kind, BOOL create);
	void ShowStageGoals(int stage, DWORD stageFlags, BOOL create);
	void SetPageChildren(int kind, BOOL create);
	void SelectItem();
	void GoBack();
	void PreviousMap();
	void NextMap();
	int  FindEnabledInGrid(int page, int start, int stop);
	int  FindEnabledDown(int page, int start, int stop);
	int  FindEnabledRight(int page, int start, int stop);
	int  FindEnabledRightDown(int page, int start, int stop);
	void MoveCursorUp();
	void MoveCursorDown();
	void MoveCursorLeft();
	void MoveCursorRight();
	void ReadInput();
};

#endif

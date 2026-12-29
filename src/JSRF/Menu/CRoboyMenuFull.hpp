/* JSRF Decompilation: JSRF/Menu/CRoboyMenuFull.hpp
CRoboyMenuFull, the full garage menu: 17 pages of items, drawn by child actions.
*/
#ifndef CROBOYMENUFULL_HPP
#define CROBOYMENUFULL_HPP

#include "../Event/Action.hpp"
#include "../Hud/RepeatTimer.hpp"

struct RoboyMenuPage;
struct RoboyMenuItem;
struct RoboyMenuRecord;

// eGLOBAL_ROBOYPAGE, the pages of the garage menu
enum eROBOYPAGE {
	eROBOYPAGE_MAIN,
	eROBOYPAGE_SYSTEM,
	eROBOYPAGE_CHARACTERS,
	eROBOYPAGE_TUTORIAL,
	eROBOYPAGE_GRAFFITI,
	eROBOYPAGE_MUSIC,
	eROBOYPAGE_TESTRUNS,
	eROBOYPAGE_JETGRAFFITI = 8, // this and the next three: the stages of a test run
	eROBOYPAGE_JETTECH,
	eROBOYPAGE_JETDASH,
	eROBOYPAGE_JETFLAG,
	eROBOYPAGE_SAVE,
	eROBOYPAGE_OPTIONS
};

// eGLOBAL_ROBOYSELECTION on its main page
enum eROBOYITEM {
	eROBOYITEM_SYSTEM,
	eROBOYITEM_CHARACTERS,
	eROBOYITEM_TUTORIAL,
	eROBOYITEM_GRAFFITI,
	eROBOYITEM_MUSIC,
	eROBOYITEM_TESTRUNS
};

// The full garage menu (vtable 0x001CCCD8, 0x17C bytes)
struct CRoboyMenuFull : CDrawBase {
	enum {
		STATE_NEW,
		STATE_RUNS = 3,
		STATE_MESSAGE = 5, // until the message is closed
		STATE_CLOSES = 7
	};

	// children, what draws a page
	enum {
		CHILD_MAIN,
		CHILD_TESTRUNS,
		CHILD_SCORES,
		CHILD_SYSTEM,
		CHILD_TUTORIAL,
		CHILD_OPTIONS = 8,
		CHILD_MUSIC
	};

	// The items of the system page
	enum {
		SYSTEM_SAVE,
		SYSTEM_OPTIONS
	};

	// The items of the options page
	enum {
		OPTION_RUMBLE,
		OPTION_MUSIC,
		OPTION_EFFECTS
	};

	DWORD               state;        // 0x98
	DWORD               inGarage;     // eGLOBAL_ROBOYINGARAGE
	int                 page;         // 0xA0, eROBOYPAGE
	BOOL                inputEnabled;     // input enabled
	float               musicVolume;     // music volume when the menu opened
	float               effectVolume;     // effect volume when the menu opened
	RoboyMenuPage * pages;        // 0xB0, g_roboyMenuPages
	RoboyMenuItem * items[17];    // 0xB4, per page
	RoboyMenuRecord * file;       // 0xF8
	RepeatTimer     timers[10];   // 0xFC, by eREPEAT
	eACTID              children[11]; // 0x14C
	UINT                songCount;        // 0x178

	CRoboyMenuFull(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CRoboyMenuFull();
	virtual void Exec0Default();
	virtual void Exec0CoveredPause();
	// The same as CPauseScreen::DrawListCoveredPause
	virtual void DrawListCoveredPause(unsigned);
	// Execute and draw as in the Default state
	virtual void Exec0UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned);

	int  PageSelection(int page);
	int  ItemId(int page, int item);
	int  ItemValue(int page, int item);
	BOOL IsItemEnabled(int page, int item);
	void SetState(DWORD state);
	void SetPageChild(int page, BOOL create);
	void FillTutorialItems();
	void FillOptionItems();
	void FillMusicItems();
	void FillStageItems();
	void SelectItem();
	void GoBack();
	void CursorUp();
	void CursorDown();
	void CursorLeft();
	void CursorRight();
	void PollController();
};

#endif

/* JSRF Decompilation: JSRF/Menu/CMissionEndMenu.hpp
CMissionEndMenu, the menu at the end of a mission, made by a CMissionWindow. Its flags say which children it
makes, one after the other; each sets childDone when it is done. Then the player moves the cursor over the
entries.
*/

#ifndef CMISSIONENDMENU_HPP
#define CMISSIONENDMENU_HPP

#include "CClearScreen.hpp"
#include "CChoiceBox.hpp" // CChoiceBox
#include "../Hud/RepeatTimer.hpp" // RepeatTimer, a button that repeats when held

#include "CMissionEndLabels.hpp"

// What the menu shows, one after the other
enum eENDOPTION {
	eENDOPTION_LABEL        = 1 <<  0, // two entries to choose from
	eENDOPTION_CLOSESITSELF = 1 <<  1, // after 420 frames
	eENDOPTION_CHOICE       = 1 <<  2, // asks whether to go on
	eENDOPTION_RANK         = 1 << 25,
	eENDOPTION_GIVESPADBACK = 1 << 26,
	eENDOPTION_BARS         = 1 << 27,
	eENDOPTION_DISC         = 1 << 28,
	eENDOPTION_YOULOSE      = 1 << 29,
	eENDOPTION_TIMEOVER     = 1 << 30,
	eENDOPTION_GAMEOVER     = 1 << 31
};

// The menu (vtable 0x001CCC58)
struct CMissionEndMenu : CActBase {
	// cursor, with eENDOPTION_LABEL
	enum {
		ENTRY_RETURN,
		ENTRY_RESTART
	};

	enum {
		STATE_MAKE_CAPTION,
		STATE_CAPTION,
		STATE_RANK,
		STATE_READ_PAD,
		STATE_CHOICE,
		STATE_PAD_GIVEN_BACK
	};

	RepeatTimer repeats[10]; // by eREPEAT
	UINT   state;
	UINT   stateFrames;
	DWORD  flags;        // eENDOPTION
	DWORD  childDone;    // a child sets it to 1 when it is done
	UINT   controller;   // of the player
	int    pad;          // for the child's SetPadAction
	int    rank;         // of the mission
	eACTID creatorId;    // the window that made it
	// Bits of menuFlags
	enum {
		MENU_PAD_GIVEN_BACK   = 0x20000000,
		MENU_CLOSED_BY_WINDOW = 0x40000000,
		MENU_CLOSED           = 0x80000000
	};

	DWORD  menuFlags;
	DWORD  entryEnabled[10]; // the cursor may stop there
	int    cursor;

	CMissionEndMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID creator, DWORD flags);
	virtual ~CMissionEndMenu();
	virtual void Exec0Default();
	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned);
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned);

	void ConfirmPad();
	void CloseMenu();
	void CursorUp();
	void CursorDown();
	void CloseFromOwner();
	void PollPad();
};

#endif

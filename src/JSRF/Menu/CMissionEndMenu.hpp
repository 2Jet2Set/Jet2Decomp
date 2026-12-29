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

// Objects created by CMissionEndMenu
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
	enum {
		STATE_MAKE_CAPTION,
		STATE_CAPTION,
		STATE_RANK,
		STATE_READ_PAD,
		STATE_CHOICE,
		STATE_PAD_GIVEN_BACK
	};

	// Count starts at 0 and delay at 15, each repeat lowers the delay by one down to 10
	RepeatTimer repeats[10]; // 0: d-pad up, 1: d-pad down, 4: stick up, 5: stick down
	UINT   state;
	UINT   stateFrames;  // frame counter of the state
	DWORD  flags;        // eENDOPTION, from the constructor argument
	DWORD  childDone;    // set to 1 by the child object when it is done
	UINT   controller;   // controller of the player, from the creator
	int    pad;          // second argument of the child's SetPadAction, from the creator
	int    rank;         // from the creator
	eACTID creatorId;    // id of the creator
	// Bits of menuFlags
	enum {
		MENU_PAD_GIVEN_BACK   = 0x20000000,
		MENU_CLOSED_BY_WINDOW = 0x40000000,
		MENU_CLOSED           = 0x80000000
	};

	DWORD  menuFlags;
	DWORD  entryEnabled[10]; // entries: nonzero when the cursor may stop there
	int    cursor;       // cursor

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

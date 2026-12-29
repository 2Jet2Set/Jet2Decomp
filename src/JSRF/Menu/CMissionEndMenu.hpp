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

// The menu (vtable 0x001CCC58)
struct CMissionEndMenu : CActBase {
	// Count starts at 0 and delay at 15, each repeat lowers the delay by one down to 10
	RepeatTimer repeats[10]; // 0: d-pad up, 1: d-pad down, 4: stick up, 5: stick down
	UINT   state;        // state of the state machine (0-5)
	UINT   stateFrames;  // frame counter of the state
	DWORD  flags;        // flag bits, from the constructor argument
	DWORD  childDone;    // set to 1 by the child object when it is done
	UINT   controller;   // controller of the player, from the creator
	int    pad;          // second argument of the child's SetPadAction, from the creator
	int    rank;         // from the creator
	eACTID creatorId;    // id of the creator
	DWORD  menuFlags;    // flag bits (0x20000000: reported, 0x40000000: closed by the owner, 0x80000000: closed)
	DWORD  entryEnabled[10]; // entries: nonzero when the cursor may stop there
	int    cursor;       // cursor

	CMissionEndMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID creator, DWORD flags);
	virtual ~CMissionEndMenu();
	virtual void Exec0Default();
	virtual void Exec0Event();                      // inline, folded into 0x000AECC0
	virtual void DrawListEvent(unsigned);           // inline, folded into 0x000B3DE0
	virtual void Exec0CoveredPause();               // inline, folded into 0x000AECC0
	virtual void DrawListCoveredPause(unsigned);    // inline, folded into 0x000B3DE0

	void ConfirmPad();
	void CloseMenu();
	void CursorUp();
	void CursorDown();
	void CloseFromOwner();
	void PollPad();
};

#endif

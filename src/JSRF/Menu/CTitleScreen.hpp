/* JSRF Decompilation: JSRF/Menu/CTitleScreen.hpp
CTitleScreen, the title screen: a state machine over the sprites of the title file, with a menu of three
entries.
*/

#ifndef CTITLESCREEN_HPP
#define CTITLESCREEN_HPP

#include "../Event/Action.hpp"
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Player/Motion.hpp"

// The title screen (vtable 0x001CCEF8). A state machine: Exec0Default calls
// the entry of the exec table for the state (+0x44) and counts frames (+0x48);
// DrawListDefault calls the entry of the draw table.
struct CTitleScreen : CActBase {
	// The entries of g_titleStateExecs and g_titleStateDraws
	enum {
		STATE_WAIT_ONE_SECOND,
		STATE_PLAY_FORWARD,
		STATE_WAIT_FOR_PRESS,
		STATE_PULSE_PRESS_START,
		STATE_MENU,
		STATE_PLAY_BACKWARD,
		STATE_PULSE_UNTIL_PRESS,
		STATE_DELETE_DEMO,
		STATE_DONE = 9
	};

	UINT              state;  // state, index of the exec and draw tables
	UINT              frameCount;  // frames since the start
	UINT              stateFrames;  // frames in the state
	BOOL              pressSeen;
	int               menuCursor;  // cursor of the menu, 0 to 2
	float             unused_0x58;
	float             animFrame;  // frame value of the animation
	float             fadeStep;  // step of the fade of a sprite (+0x58 of sprite 1 or 2)
	UINT              lastDirection;  // last direction pressed: 1 up, 2 down
	UINT              directionFrames;  // frames since that press
	UINT              menuFrames;  // frames in the menu state
	BOOL              chosen;  // set when an entry was chosen
	BOOL              saveExists;  // CXboxSaveManager::SaveDataExists, entry 1 is skipped without
	UINT              padConnected;  // bit per connected pad
	CModel ** models;  // of the title file: 0 and 1 the logo's parts, 2 press start, 3 the animated logo, 4 to 6 the menu's items
	Motion ** motions; // of the title file

	CTitleScreen(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTitleScreen();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);

	void WaitOneSecond();
	void PlayAnimationForward();
	void WaitForPress();
	void PulsePressStart();
	void RunTitleMenu();
	void PlayAnimationBackward();
	void PulseUntilPress();
	void DeleteDemoWhenReady();
	void DrawAnimationFrame();
	void DrawLogoParts();
	void DrawAnimationAtStart();
	void DrawPressStart();
	void DrawMenuItems();
	void DrawPressStartScreen();
	void DrawMenuScreen();
	BOOL UpdateControllerConnections();
	void nop();
	void SetView();
};

#include "CTitleScreenHost.hpp"

#endif

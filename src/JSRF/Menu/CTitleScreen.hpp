/* JSRF Decompilation: JSRF/Menu/CTitleScreen.hpp
CTitleScreen, the title screen: a state machine over the sprites of the title file, with a menu of three
entries.
*/

#ifndef CTITLESCREEN_HPP
#define CTITLESCREEN_HPP

#include "../Event/Action.hpp"
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Player/Motion.hpp"

// The title screen (vtable 0x001CCEF8), a state machine
struct CTitleScreen : CActBase {
	enum {
		DIRECTION_NONE,
		DIRECTION_UP,
		DIRECTION_DOWN
	};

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

	UINT              state;  // STATE_*
	UINT              frameCount;
	UINT              stateFrames;
	BOOL              pressSeen;
	int               menuCursor;  // 0 to 2
	float             unused_0x58;
	float             animFrame;  // of the animation
	float             fadeStep;  // of the alphaOverride of a model
	UINT              lastDirection;  // DIRECTION_
	UINT              directionFrames;  // frames since that press
	UINT              menuFrames;
	BOOL              chosen;  // an entry was chosen
	BOOL              saveExists;  // without it the cursor passes over the entry 1
	UINT              padConnected;  // a bit for each pad
	CModel ** models;  // 0 and 1 the parts of the logo, 2 press start, 3 the animated logo, 4 to 6 the entries
	Motion ** motions; // of the same file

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

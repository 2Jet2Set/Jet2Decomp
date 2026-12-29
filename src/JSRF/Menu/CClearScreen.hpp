/* JSRF Decompilation: JSRF/Menu/CClearScreen.hpp
Types of the object at 0x00072BA0-0x0007409E : CClearScreen, the test-run clear screen. It computes the rank
of a finished test run (Jet Graffiti, Jet Tech, Jet Dash, Jet Flag), enters it
in the save data, creates the result objects and steps through a state machine
(Exec0Default, state, NextState chooses the next one).

The two methods at 0x00072990 and 0x000729B0 are CClearScreen members that sit
in front of the object boundary (see
ClearScreenInput.cpp, which defines them).

*/

#ifndef CCLEARSCREEN_HPP
#define CCLEARSCREEN_HPP

#include "CharacterGridMenu.hpp"
#include "../Hud/CCaption.hpp" // CCaption

// The window of the mission manager, the object whose id is at CClearScreen + 0xB8 (the creator
// of the clear screen); defined in CMissionWindow.hpp
#include "../Mission/CMissionWindow.hpp"
#include "../Mission/CMission.hpp"   // CMission, the mission (id 9)

#include "../Mission/CMissionOverlay.hpp"

// Objects created by the clear screen. Only the constructors
// and the few methods it calls are declared; the sizes are those of the
// operator new calls.
#include "CRankRoulette.hpp"   // clear-screen sprites
#include "../Hud/CResultCounters.hpp"   // result counter used by clear screens
#include "ScreenBars.hpp"   // CScreenBars, the bars
#include "../Hud/CTotalCounter.hpp"   // results message
struct CMissionClock;

// The clear screen (vtable 0x001CCB68, 0xBC bytes)
struct CClearScreen : CActBase {
	DWORD statusFlags;      // flag bits (0x20000000: results reported, 0x40000000: closing)
	DWORD options;      // option bits, from the constructor argument
	DWORD originalOptions;      // copy of the constructor argument
	DWORD unused_0x50;
	DWORD childReady;      // set by an object it creates; 1 when ready
	DWORD unused_0x58;
	DWORD finishTime;      // CPlayer::finishTime
	DWORD staminaBonus;
	DWORD finishTimeTimes10; // finishTime * 10
	DWORD itemBonus;
	DWORD cansBonus;
	DWORD playerScore;
	DWORD scoreRank;      // score rank (Jet Tech)
	DWORD timeRank;      // time rank (the other test runs)
	DWORD rank;
	DWORD stageIndex;
	DWORD stageId;      // stage id
	DWORD scoreIndex;      // stage index
	DWORD clearType;      // clear type (4-5 mission, 9-12 test runs)
	UINT  state;      // state
	DWORD frameCount;      // frame counter
	DWORD unused_0x98;
	DWORD clockId;      // action id of the CMissionClock
	DWORD controllerId;      // player
	int   padId;
	eACTID childIds[2];  // action ids of two children
	DWORD revealFlags;      // flag bits
	DWORD totalScore;
	eACTID ownerId;     // action id of the creator

	CClearScreen(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, eACTID windowId, UINT flags);
	virtual ~CClearScreen();
	virtual void Exec0Default();
	virtual void Exec0Event();                      // inline, folded into 0x000AECC0
	virtual void DrawListEvent(unsigned);           // inline, folded into 0x000B3DE0
	virtual void Exec0CoveredPause();               // inline, folded into 0x000AECC0
	virtual void DrawListCoveredPause(unsigned);    // inline, folded into 0x000B3DE0

	BOOL IsAPressed();
	void FinishChildren();
	void ConfirmPad();
	UINT NextState(UINT current);
	void Close();
	BOOL IsOnlyPlayerCounted(int clearType, int charId);
	DWORD FindStageIndex();
	void AddPlayerHighScore();
};

#endif

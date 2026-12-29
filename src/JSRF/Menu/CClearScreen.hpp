/* JSRF Decompilation: JSRF/Menu/CClearScreen.hpp
CClearScreen, the clear screen of a test run (Jet Graffiti, Jet Tech, Jet Dash, Jet Flag). It works out the
rank, enters it in the save data and shows the lines of the result one after the other.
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

// The steps of the clear screen: NextState goes through those that the options name
enum eCLEARSTATE {
	eCLEARSTATE_START,
	eCLEARSTATE_BARS,
	eCLEARSTATE_CAPTION,
	eCLEARSTATE_STAGENAME,
	eCLEARSTATE_RANK,
	eCLEARSTATE_TIME,
	eCLEARSTATE_SCORE,
	eCLEARSTATE_STAMINA,
	eCLEARSTATE_CANS,
	eCLEARSTATE_ITEMS,
	eCLEARSTATE_TOTAL,
	eCLEARSTATE_TIMERANK,
	eCLEARSTATE_SCORERANK,
	eCLEARSTATE_TAGCOUNTS,
	eCLEARSTATE_FLAGCOUNTS,
	eCLEARSTATE_SKIPPED,      // to the end by A
	eCLEARSTATE_WAITSFORA,
	eCLEARSTATE_PADGIVENBACK,
	eCLEARSTATE_OVER
};

// What the clear screen shows
enum eCLEAROPTION {
	eCLEAROPTION_PERFECT          = 1 <<  5,
	eCLEAROPTION_TIMEUP           = 1 <<  6,
	eCLEAROPTION_GAMESET          = 1 <<  7,
	eCLEAROPTION_NOBUTTON         = 1 <<  8, // A does not close it
	eCLEAROPTION_FLAGCOUNTS       = 1 <<  9,
	eCLEAROPTION_TAGCOUNTS        = 1 << 10,
	eCLEAROPTION_CLOCKINWINDOW    = 1 << 11,
	eCLEAROPTION_LARGECLOCK       = 1 << 12,
	eCLEAROPTION_CLOSESITSELF     = 1 << 13, // after 300 frames
	eCLEAROPTION_GRAFFITICOMPLETE = 1 << 14,
	eCLEAROPTION_GIVESPADBACK     = 1 << 15,
	eCLEAROPTION_FINISH           = 1 << 16,
	eCLEAROPTION_SCORERANK        = 1 << 17,
	eCLEAROPTION_TOTAL            = 1 << 18,
	eCLEAROPTION_ITEMS            = 1 << 19,
	eCLEAROPTION_CANS             = 1 << 20,
	eCLEAROPTION_STAMINA          = 1 << 21,
	eCLEAROPTION_SCORE            = 1 << 22,
	eCLEAROPTION_TIMERANK         = 1 << 23,
	eCLEAROPTION_TIME             = 1 << 24,
	eCLEAROPTION_RANK             = 1 << 25,
	eCLEAROPTION_GRAFFITICLEARED  = 1 << 26,
	eCLEAROPTION_STAGENAME        = 1 << 27,
	eCLEAROPTION_YOUWIN           = 1 << 28,
	eCLEAROPTION_CLEARED          = 1 << 29, // as with no caption bit
	eCLEAROPTION_BARS             = 1 << 30,
	eCLEAROPTION_BARSATONCE       = 1 << 31
};

enum eCLEARREVEAL {
	eCLEARREVEAL_TOTALDONE   = 1 << 16,
	eCLEARREVEAL_CANSDONE    = 1 << 17,
	eCLEARREVEAL_ITEMSDONE   = 1 << 18,
	eCLEARREVEAL_SCOREDONE   = 1 << 19,
	eCLEARREVEAL_STAMINADONE = 1 << 20,
	eCLEARREVEAL_TOTAL       = 1 << 23,
	eCLEARREVEAL_CANS        = 1 << 24,
	eCLEARREVEAL_ITEMS       = 1 << 25,
	eCLEARREVEAL_STAMINA     = 1 << 26,
	eCLEARREVEAL_SCORE       = 1 << 27,
	eCLEARREVEAL_TIME        = 1 << 28,
	eCLEARREVEAL_BARSDONE    = 1 << 29,
	eCLEARREVEAL_ALLATONCE   = 1 << 30
};

enum eCLEARSTATUS {
	eCLEARSTATUS_PADGIVENBACK  = 1 << 29,
	eCLEARSTATUS_CLOSEDBYOWNER = 1 << 30
};

// The clear screen (vtable 0x001CCB68, 0xBC bytes)
struct CClearScreen : CActBase {
	DWORD statusFlags;      // eCLEARSTATUS
	DWORD options;      // eCLEAROPTION, from the constructor argument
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
	DWORD clearType;      // eMISSIONTYPE
	UINT  state;      // eCLEARSTATE
	DWORD frameCount;      // frame counter
	DWORD unused_0x98;
	DWORD clockId;      // action id of the CMissionClock
	DWORD controllerId;      // player
	int   padId;
	eACTID childIds[2];  // action ids of two children
	DWORD revealFlags;      // eCLEARREVEAL
	DWORD totalScore;
	eACTID ownerId;     // action id of the creator

	CClearScreen(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, eACTID windowId, UINT flags);
	virtual ~CClearScreen();
	virtual void Exec0Default();
	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned);
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned);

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

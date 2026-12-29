/* JSRF Decompilation: JSRF/Mission/MissionClock.hpp
CMissionClock (vtable 0x001D23F0), a clock of a mission's window: minutes, seconds and hundredths of two
digits each.
*/

#ifndef MISSIONCLOCK_HPP
#define MISSIONCLOCK_HPP

#include "../Hud/CRacePlace.hpp"   // the quad object and the glyph tables

// Where the clock stands, by player + 4 * the number of cameras
extern float g_clockOrigins[20][3];
// Where the digits and the separators stand, by pair + 2 * type
extern float g_clockMinutePositions[14][2];
extern float g_clockSecondPositions[14][2];
extern float g_clockHundredthPositions[14][2];
extern float g_clockSeparatorPositions[14][2];

struct CMissionClock : CActBase {
	// hidden
	enum {
		HIDDEN = 1 << 31
	};

	// flags
	enum {
		IN_WINDOW = 1 << 31 // the clock stands in the window of the owner's player
	};

	DWORD           flags;          // 0x44
	DWORD           hidden;         // 0x48, HIDDEN
	CQuadBatch *   quad;           // 0x4C
	int             digits[3][4];   // 0x50, two each for the minutes, seconds and hundredths
	float           total;          // 0x80, in frames
	float           time;           // 0x84, in seconds, -1 at first
	DWORD           unused_0x88;
	MenuVertex  separator[4];   // 0x8C
	MenuVertex  glyph[4];       // 0xEC
	float           yOffset;        // 0x14C
	int             texIndex;       // 0x150
	UINT            saved;          // 0x154, the number of quads in the batch
	DWORD           colour;         // 0x158
	DWORD           playerKnown;    // always 0: the player is looked up in every frame
	int             type;           // 0x160, the row of the tables and how the time is set
	DWORD           wholeSeconds;
	DWORD           unused_0x168;
	eACTID          ownerId;        // 0x16C
	int             player;         // 0x170, the owner's viewport

	CMissionClock(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD frames, int kind, DWORD wholeSeconds, eACTID ownerId, DWORD flags);
	virtual ~CMissionClock();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void SetTimeFromTotal();
	void SetTimeFromCounter();
};

// The method that sets the time, by kind: SetTimeFromTotal for 0, 1 and 4 to 6, SetTimeFromCounter for 2 and 3
extern void (CMissionClock::* g_missionClockMethods[7])();

void __cdecl SetClockHidden(CMissionClock * clock, BOOL hidden);

int __cdecl tint(float x);

#endif

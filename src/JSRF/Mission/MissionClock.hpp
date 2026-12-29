/* JSRF Decompilation: JSRF/Mission/MissionClock.hpp
CMissionClock (vtable 0x001D23F0), a clock of a mission's window: minutes, seconds and hundredths of two
digits each.
*/

#ifndef MISSIONCLOCK_HPP
#define MISSIONCLOCK_HPP

#include "../Hud/CRacePlace.hpp"   // the quad object and the glyph tables

// Where the clock sits: x and y of the origin per (player + 4 * cameras allocated), 12 bytes each
extern float g_clockOrigins[20][3];
// Offsets of the glyphs by (pair + 2 * type): minutes, seconds, hundredths, separator (8 bytes each)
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
	DWORD           hidden;         // 0x48, SetClockHidden
	CQuadBatch *   quad;           // 0x4C, draws the glyphs
	int             digits[3][4];   // 0x50, minutes, seconds, hundredths: WriteDigits with 2 digits
	float           total;          // 0x80, in frames
	float           time;           // 0x84, in seconds, -1 at first
	DWORD           unused_0x88;          // 0
	MenuVertex  separator[4];   // 0x8C
	MenuVertex  glyph[4];       // 0xEC
	float           yOffset;        // 0x14C, 0 or 40
	int             texIndex;       // 0x150, FileGet(eFILETYPE_SPRNORM, 0, 0, 0)
	UINT            saved;          // 0x154, state of the quad object
	DWORD           colour;         // 0x158
	DWORD           playerKnown;    // only ever 0: the player is looked up in every frame
	int             type;           // 0x160, the row of the tables and the method that sets the time
	DWORD           wholeSeconds;
	DWORD           unused_0x168;          // 0
	eACTID          ownerId;        // 0x16C
	int             player;         // 0x170, the owner's viewport (CMissionWindow::GetViewportIndex)

	CMissionClock(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD frames, int kind, DWORD wholeSeconds, eACTID ownerId, DWORD flags);
	virtual ~CMissionClock();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// The clock runs in the other states too
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void SetTimeFromTotal();
	void SetTimeFromCounter();
};

// The method that sets the time, by kind: SetTimeFromTotal for 0, 1 and 4 to 6, SetTimeFromCounter for 2 and 3
extern void (CMissionClock::* g_missionClockMethods[7])();

// Hides (hidden) or shows the clock
void __cdecl SetClockHidden(CMissionClock * clock, BOOL hidden);

int __cdecl tint(float x);

#endif

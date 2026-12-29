/* JSRF Decompilation: JSRF/Hud/CLapCounter.hpp
CLapCounter, the laps in a player's window: the lap, a slash and the number of laps.
*/

#ifndef CLAPCOUNTER_HPP
#define CLAPCOUNTER_HPP

#include "CRacePlace.hpp"   // the quad object, the tables of glyphs

#include "../Mission/MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

// Where the two numbers sit; g_lapLayoutOffsets by player + 4 * the number of cameras
extern float g_lapDigitX;
extern float g_lapDigitY;
extern float g_lapsDigitX;
extern float g_lapsDigitY;
extern float g_lapLayoutOffsets[][3];

struct CLapCounter : CActBase {
	enum {
		PHASE_NEW,
		PHASE_PLACES, // the strips in the window
		PHASE_SHOWS,
		PHASE_ENDS
	};

	CQuadBatch *   quad;           // 0x44
	int             lap;            // 0x48
	int             lapMade;        // 0x4C
	int             laps;           // 0x50, from FillPauseSummary
	MenuVertex  vertices[4][4]; // 0x54, four quads
	int             texIndex;       // 0x1D4
	UINT            saved;          // 0x1D8, the number of quads in the batch
	int             player;         // 0x1DC, the owner's viewport
	DWORD           unused_0x1E0;
	int             phase;          // 0x1E4, PHASE_
	DWORD           unused_0x1E8;
	int             alpha;          // 0x1EC
	eACTID          ownerId;        // 0x1F0

	CLapCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CLapCounter();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

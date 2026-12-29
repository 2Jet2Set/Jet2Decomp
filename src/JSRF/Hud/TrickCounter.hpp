/* JSRF Decompilation: JSRF/Hud/TrickCounter.hpp
CTrickCounter, the number of tricks in a combo in a player's window, four digits. It slides in, is shown for
120 frames and fades out.
*/

#ifndef TRICKCOUNTER_HPP
#define TRICKCOUNTER_HPP

#include "CRacePlace.hpp"   // the quad object and the glyph tables

// Where the four digits sit; nothing reads y
extern float g_trickDigitPositions[4][2];

struct CTrickCounter : CActBase {
	enum {
		STATE_NEW,
		STATE_SLIDES_IN = 2,
		STATE_WAITS,
		STATE_FADES_OUT = 5,
		STATE_ENDS
	};

	CQuadBatch *   quad;            // 0x44
	int             digits[4];       // 0x48, of value, -1 for none
	int             shown;           // 0x58, the value of the digits
	int             value;           // 0x5C
	MenuVertex  label[4];        // 0x60
	MenuVertex  vertices[4];     // 0xC0, one glyph
	int             texIndex;        // 0x120
	UINT            saved;           // 0x124, the number of quads in the batch
	int             kind;            // 0x128, the row of g_textRowPositions
	UINT            state;           // 0x12C
	UINT            counter;         // 0x130
	float           alpha;           // 0x134
	eACTID          ownerId;         // 0x138, the window of the player
	float           slide;           // 0x13C, 0 hidden to the left, 1 in place

	CTrickCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, eACTID ownerId);
	virtual ~CTrickCounter();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

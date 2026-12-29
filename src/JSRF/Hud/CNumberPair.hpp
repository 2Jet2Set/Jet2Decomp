/* JSRF Decompilation: JSRF/Hud/CNumberPair.hpp
CNumberPair, the enemies defeated out of all of them, in a player's window: two digits each, with a slash
between. It is shown for 120 frames and fades out.
*/

#ifndef CNUMBERPAIR_HPP
#define CNUMBERPAIR_HPP

#include "CLapCounter.hpp"   // the quad object, the tables of glyphs

// Where the four digits sit, then the slash
extern float g_numberPairPlaces[][2];

struct CNumberPair : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS = 2,
		STATE_FADES_OUT,
		STATE_ENDS
	};

	CQuadBatch *   quad;            // 0x44
	int             count;           // 0x48
	int             total;           // 0x4C
	int             countDigits[2];  // 0x50, of count, -1 for none
	int             totalDigits[2];  // 0x58, of total, 0 in front
	MenuVertex  vertices[4];     // 0x60, one glyph
	MenuVertex  slash[4];        // 0xC0
	int             texIndex;        // 0x120
	UINT            saved;           // 0x124, the number of quads in the batch
	DWORD           unused_0x128;
	UINT            state;           // 0x12C
	UINT            counter;         // 0x130
	float           alpha;           // 0x134
	eACTID          ownerId;         // 0x138

	CNumberPair(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int first, int second);
	virtual ~CNumberPair();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

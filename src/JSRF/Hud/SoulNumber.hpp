/* JSRF Decompilation: JSRF/Hud/SoulNumber.hpp
CSoulNumber, the number of the graffiti soul that a player has just found, three digits. It plays a sound, is
shown for 120 frames and fades out.
*/

#ifndef SOULNUMBER_HPP
#define SOULNUMBER_HPP

#include "TrickName.hpp"   // the quad object, the tables of glyphs, g_textRowPositions
void __cdecl PlaySystemSound(UINT soundId);

// Where the digits sit
extern float g_counterDigitOffsets[3][2];

struct CSoulNumber : CActBase {
	enum {
		STATE_NEW,
		STATE_WRITES_DIGITS,
		STATE_WAITS = 3,
		STATE_FADES_OUT = 5,
		STATE_ENDS
	};

	CQuadBatch *   quad;            // 0x44
	int             digits[3];       // 0x48, of value, 0 in front
	MenuVertex  label[4];        // 0x54
	MenuVertex  vertices[4];     // 0xB4, one glyph
	int             texIndex;        // 0x114
	UINT            saved;           // 0x118, the number of quads in the batch
	int             value;           // 0x11C, from 1
	int             shown;           // 0x120, the value of the digits
	int             row;             // 0x124, the row of g_textRowPositions
	UINT            state;           // 0x128
	UINT            counter;         // 0x12C
	int             alpha;           // 0x130, 0xFF to 0
	eACTID          ownerId;         // 0x134, the window of the player

	CSoulNumber(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row, eACTID ownerId);
	virtual ~CSoulNumber();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListFreezeCam(unsigned phase) { DrawListDefault(phase); }
};

#endif

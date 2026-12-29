/* JSRF Decompilation: JSRF/Hud/TrickCounter.hpp
CTrickCounter, the number of tricks in a combo in a player's window, four digits. It slides in, is shown for
120 frames and fades out.
*/

#ifndef TRICKCOUNTER_HPP
#define TRICKCOUNTER_HPP

#include "CRacePlace.hpp"   // the quad object and the glyph tables

// Where the glyphs of the four digits are put (x, and a y that nothing reads)
extern float g_trickDigitPositions[4][2];

struct CTrickCounter : CActBase {
	CQuadBatch *   quad;            // 0x44, g_drawFactory slot 0x24
	int             digits[4];       // 0x48, glyph per digit (-1 none) of value, WriteDigits with 4 digits
	int             shown;           // 0x58, value when the digits were made
	int             value;           // 0x5C, owner's GetPlayerWord(10)
	MenuVertex  label[4];        // 0x60, the label
	MenuVertex  vertices[4];     // 0xC0, one glyph
	int             texIndex;        // 0x120, FileGet(eFILETYPE_SPRNORM, 0, 0, 0)
	UINT            saved;           // 0x124, state of the quad object
	int             kind;            // 0x128, the row of g_textRowPositions
	UINT            state;           // 0x12C
	UINT            counter;         // 0x130
	float           alpha;           // 0x134
	eACTID          ownerId;         // 0x138, the object that counts
	float           slide;           // 0x13C, 0 hidden to the left, 1 in place

	CTrickCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, eACTID ownerId);   // 0x00101BE0
	virtual ~CTrickCounter();                                       // 0x00101D60, scalar deleting destructor 0x001022A0
	virtual void Exec0Default();                                   // 0x00101DC0
	virtual void DrawListDefault(unsigned phase);                // 0x00101F20

	// Inline slots (the Exec0 passes of the other states call Exec0Default; the draw slots are the base body)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

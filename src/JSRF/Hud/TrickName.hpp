/* JSRF Decompilation: JSRF/Hud/TrickName.hpp
CTrickName, the name of the trick just scored in a player's window. It slides in, is shown for 120 frames and
fades out.
*/

#ifndef TRICKNAME_HPP
#define TRICKNAME_HPP

#include "CNumberPair.hpp"   // the quad object, drawText, the tables of glyphs

// The names of the tricks by language, then by trick (grind: three groups of 23)
extern char ** airTrickNames[5];
extern char ** grindTrickNames[5];
extern char ** invertTrickNames[5];

struct CTrickName : CActBase {
	enum {
		STATE_NEW,
		STATE_SLIDES_IN = 2,
		STATE_WAITS,
		STATE_FADES_OUT = 5,
		STATE_ENDS
	};

	int     trick;          // 0x44, the parent's word at 0x16DC (the index of the trick)
	DWORD   unused_0x48;
	int     kind;           // 0x4C, the parent's word at 0x16E0: 3 invert, negative air, else the grind group
	DWORD   unused_0x50;
	int     row;            // 0x54, constructor argument 4, the row of g_textRowPositions
	UINT    state;          // 0x58
	UINT    counter;        // 0x5C
	float   alpha;          // 0x60
	float   slide;          // 0x64, 0 hidden to the left, 1 in place

	CTrickName(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row);
	virtual ~CTrickName();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots (the Exec0 passes of the other states call Exec0Default; the draw slots are the base body)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

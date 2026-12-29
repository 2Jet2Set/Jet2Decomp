/* JSRF Decompilation: JSRF/Hud/TrickName.hpp
CTrickName, the name of the trick just scored in a player's window. It slides in, is shown for 120 frames and
fades out.
*/

#ifndef TRICKNAME_HPP
#define TRICKNAME_HPP

#include "CNumberPair.hpp"   // the quad object, drawText, the tables of glyphs

// By language, then by trick; those of the grinds are three groups of 23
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

	int     trick;          // 0x44, CMissionWindow::trick
	DWORD   unused_0x48;
	int     kind;           // 0x4C, CMissionWindow::trickKind: 3 an invert, below 0 in the air, else a grind
	DWORD   unused_0x50;
	int     row;            // 0x54, the row of g_textRowPositions
	UINT    state;          // 0x58
	UINT    counter;        // 0x5C
	float   alpha;          // 0x60
	float   slide;          // 0x64, 0 hidden to the left, 1 in place

	CTrickName(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row);
	virtual ~CTrickName();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

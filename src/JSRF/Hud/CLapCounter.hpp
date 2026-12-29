/* JSRF Decompilation: JSRF/Hud/CLapCounter.hpp
Declarations for the object at 0x00103040 (see CLapCounter.cpp): the action
CLapCounter (vtable 0x001D1E58, 16 slots), the larger relative of
CRacePlace (CRacePlace): four glyph quads instead of two, for the player of
a mission-manager window.
*/

#ifndef CLAPCOUNTER_HPP
#define CLAPCOUNTER_HPP

#include "CRacePlace.hpp"   // the quad object, the tables of glyphs

#include "../Mission/MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

// Offsets of the strips by the camera layout (x, then y)
extern float g_lapDigitX;
extern float g_lapDigitY;
extern float g_lapsDigitX;
extern float g_lapsDigitY;
extern float g_lapLayoutOffsets[][3];
extern float g_slashX;
extern float g_slashY;
extern float g_slashWidth;
extern float g_slashHeight;
extern HudGlyph g_slashGlyph;

struct CLapCounter : CActBase {
	CQuadBatch *   quad;           // 0x44, g_drawFactory slot 0x24 (kind 4)
	int             lap;            // 0x48, owner's GetPlayerWord(9)
	int             lapMade;        // 0x4C
	int             laps;           // 0x50, the 4th dword of the block that FillPauseSummary fills: the row of g_hudDigitGlyphs
	MenuVertex  vertices[4][4]; // 0x54, four quads
	int             texIndex;       // 0x1D4, FileGet(eFILETYPE_SPRNORM, 0, 0, 0)
	UINT            saved;          // 0x1D8, state of the quad object
	int             player;         // 0x1DC, the owner's viewport (CMissionWindow::GetViewportIndex)
	DWORD           unused_0x1E0;
	int             phase;          // 0x1E4
	DWORD           unused_0x1E8;
	int             alpha;          // 0x1EC, 0xFF
	eACTID          ownerId;        // 0x1F0, constructor argument 4

	CLapCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);            // 0x00103040
	virtual ~CLapCounter();                                                // 0x00103560, scalar deleting destructor 0x00103D40
	virtual void Exec0Default();                                   // 0x001035C0
	virtual void DrawListDefault(unsigned phase);                // 0x00103AE0

	// Inline slots (the Exec0 passes of the other states call Exec0Default)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

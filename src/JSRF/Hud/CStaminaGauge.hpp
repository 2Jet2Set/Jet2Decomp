/* JSRF Decompilation: JSRF/Hud/CStaminaGauge.hpp
CStaminaGauge, the stamina in a player's window: a frame, a fill as long as value / maximum, caps and a row of
ticks.
*/

#ifndef CSTAMINAGAUGE_HPP
#define CSTAMINAGAUGE_HPP

#include "SoulNumber.hpp"   // the quad object, the tables of glyphs

// A part of the gauge: where it sits in the window, its picture and its size
struct HudCell {
	float       x;
	float       y;
	HudGlyph glyph;
	float       width;
	float       height;
};
extern HudCell g_hudCells[6];

// By player + 4 * the number of cameras
extern D3DVECTOR g_gaugeLayoutOffsets[20];
// By character
extern float g_gaugeWidthScales[24];

struct CStaminaGauge : CActBase {
	CQuadBatch *   quad;           // 0x44
	MenuVertex  vertices[6][4]; // 0x48, the frame, the fill, its end, a tick, the left and the right cap
	int             texIndex;       // 0x288
	int             phase;          // 0x28C, 0 first pass, 1 made, 2 follows the value
	UINT            character;      // 0x290, the row of g_gaugeWidthScales
	float           value;          // 0x294, at most maximum
	float           maximum;        // 0x298
	float           valueAtStart;
	DWORD           unused_0x2A0;
	int             player;         // 0x2A4, the owner's viewport
	int             slot;           // 0x2A8, 0 or 12 with more than one camera: from eHUDGLYPH_GAUGE on
	int             cell;           // 0x2AC, 0 or 3, the first row in g_hudCells
	UINT            ticks;          // 0x2B0, 46, or 30 with more than one camera
	eACTID          ownerId;        // 0x2B4

	CStaminaGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CStaminaGauge();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

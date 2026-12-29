/* JSRF Decompilation: JSRF/Hud/SpeedGauge.hpp
CSpeedGauge, the speed in a player's window: a bar that fills up and goes from blue to red.
*/

#ifndef SPEEDGAUGE_HPP
#define SPEEDGAUGE_HPP

#include "CStaminaGauge.hpp"   // the quad object, the tables of glyphs, g_alphaBlendEnabled
#include "../Mission/CMissionWindow.hpp"   // CMissionWindow (the owner)

// (int)x
int __cdecl tint(float x);

// The parts of the bar; 0 and 6 are used
extern HudCell g_fillBarCells[];

struct CSpeedGauge : CActBase {
	CQuadBatch *   quad;           // 0x44, the bar
	MenuVertex  vertices[3][4]; // 0x48, the frame, the fill and its cap
	CQuadBatch *   outline;        // 0x168
	MenuVertex  lines[4];       // 0x16C, of the outline
	int             texIndex;       // 0x1CC
	float           value;          // 0x1D0
	float           maximum;        // 0x1D4
	eACTID          ownerId;        // 0x1D8

	CSpeedGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CSpeedGauge();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

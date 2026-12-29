/* JSRF Decompilation: JSRF/Menu/ScreenBars.hpp
CScreenBars, two bars that slide in from the top and the bottom of the screen and out again.
*/

#ifndef SCREENBARS_HPP
#define SCREENBARS_HPP

#include "../Event/Action.hpp"
#include "../Core/CBatchBuffer.hpp" // g_texIndexPerStage
#include "../../MUSASHI/MMath.hpp"

// A vertex of the bars as the quad batch draws it
struct BarVertex {
	float x;
	float y;
	DWORD diffuse;     // 0x08, the alpha is in the top byte
	DWORD specular;    // 0x0C
	float u;
	float v;
};

#include "../../MUSASHI/CQuadBatch.hpp"

struct CScreenBars : CActBase {
	// Where the bars should be (target)
	enum {
		PLACE_OFF,  // off the screen
		PLACE_BARS, // of 100 pixels
		PLACE_COVER // the whole screen
	};

	enum {
		STATE_NEW,
		STATE_STANDS,
		STATE_MOVES,
		STATE_ENDS
	};

	// closeFlags
	enum {
		CLOSE_AT_END = 1 << 31 // of the move
	};

	UINT                 closeFlags;       // 0x44, CLOSE_AT_END
	CQuadBatch *  quads;          // 0x48
	BarVertex   top[4];         // 0x4C
	BarVertex   bottom[4];      // 0xAC
	int                  target;      // 0x10C, PLACE_
	int                  lastTarget;      // 0x110, the one they reached last
	int                  state;          // 0x114
	int                  unused_0x118;     // 0x118
	float                step;      // 0x11C, a frame
	float                moveFrames;      // 0x120, that a move takes
	float                moveEnd;      // 0x124, where the move ends
	float                depth;      // 0x128, the sort key
	float                alpha;      // 0x12C

	CScreenBars(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int target, float depth, UINT closeFlags);
	virtual ~CScreenBars();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void SetBarVertices();
};

#define BARS() ((CScreenBars *)g_lpActMan->GetAction(eACTID_SCREENBARS))

void __cdecl SetBarsTarget(int target);
void __cdecl SetBarsFrames(float frames);
void __cdecl SetBarsAlpha(float alpha);
void __cdecl CloseBars(float frames);

#endif

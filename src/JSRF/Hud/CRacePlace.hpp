/* JSRF Decompilation: JSRF/Hud/CRacePlace.hpp
CRacePlace, the place in the race in a player's window.
*/

#ifndef CRACEPLACE_HPP
#define CRACEPLACE_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, MenuVertex, and CCaption.hpp
#include "CTextBox.hpp"   // rint, WriteDigits

extern BOOL g_alphaBlendEnabled;

#include "HudQuad.hpp"
#include "HudLayout.hpp"

// By player + 4 * the number of cameras
extern float g_placeDigitX;
extern float g_placeDigitY;
extern float g_placeLayoutOffsets[20][3];

struct CRacePlace : CActBase {
	enum {
		PHASE_NEW,
		PHASE_PLACES, // the strips in the window
		PHASE_SHOWS,
		PHASE_ENDS
	};

	CQuadBatch *   quad;           // 0x44
	int             place;          // 0x48, from 0
	int             placeMade;      // 0x4C, the place of the quads
	MenuVertex  vertices[2][4]; // 0x50
	int             texIndex;       // 0x110
	UINT            saved;          // 0x114, the number of quads in the batch
	int             player;         // 0x118, the owner's viewport
	DWORD           unused_0x11C;
	int             phase;          // 0x120, PHASE_
	DWORD           unused_0x124;
	int             alpha;          // 0x128
	eACTID          ownerId;        // 0x12C

	CRacePlace(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CRacePlace();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

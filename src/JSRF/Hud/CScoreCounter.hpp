/* JSRF Decompilation: JSRF/Hud/CScoreCounter.hpp
CScoreCounter, the score in a player's window, seven digits. When the score changes, the digits that differ
roll up by 19 pixels in 20 steps.
*/

#ifndef CSCORECOUNTER_HPP
#define CSCORECOUNTER_HPP

#include "../Mission/CMissionWindow.hpp"   // CMissionWindow (the window), CModel, MenuVertex
#include "CRacePlace.hpp"   // quad objects and glyph tables
#include "CTextBox.hpp"   // rint, WriteDigits

extern BOOL g_alphaBlendEnabled;

// Where the seven digits sit, and the viewport of each window
extern float  g_digitPositions[][2];
extern D3DRECT g_playerViewports[];

struct CScoreCounter : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS,    // for a new number
		STATE_ROLLS = 3
	};

	CQuadBatch *   quad;            // 0x44
	UINT            saved;           // 0x48, the number of quads in the batch
	int             digits[7];       // 0x4C, of shown, -1 for none
	int             next[7];         // 0x68, of value, -1 where the digit stays
	BYTE            pad_0x84[0xA0 - 0x84];
	int             shown;           // 0xA0
	int             value;           // 0xA4
	MenuVertex  label[4];        // 0xA8
	MenuVertex  vertices[4];     // 0x108, one glyph
	int             texIndex;        // 0x168
	UINT            state;           // 0x16C
	UINT            counter;         // 0x170
	float           slide;           // 0x174, how far the digits have rolled, up to 19 pixels
	eACTID          ownerId;         // 0x178

	CScoreCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CScoreCounter();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

/* JSRF Decompilation: JSRF/Hud/CComboScore.hpp
CComboScore, the trick score, the multiplier and the combo score in a player's window.
*/
#ifndef CCOMBOSCORE_HPP
#define CCOMBOSCORE_HPP

#include "../Event/Action.hpp"


struct CComboScore : CActBase {
	enum {
		STATE_NEW,
		STATE_SUM_FADES_IN,
		STATE_SLIDES_IN,
		STATE_WAITS,
		STATE_SLIDES_AGAIN,
		STATE_FADES_OUT,
		STATE_ENDS
	};

	CQuadBatch *   quad;           // 0x44
	int             trickDigits[4]; // 0x48, of trickScore, -1 for none
	int             multiplierDigits[4]; // 0x58, of multiplier
	int             comboDigits[4]; // 0x68, of comboScore, written with eight digits; four are drawn
	BYTE            pad_0x78[0x88 - 0x78];
	int             trickScore;     // 0x88
	int             shownTrickScore; // 0x8C, the trickScore of the digits
	int             multiplier;     // 0x90
	int             shownMultiplier; // 0x94
	int             comboScore;     // 0x98
	int             shownComboScore; // 0x9C
	MenuVertex  vertices[4];    // 0xA0, one glyph
	int             texIndex;       // 0x100
	UINT            saved;          // 0x104, the number of quads in the batch
	int             kind;           // 0x108, the row of g_textRowPositions
	UINT            state;          // 0x10C
	UINT            counter;        // 0x110
	float           alpha;          // 0x114
	float           slide;          // 0x118, 0 hidden to the left, 1 in place
	float           alpha2;         // 0x11C
	eACTID          ownerId;        // 0x120, the object that counts

	CComboScore(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int row, eACTID ownerId);
	virtual ~CComboScore();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif

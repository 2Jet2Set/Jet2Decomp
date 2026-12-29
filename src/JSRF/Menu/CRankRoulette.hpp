/* JSRF Decompilation: JSRF/Menu/CRankRoulette.hpp
CRankRoulette, the roulette of the six rank pictures on the clear screen: it steps through them, then fades in
the one of the rank.
*/

#ifndef CRANKROULETTE_HPP
#define CRANKROULETTE_HPP

#include "../Hud/CCaption.hpp"   // CModel, LightStack, sprites and FileGet
#include "../../MUSASHI/MMatrix.hpp"


struct CRankRoulette : CActBase {
	enum {
		STATE_NEW,
		STATE_TURNS,
		STATE_TURNS_TO_RANK,
		STATE_FADES_IN,
		STATE_SHOWN,
		STATE_ENDS
	};

	UINT              rank;          // 0x44, constructor argument 4: the picture it stops at (0: the first)
	UINT              spin;          // 0x48, constructor argument 5: 0 shows the rank at once
	UINT              index;         // 0x4C, the sprite that shows
	CModel *  sprites[6];      // 0x50, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xF4 + n), flag 1 set
	UINT              state;         // 0x68
	UINT              counter;       // 0x6C, frames of a step (10)
	UINT              loops;         // 0x70, rounds of the six sprites (4)
	D3DVECTOR         position;      // 0x74, g_spriteOrigins[1][0]
	float             fade;          // 0x80, 0 to 1 in STATE_FADES_IN

	CRankRoulette(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT rank, UINT spin);
	virtual ~CRankRoulette();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots (the events call Exec0Default and DrawListDefault; the other slots are the base bodies)
	void Exec0Event()                    { Exec0Default(); }
	void DrawListEvent(unsigned phase) { DrawListDefault(phase); }

	void StopAtRank();
	int  IsRankShown();
};

#endif

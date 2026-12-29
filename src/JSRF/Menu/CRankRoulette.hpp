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

	UINT              rank;          // 0x44, the picture it stops at
	UINT              spin;          // 0x48, 0: shows the rank at once
	UINT              index;         // 0x4C, the picture that shows
	CModel *  sprites[6];      // 0x50
	UINT              state;         // 0x68
	UINT              counter;       // 0x6C, frames of the step, up to 10
	UINT              loops;         // 0x70, rounds, up to 4
	D3DVECTOR         position;      // 0x74
	float             fade;          // 0x80, 0 to 1 in STATE_FADES_IN

	CRankRoulette(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT rank, UINT spin);
	virtual ~CRankRoulette();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()                    { Exec0Default(); }
	void DrawListEvent(unsigned phase) { DrawListDefault(phase); }

	void StopAtRank();
	int  IsRankShown();
};

#endif

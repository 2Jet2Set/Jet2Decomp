/* JSRF Decompilation: JSRF/Menu/CRankRoulette.hpp
Declarations for the object at 0x0010F870 (see CRankRoulette.cpp): the action
CRankRoulette (vtable 0x001D2538, 16 slots), the roulette of the six rank pictures of the clear screen
(SPRNORM files 0xF4 to 0xF9): it steps through them, then fades in the one of the rank and
holds it.
*/

#ifndef CRANKROULETTE_HPP
#define CRANKROULETTE_HPP

#include "../Hud/CCaption.hpp"   // CModel, LightStack, sprites and FileGet
#include "../../MUSASHI/MMatrix.hpp"

extern D3DVECTOR g_spriteOrigin;

struct CRankRoulette : CActBase {
	UINT              rank;          // 0x44, constructor argument 4: the picture it stops at (0: the first)
	UINT              spin;          // 0x48, constructor argument 5: 0 shows the rank at once
	UINT              index;         // 0x4C, the sprite that shows
	CModel *  sprites[6];      // 0x50, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xF4 + n), flag 1 set
	UINT              state;         // 0x68, 0 starts, 1 steps, 2 steps up to rank, 3 fades, 4 holds, 5 deletes
	UINT              counter;       // 0x6C, frames of a step (10)
	UINT              loops;         // 0x70, rounds of the six sprites (4)
	D3DVECTOR         position;      // 0x74, g_spriteOrigin
	float             fade;          // 0x80, 0 to 1 in state 3

	CRankRoulette(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT rank, UINT spin);     // 0x0010F870
	virtual ~CRankRoulette();                                       // 0x0010F950, scalar deleting destructor 0x0010FD10
	virtual void Exec0Default();                                   // 0x0010F960
	virtual void DrawListDefault(unsigned phase);                // 0x0010FA60

	// Inline slots (the events call Exec0Default and DrawListDefault; the other slots are the base bodies)
	void Exec0Event()                    { Exec0Default(); }
	void DrawListEvent(unsigned phase) { DrawListDefault(phase); }

	void StopAtRank();
	int  IsRankShown();
};

#endif

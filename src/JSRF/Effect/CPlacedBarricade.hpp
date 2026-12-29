/* JSRF Decompilation: JSRF/Effect/CPlacedBarricade.hpp
Declarations for the object at 0x000DB3E0 (see CPlacedBarricade.cpp): the effect
CPlacedBarricade (vtable 0x001CE740, 0x80 bytes), a placed model with three parts
that plays an animation and has an object collision.
*/

#ifndef CPLACEDBARRICADE_HPP
#define CPLACEDBARRICADE_HPP

#include <math.h>
#include "../Stage/CBarricade.hpp" // BarricadeFile, PlacementRecord, PlacementList, Progress
#include "../Stage/CFallingStageObjects.hpp" // ObjectCollisionEntry
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// The effect (0x80 bytes). It reads the same file entry and placement
// records as CBarricade.
struct CPlacedBarricade : CActBase {
	D3DVECTOR                position;    // 0x44
	Angles       angles;      // 0x50
	BYTE                     pad_0x5C[4];
	Progress *               model1;      // 0x60
	Progress *               model2;      // 0x64
	Progress *               model3;      // 0x68
	float                    light;       // 0x6C, from LightStack::LightValue
	Motion *                  animation;   // 0x70
	float                    frame;       // 0x74
	ObjectCollisionEntry objectCollision; // 0x78

	CPlacedBarricade(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PlacementRecord * placement);
	virtual ~CPlacedBarricade();                                // 0x000DB520, scalar deleting destructor 0x000DB820
	virtual void Exec0Default();                            // 0x000DB580
	virtual void DrawListDefault(unsigned phase);         // 0x000DB5B0
	virtual void DrawListFreezeCam(unsigned phase);       // 0x000DB690
	virtual void DrawListUncoveredPause(unsigned phase);  // inline, folded into 0x000B3DE0
};

// The factory: makes an effect for each placement of the record
void __cdecl MakePlacedBarricade(CActBase * parent, PlacementList * param);

inline void CPlacedBarricade::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

#endif

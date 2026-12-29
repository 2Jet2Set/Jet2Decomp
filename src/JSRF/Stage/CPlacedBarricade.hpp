/* JSRF Decompilation: JSRF/Stage/CPlacedBarricade.hpp
CPlacedBarricade (vtable 0x001CE740): a placed model of three parts with an animation and a collision object.
*/

#ifndef CPLACEDBARRICADE_HPP
#define CPLACEDBARRICADE_HPP

#include <math.h>
#include "CBarricade.hpp" // PlacementRecord, PlacementList, CModel
#include "CFallingStageObjects.hpp" // ObjectCollisionEntry
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// It has the same files and placements as CBarricade.
struct CPlacedBarricade : CActBase {
	D3DVECTOR                position;    // 0x44
	Angles       angles;      // 0x50
	BYTE                     pad_0x5C[4];
	CModel *               model1;        // 0x60
	CModel *               model2;        // 0x64
	CModel *               model3;        // 0x68
	float                    light;       // 0x6C, from LightStack::LightValue
	Motion *                  animation;   // 0x70
	float                    frame;       // 0x74
	ObjectCollisionEntry objectCollision; // 0x78

	CPlacedBarricade(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PlacementRecord * placement);
	virtual ~CPlacedBarricade();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

void __cdecl MakePlacedBarricade(CActBase * parent, PlacementList * param);

inline void CPlacedBarricade::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

#endif

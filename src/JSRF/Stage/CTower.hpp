/* JSRF Decompilation: JSRF/Stage/CTower.hpp
CTower (vtable 0x001CEFE8): a model with two effects that plays two animations.
*/

#ifndef CTOWER_HPP
#define CTOWER_HPP

#include "../Actor/CSquadEnemy.hpp" // CEffectManager, Angles
#include "../Graffiti/RoboBomb.hpp"
#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "CBarricade.hpp" // PlacementRecord, PlacementList

struct CTower : CActBase {
	D3DVECTOR               position;    // 0x44
	Angles              angles;      // 0x50
	CModel **   models;      // 0x5C
	float                   light;       // 0x60, from LightStack::LightValue
	Motion **           animations;  // 0x64
	float                   frames[2];   // 0x68
	int                     effects[2];  // 0x70, in CEffectManager

	CTower(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PlacementRecord * record);
	virtual ~CTower();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

void __cdecl MakeTower(CActBase * lpParent, PlacementList * record);

#endif

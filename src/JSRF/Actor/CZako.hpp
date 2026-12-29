/* JSRF Decompilation: JSRF/Actor/CZako.hpp
Declarations for the object at 0x000F46B0 (see CZako.cpp): the mission
object CZako (vtable 0x001CF0E0, 0x3CC bytes), one of a squad that the
factory 0x000F4A50 makes for a mission object, derived from CSquadEnemy.
*/

#ifndef CZAKO_HPP
#define CZAKO_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy, EnemyModel, AnimationTable
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "CHomingTrail.hpp" // EnemyFile
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CZako : CSquadEnemy {
	CZako(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags); // 0x000F4820
	virtual ~CZako();                                       // 0x000F4A30, scalar deleting destructor 0x000F4C60
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayZakoSound(int event, D3DVECTOR * position);

// Makes the squad of a mission object
void MakeZako(CMissionObject * owner);

#endif

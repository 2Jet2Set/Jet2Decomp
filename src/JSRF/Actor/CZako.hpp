/* JSRF Decompilation: JSRF/Actor/CZako.hpp
CZako (vtable 0x001CF0E0): a CSquadEnemy with parameters and sounds of its own.
*/

#ifndef CZAKO_HPP
#define CZAKO_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Files/EnemyFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CZako : CSquadEnemy {
	CZako(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CZako();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayZakoSound(int event, D3DVECTOR * position);

// Makes the squad of a mission object
void MakeZako(CMissionObject * owner);

#endif

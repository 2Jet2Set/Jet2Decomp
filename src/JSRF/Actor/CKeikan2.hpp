/* JSRF Decompilation: JSRF/Actor/CKeikan2.hpp
CKeikan2 (vtable 0x001CEBA0): the second policeman, a CSquadEnemy with parameters of its own.
*/

#ifndef CKEIKAN2_HPP
#define CKEIKAN2_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Files/EnemyFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CKeikan2 : CSquadEnemy {
	CKeikan2(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CKeikan2();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayKeikan2Sound(int event, D3DVECTOR * soundPosition);

// Makes the squad of a mission object
void MakeKeikan2(CMissionObject * owner);

#endif

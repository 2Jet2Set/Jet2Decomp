/* JSRF Decompilation: JSRF/Actor/CKeikan.hpp
CKeikan (vtable 0x001CE840): a policeman, a CSquadEnemy with parameters of its own.
*/

#ifndef CKEIKAN_HPP
#define CKEIKAN_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Files/EnemyFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CKeikan : CSquadEnemy {
	CKeikan(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CKeikan();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayKeikanSound(int event, D3DVECTOR * soundPosition);

// Makes the squad of a mission object
void MakeKeikan(CMissionObject * owner);

#endif

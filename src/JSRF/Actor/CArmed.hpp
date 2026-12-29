/* JSRF Decompilation: JSRF/Actor/CArmed.hpp
Declarations for the object at 0x000D4470 (see CArmed.cpp): the
mission object CArmed (vtable 0x001CE478, 0x3D0 bytes), one of a squad
that the factory 0x000D4F40 makes for a mission object, derived from
CSquadEnemy.
*/

#ifndef CARMED_HPP
#define CARMED_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy, EnemyModel, AnimationTable
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "CHomingTrail.hpp" // EnemyFile
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CArmed : CSquadEnemy {
	int armour;           // 0x3CC, 0 once a boosting player has knocked it off, set again by Reset

	CArmed(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags); // 0x000D4590
	virtual ~CArmed();                                       // 0x000D47B0, scalar deleting destructor 0x000D5150
	virtual void Reset();                                       // 0x000D47D0
	virtual void WaitForPlayer();                                     // 0x000D47F0
	virtual void HandleContacts();                                       // 0x000D4860
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayArmedSound(int event, D3DVECTOR * position);

// Makes the squad of a mission object
void MakeArmed(CMissionObject * owner);

#endif

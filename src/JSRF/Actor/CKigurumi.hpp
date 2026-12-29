/* JSRF Decompilation: JSRF/Actor/CKigurumi.hpp
Declarations for the object at 0x000E2070 (see CKigurumi.cpp): the mission
object CKigurumi (vtable 0x001CE980, 0x3D0 bytes), one of a squad that the
factory 0x000E27F0 makes for a mission object, derived from CSquadEnemy.
*/

#ifndef CKIGURUMI_HPP
#define CKIGURUMI_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy, EnemyModel, AnimationTable
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "CHomingTrail.hpp" // EnemyFile
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CKigurumi : CSquadEnemy {
	int armour;           // 0x3CC, 0 once a boosting player has knocked it off, set again by Reset

	CKigurumi(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags); // 0x000E2260
	virtual ~CKigurumi();                                       // 0x000E2470, scalar deleting destructor 0x000E2A00
	virtual void Reset();                                       // 0x000E2490
	virtual void HandleContacts();                                       // 0x000E24B0
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayKigurumiSound(int event, D3DVECTOR * soundPosition);

// Makes the squad of a mission object
void MakeKigurumi(CMissionObject * owner);

#endif

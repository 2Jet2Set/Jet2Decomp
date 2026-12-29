/* JSRF Decompilation: JSRF/Actor/CArmed.hpp
CArmed (vtable 0x001CE478): a CSquadEnemy with an armour, which a player with a boost knocks off.
*/

#ifndef CARMED_HPP
#define CARMED_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Files/EnemyFile.hpp"
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CArmed : CSquadEnemy {
	int armour;           // 0x3CC, 0 once a boosting player has knocked it off, set again by Reset

	CArmed(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CArmed();
	virtual void Reset();
	virtual void WaitForPlayer();
	virtual void HandleContacts();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayArmedSound(int event, D3DVECTOR * position);

// Makes the squad of a mission object
void MakeArmed(CMissionObject * owner);

#endif

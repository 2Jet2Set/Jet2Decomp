/* JSRF Decompilation: JSRF/Actor/CKigurumi.hpp
CKigurumi (vtable 0x001CE980): a CSquadEnemy in a costume, which a player with a boost knocks off.
*/

#ifndef CKIGURUMI_HPP
#define CKIGURUMI_HPP

#include "CSquadEnemy.hpp" // CSquadEnemy
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Files/EnemyFile.hpp"
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CKigurumi : CSquadEnemy {
	int armour;           // 0x3CC, 0 once a boosting player has knocked it off, set again by Reset

	CKigurumi(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CKigurumi();
	virtual void Reset();
	virtual void HandleContacts();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayKigurumiSound(int event, D3DVECTOR * soundPosition);

// Makes the squad of a mission object
void MakeKigurumi(CMissionObject * owner);

#endif

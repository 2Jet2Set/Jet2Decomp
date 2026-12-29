/* JSRF Decompilation: JSRF/Actor/CPlacedKigurumi.hpp
CPlacedKigurumi (vtable 0x001CEAC0, that of CMissionMember 0x001CEAB4): a CPlacedEnemy in a costume.
*/

#ifndef CPLACEDKIGURUMI_HPP
#define CPLACEDKIGURUMI_HPP

#include "CPlacedEnemy.hpp" // CPlacedEnemy, PlacedEnemyRecords
#include "../../MUSASHI/MMatrix.hpp"

struct CPlacedKigurumi : CPlacedEnemy {
	int armour;         // 0x200, 3 from the start; 0 once it has been hit

	// The constructor is expanded in the factory (it only stores the vtables)
	CPlacedKigurumi(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags, PlacedEnemyRecord * record)
		: CPlacedEnemy(lpParent, ActID, Flags, record) {
	}
	virtual void PlaceAtStart();
	virtual void HandleContacts();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayPlacedKigurumiSound(int event, D3DVECTOR * position);

// Makes the objects of a mission object
void __cdecl MakePlacedKigurumi(CMissionObject * owner, PlacedEnemyRecords * record);

#endif

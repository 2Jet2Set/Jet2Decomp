/* JSRF Decompilation: JSRF/Actor/CPlacedKigurumi.hpp
Declarations for the object at 0x000E2A20 (see CPlacedKigurumi.cpp): the class
CPlacedKigurumi (vtable 0x001CEAC0, second vtable 0x001CEAB4 at 0x44, 0x204
bytes), one of the objects that the factory 0x000E2F60 makes for a mission
object. It derives from CPlacedEnemy (CPlacedEnemy) and overrides slots 16
and 35.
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
	virtual void PlaceAtStart(); // 0x000E2BF0
	virtual void HandleContacts();   // 0x000E2D60
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayPlacedKigurumiSound(int event, D3DVECTOR * position);

// Makes the objects of a mission object
void __cdecl MakePlacedKigurumi(CMissionObject * owner, PlacedEnemyRecords * record);

#endif

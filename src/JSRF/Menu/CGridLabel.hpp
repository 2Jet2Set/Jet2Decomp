/* The label object of the CCharacterGrid menu (vtable 0x001D7BA0, 0x68 bytes, GridLabel): one
per player, the name of the character under the player's cursor, and the player's tag when the pad is shared. */
#ifndef CGRIDLABEL_HPP
#define CGRIDLABEL_HPP

#include "../Event/Action.hpp"


struct CGridLabel : CActBase {
	UINT             unused_0x44;
	UINT             player;       // 0x48
	eACTID           cursor;       // 0x4C, action id of the cursor of the player
	CModel * cellLabel;       // FileGet(eFILETYPE_GARAGE, 1, 2, 10)
	CModel * playerTag;       // FileGet(eFILETYPE_GARAGE, 1, 2, 12)
	D3DVECTOR *      playerPositions;     // FileGet(eFILETYPE_GARAGE, 1, 4, 2): positions
	D3DVECTOR        position;     // 0x5C

	CGridLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int playerIndex, UINT cursorId);   // 0x00119F70
	virtual ~CGridLabel();                                       // 0x0011A020, scalar deleting destructor 0x0011A1F0
	virtual void Exec0Default();                                   // 0x0011A030
	virtual void DrawListDefault(unsigned phase);                // 0x0011A070
};

#endif

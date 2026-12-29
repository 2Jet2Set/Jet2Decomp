/* JSRF Decompilation: JSRF/Menu/CGridLabel.hpp
CGridLabel, the label of one player in the character grid: the name of the character under the cursor, and the
player's tag when the pad is shared.
*/
#ifndef CGRIDLABEL_HPP
#define CGRIDLABEL_HPP

#include "../Event/Action.hpp"


struct CGridLabel : CActBase {
	UINT             unused_0x44;
	UINT             player;       // 0x48
	eACTID           cursor;       // 0x4C, CGridCursor of the player
	CModel * cellLabel;
	CModel * playerTag;
	D3DVECTOR *      playerPositions;     // by player
	D3DVECTOR        position;     // 0x5C

	CGridLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int playerIndex, UINT cursorId);
	virtual ~CGridLabel();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
};

#endif

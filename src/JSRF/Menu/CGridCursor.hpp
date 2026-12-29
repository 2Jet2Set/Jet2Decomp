/* JSRF Decompilation: JSRF/Menu/CGridCursor.hpp
CGridCursor, the cursor of one player in the character grid: it reads the player's pad, moves over the cells
through the menu and draws a marker over the cell.
*/
#ifndef CGRIDCURSOR_HPP
#define CGRIDCURSOR_HPP

#include "../Event/Action.hpp"


struct CGridCursor : CActBase {
	enum {
		STATE_NEW,
		STATE_CHOOSES,
		STATE_PICKED,
		STATE_TAKEN_OVER = 4 // of or by another player
	};

	UINT             state;       // 0x44
	UINT             player;      // 0x48, index into the menu's per-player arrays
	int              cell;        // 0x4C, cell of the player, or -1
	BOOL             picked;    // set once the player has picked a cell
	BOOL             active;      // 0x54, 1 when the player has a pad
	int              lender;      // 0x58, player whose cursor lent its pad, or -1
	BOOL             padLent;
	UINT             slot;        // 0x60, pad index
	UINT             buttons;     // 0x64, the actions of this frame (ReadPad)
	UINT             repeat;      // 0x68, frames to the next auto-repeat
	CModel * marker;
	CModel * characterPicture;
	CModel * statBar;
	CModel * pickedFrame;
	D3DVECTOR *      cellPositions;    // a position per cell
	D3DVECTOR *      playerPositions;    // a position per player
	D3DVECTOR *      statPositions;     // seven positions per player
	float *          statValues;     // seven values per group of cells
	D3DVECTOR        position;    // 0x8C, g_spriteOrigins[1][0]

	CGridCursor(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int playerIndex, UINT cellIndex, BOOL active);
	virtual ~CGridCursor();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void SetState(UINT state);
	BOOL ReadPad();
	void TakeOverPad(int padSlot, int lender);
	void SetCellPicked(BOOL picked);
	int  GetCell();
	BOOL IsActive();
	void ConfirmCell();
	void CancelSelection();
	void MoveCursorRight();
	void MoveCursorLeft();
	void MoveCursorUp();
	void MoveCursorDown();
};

#endif
